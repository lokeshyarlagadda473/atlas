#!/usr/bin/env python3
"""Do parallel sums and dot products give the same bits at every thread count?

Builds atlas-repro, runs its sweep (Atlas, OpenMP, oneTBB), runs NumPy on the
same input vectors, and writes to the output directory:

  runs.csv       one row per run; the result is a hex float
  metadata.json  versions, compiler, CPU, commit, exact references, skipped libraries
  summary.md     tables computed only from runs.csv and metadata.json

It measures identical bits, not speed, and records no timings.

Usage:
  python scripts/benchmark/run_reproducibility.py [--fetch-deps] [--out DIR]
  python scripts/benchmark/run_reproducibility.py --check DIR [--docs-page FILE]

--fetch-deps downloads the pinned oneTBB (and Eigen) sources if they are not
installed. Without it, a missing oneTBB is reported as skipped. NumPy is taken
from the Python that runs this script and is skipped if it is not installed.
--check regenerates the tables from the raw file and fails if summary.md (or
the generated block of the docs page) differs.
Exit status: 1 if any Atlas result varied for the same input.
"""

from __future__ import annotations

import argparse
import array
import csv
import ctypes
import datetime as dt
import hashlib
import importlib.metadata
import json
import math
import os
import platform
import shutil
import subprocess
import sys
from collections import defaultdict
from fractions import Fraction
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
BEGIN, END = "<!-- BEGIN GENERATED RESULTS -->", "<!-- END GENERATED RESULTS -->"
FIELDS = ["library", "method", "schedule", "operation", "n", "data_set", "threads", "repetition", "result"]
# Each BLAS reads its own variable; all are set to the same value.
BLAS_THREAD_VARS = ["OPENBLAS_NUM_THREADS", "OMP_NUM_THREADS", "MKL_NUM_THREADS", "BLIS_NUM_THREADS",
                    "VECLIB_MAXIMUM_THREADS"]


# ------------------------------------------------------------------ NumPy


def openblas_info(numpy) -> dict:
    """Asks the OpenBLAS bundled with NumPy for its thread count and CPU kernel."""
    package = Path(numpy.__file__).parent
    libs = [p for d in (package.parent / "numpy.libs", package / ".dylibs") if d.is_dir()
            for p in sorted(d.iterdir()) if "openblas" in p.name]
    for path in libs:
        lib = ctypes.CDLL(str(path))
        for prefix, suffix in (("scipy_", "64_"), ("scipy_", ""), ("", "64_"), ("", "")):
            try:
                threads = getattr(lib, f"{prefix}openblas_get_num_threads{suffix}")
                core = getattr(lib, f"{prefix}openblas_get_corename{suffix}")
                config = getattr(lib, f"{prefix}openblas_get_config{suffix}")
            except AttributeError:
                continue
            core.restype = config.restype = ctypes.c_char_p
            return {"threads_reported": threads(), "core": core().decode(), "config": config().decode()}
    return {"threads_reported": None}


def numpy_worker(data_dir: Path, threads: int, runs: int, cells: list[list]) -> None:
    """Runs in its own process, because the BLAS reads its thread count at start-up."""
    import numpy as np

    rows = []
    vectors = {(d, n): [np.fromfile(data_dir / f"{d}_{n}.{v}.f64", dtype="<f8") for v in "xy"] for d, n in cells}
    for rep in range(runs):
        for (d, n), (x, y) in vectors.items():
            rows.append(["NumPy", "np.sum", "single-threaded", "sum", n, d, threads, rep, float(np.sum(x)).hex()])
            rows.append(["NumPy", "np.dot", "BLAS", "dot", n, d, threads, rep, float(np.dot(x, y)).hex()])
    json.dump({"rows": rows, "openblas": openblas_info(np)}, sys.stdout)


def run_numpy(data_dir: Path, threads: list[int], runs: int, cells: list[tuple]) -> tuple[list, dict]:
    import numpy as np

    rows, reported, blas = [], {}, {}
    for t in threads:
        env = {**os.environ, **{v: str(t) for v in BLAS_THREAD_VARS}}
        cmd = [sys.executable, str(Path(__file__).resolve()), "--numpy-worker", str(data_dir), "--threads", str(t),
               "--runs", str(runs), "--cells", json.dumps(cells)]
        got = json.loads(subprocess.run(cmd, env=env, check=True, stdout=subprocess.PIPE, text=True).stdout)
        rows += got["rows"]
        blas = got["openblas"]
        reported[str(t)] = blas.pop("threads_reported")
    built_with = np.show_config(mode="dicts")["Build Dependencies"]["blas"]
    return rows, {
        "version": np.__version__,
        "blas": f"{built_with.get('name')} {built_with.get('version')}",
        "blas_runtime": blas,
        "blas_threads_set_by": "one process per thread count, with " + ", ".join(BLAS_THREAD_VARS) + " set",
        "blas_threads_reported": reported,
    }


# ------------------------------------------------------------------ exact reference


def two_product(a: float, b: float) -> tuple[float, float]:
    """a*b == p + e exactly (Dekker), if nothing overflows or underflows."""
    p = a * b
    c = 134217729.0 * a
    ah = c - (c - a)
    al = a - ah
    c = 134217729.0 * b
    bh = c - (c - b)
    bl = b - bh
    return p, ((ah * bh - p) + ah * bl + al * bh) + al * bl


def exact_reference(data_dir: Path, cells: list[tuple]) -> list[dict]:
    """Correctly rounded sum and dot product of each data set."""
    refs = []
    for d, n in cells:
        x, y = array.array("d"), array.array("d")
        for v, name in ((x, "x"), (y, "y")):
            raw = (data_dir / f"{d}_{n}.{name}.f64").read_bytes()
            v.frombytes(raw)
            if sys.byteorder == "big":
                v.byteswap()
        terms: list[float] = []
        for a, b in zip(x, y):
            terms += two_product(a, b)
        exact = {"sum": math.fsum(x), "dot": math.fsum(terms)}
        size = {"sum": math.fsum(map(abs, x)), "dot": math.fsum(abs(a * b) for a, b in zip(x, y))}
        if n <= 20000:  # independent check with rational arithmetic
            assert exact["sum"] == float(sum(map(Fraction, x)))
            assert exact["dot"] == float(sum(Fraction(a) * Fraction(b) for a, b in zip(x, y)))
        digest = hashlib.sha256(x.tobytes() + y.tobytes()).hexdigest()
        for op in ("sum", "dot"):
            refs.append({"data_set": d, "n": n, "operation": op, "exact": exact[op].hex(),
                         "condition": size[op] / abs(exact[op]), "sha256_xy": digest})
    return refs


# ------------------------------------------------------------------ build and environment


def git(*args: str) -> str:
    return subprocess.run(["git", *args], cwd=REPO, capture_output=True, text=True).stdout.strip()


def cpu_name() -> str:
    if sys.platform == "win32":
        import winreg
        with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, r"HARDWARE\DESCRIPTION\System\CentralProcessor\0") as k:
            return winreg.QueryValueEx(k, "ProcessorNameString")[0].strip()
    if sys.platform == "darwin":
        return subprocess.run(["sysctl", "-n", "machdep.cpu.brand_string"], capture_output=True, text=True).stdout.strip()
    for line in Path("/proc/cpuinfo").read_text().splitlines():
        if line.startswith("model name"):
            return line.split(":", 1)[1].strip()
    return platform.machine()


def build(build_dir: Path, fetch: bool, jobs: int, extra: list[str]) -> Path:
    configure = ["cmake", "-S", str(REPO), "-B", str(build_dir), "-DCMAKE_BUILD_TYPE=Release", "-DATLAS_BUILD_COMPARE=ON",
                 "-DATLAS_BUILD_TESTS=OFF", "-DATLAS_BUILD_EXAMPLES=OFF",
                 f"-DATLAS_COMPARE_FETCH_DEPS={'ON' if fetch else 'OFF'}", *extra]
    if shutil.which("ninja") and not (build_dir / "CMakeCache.txt").exists():
        configure += ["-G", "Ninja"]
    subprocess.run(configure, check=True)
    subprocess.run(["cmake", "--build", str(build_dir), "--config", "Release", "--target", "atlas-repro",
                    "--parallel", str(jobs)], check=True)
    for exe in sorted((build_dir / "benchmarks" / "compare").rglob("atlas-repro*")):
        if exe.name in ("atlas-repro", "atlas-repro.exe") and exe.is_file():
            return exe
    raise SystemExit("atlas-repro was not built")


def cache_flags(build_dir: Path) -> dict:
    wanted = ("CMAKE_BUILD_TYPE", "CMAKE_CXX_FLAGS", "CMAKE_CXX_FLAGS_RELEASE", "ATLAS_MARCH_NATIVE")
    found = {}
    for line in (build_dir / "CMakeCache.txt").read_text(encoding="utf-8").splitlines():
        key, sep, value = line.partition("=")
        if sep and key.split(":")[0] in wanted:
            found[key.split(":")[0]] = value
    return found


# ------------------------------------------------------------------ summary (reads only the two result files)


def table(header: list[str], rows: list[list[str]]) -> str:
    lines = ["| " + " | ".join(r) + " |" for r in [header, *rows]]
    return "\n".join([lines[0], "|" + "---|" * len(header), *lines[1:]]) + "\n"


def summarize(out: Path) -> tuple[str, bool]:
    meta = json.loads((out / "metadata.json").read_text(encoding="utf-8"))
    with open(out / "runs.csv", encoding="utf-8", newline="") as f:
        raw = list(csv.DictReader(f))
    # (n, operation) -> (library, method, schedule) -> data set -> threads -> results
    cells: dict = defaultdict(lambda: defaultdict(lambda: defaultdict(lambda: defaultdict(list))))
    for r in raw:
        cells[int(r["n"]), r["operation"]][r["library"], r["method"], r["schedule"]][r["data_set"]][
            int(r["threads"])].append(float.fromhex(r["result"]).hex())
    exact = {(r["n"], r["operation"], r["data_set"]): float.fromhex(r["exact"]) for r in meta["references"]}
    sets = list(dict.fromkeys(r["data_set"] for r in meta["references"]))
    sizes = sorted({r["n"] for r in meta["references"]}, reverse=True)

    def name(m: tuple) -> str:
        return f"{m[0]} `{m[1]}`, {m[2]}"

    text = [f"{len(raw)} runs: thread counts {', '.join(map(str, meta['threads']))}, {meta['repetitions']} repetitions at "
            f"each, so {len(meta['threads']) * meta['repetitions']} runs per cell "
            f"({meta['repetitions']} for the serial loop).\n"]

    totals: dict = defaultdict(lambda: [0, 0, 0])
    atlas_ok = True
    for methods in cells.values():
        for m, by_set in methods.items():
            for d, by_threads in by_set.items():
                same = len({v for vs in by_threads.values() for v in vs}) == 1
                steady = all(len(set(vs)) == 1 for vs in by_threads.values())
                totals[m][0] += 1
                totals[m][1] += same
                totals[m][2] += steady
                if m[0] == "Atlas" and not same:
                    atlas_ok = False
    rows = [[name(m), f"{same} of {n}", f"{steady} of {n}"] for m, (n, same, steady) in totals.items()]
    rows += [[s["library"], f"SKIPPED: {s['reason']}", "-"] for s in meta["skipped"]]
    text += ["### Overview\n", "A case is one operation on one data set of one size.\n",
             table(["Method", "Cases with the same bits in every run", "Cases with the same bits in every run at a fixed thread count"],
                   rows)]

    for n in sizes:
        for op in ("sum", "dot"):
            rows = []
            for m, by_set in cells[n, op].items():
                row = [name(m)]
                for d in sets:
                    groups = by_set[d]
                    row.append(f"{len({v for vs in groups.values() for v in vs})} / {max(len(set(vs)) for vs in groups.values())}")
                rows.append(row)
            text += [f"### Different results: {op}, n = {n:,}\n",
                     "Number of different bit patterns over all runs / the most at any one thread count. `1 / 1` is reproducible.\n",
                     table(["Method", *sets], rows)]
    for n in sizes:
        for op in ("sum", "dot"):
            rows = []
            for m, by_set in cells[n, op].items():
                row = [name(m)]
                for d in sets:
                    ref = Fraction(exact[n, op, d])
                    errors = [float(abs((Fraction(float.fromhex(v)) - ref) / ref))
                              for v in {v for vs in by_set[d].values() for v in vs}]
                    lo, hi = (f"{e:.1e}" if e else "0" for e in (min(errors), max(errors)))
                    row.append(lo if lo == hi else f"{lo} to {hi}")
                rows.append(row)
            text += [f"### Relative error: {op}, n = {n:,}\n",
                     "Smallest to largest error over all runs, against the correctly rounded exact result.\n",
                     table(["Method", *sets], rows)]
    rows = [[r["data_set"], f"{r['n']:,}", r["operation"], f"`{r['exact']}`", f"{r['condition']:.1e}"] for r in meta["references"]]
    text += ["### Exact references\n",
             "The condition number is the sum of the absolute terms divided by the absolute exact result. "
             "A large value means heavy cancellation.\n",
             table(["Data set", "n", "Operation", "Exact result, correctly rounded", "Condition number"], rows)]

    b = meta["build"]
    env = [["Date (UTC)", meta["date_utc"]], ["CPU", f"{meta['cpu']}, {b['hardware_threads']} hardware threads"],
           ["Operating system", meta["os"]], ["Compiler", b["compiler"]],
           ["Compiler flags", f"`{meta['cmake'].get('CMAKE_CXX_FLAGS', '')} {meta['cmake'].get('CMAKE_CXX_FLAGS_RELEASE', '')}`".replace("` ", "`")
            + f", ATLAS_MARCH_NATIVE={meta['cmake'].get('ATLAS_MARCH_NATIVE', 'unset')}"],
           ["Atlas", f"{b['atlas_version']}, commit `{meta['commit']}`" + (" with uncommitted changes" if meta["dirty"] else "")]]
    if "openmp_macro" in b:
        env.append(["OpenMP", f"`_OPENMP` = {b['openmp_macro']}, runtime supplied by the compiler"])
    if "onetbb_version" in b:
        env.append(["oneTBB", f"{b['onetbb_version']} (runtime interface {b['onetbb_runtime_interface']})"])
    if meta.get("numpy"):
        npy = meta["numpy"]
        core = npy["blas_runtime"].get("core")
        env += [["Python and NumPy", f"Python {meta['python']}, NumPy {npy['version']}"],
                ["BLAS behind `np.dot`", npy["blas"] + (f", CPU kernel {core}" if core else "")],
                ["BLAS threads set by", npy["blas_threads_set_by"]],
                ["BLAS threads reported (requested: reported)",
                 ", ".join(f"{t}: {r if r is not None else 'unknown'}" for t, r in npy["blas_threads_reported"].items())]]
    text += ["### Environment\n", table(["Item", "Value"], env)]
    counts = [str(t) for t in meta["threads"]]
    rows = [[f"{p['library']} `{p['method']}`, {p['schedule']}", f"{p['n']:,}", *(str(p["max_threads_seen"][t]) for t in counts)]
            for p in b["participation"]]
    text += ["### Threads that took part\n",
             "The most threads seen working on one sum in 10 extra sums at each requested thread count. "
             "These sums are not in the raw file.\n",
             table(["Method", "n", *counts], rows)]
    return "\n".join(text), atlas_ok


def docs_block(page: Path, summary: str) -> tuple[str, str]:
    """Returns the page's text and the text it should have."""
    text = page.read_text(encoding="utf-8")
    head, rest = text.split(BEGIN, 1)
    return text, f"{head}{BEGIN}\n\n{summary}\n{END}{rest.split(END, 1)[1]}"


def write(path: Path, text: str) -> None:
    path.write_text(text, encoding="utf-8", newline="\n")


# ------------------------------------------------------------------ main


def int_list(s: str) -> list[int]:
    return [int(v) for v in s.split(",")]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--build-dir", type=Path, default=REPO / "build" / "repro")
    ap.add_argument("--out", type=Path, default=None, help="result directory (default: <build-dir>/results)")
    ap.add_argument("--threads", type=int_list, default=list(range(1, 17)))
    ap.add_argument("--runs", type=int, default=10, help="repetitions at each thread count")
    ap.add_argument("--sizes", type=int_list, default=[10_000, 1_000_000])
    ap.add_argument("--fetch-deps", action="store_true", help="download pinned oneTBB and Eigen sources if not installed")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--cmake-arg", action="append", default=[], help="extra argument for the CMake configure step")
    ap.add_argument("--docs-page", type=Path, help="also update (or check) the generated block of this page")
    ap.add_argument("--check", type=Path, metavar="DIR", help="only check that the tables match the raw file in DIR")
    ap.add_argument("--numpy-worker", type=Path, help=argparse.SUPPRESS)
    ap.add_argument("--cells", type=json.loads, help=argparse.SUPPRESS)
    args = ap.parse_args()

    if args.numpy_worker:
        numpy_worker(args.numpy_worker, args.threads[0], args.runs, args.cells)
        return 0
    if args.check:
        summary, _ = summarize(args.check)
        stale = [] if (args.check / "summary.md").read_text(encoding="utf-8") == summary else ["summary.md"]
        if args.docs_page:
            have, want = docs_block(args.docs_page, summary)
            stale += [args.docs_page.name] if have != want else []
        print("does not match the raw file: " + ", ".join(stale) if stale else "tables match the raw file")
        return 1 if stale else 0

    commit, dirty = git("rev-parse", "HEAD") or "unknown", bool(git("status", "--porcelain"))
    out = args.out or args.build_dir / "results"
    work = args.build_dir / "sweep"
    exe = build(args.build_dir, args.fetch_deps, args.jobs, args.cmake_arg)
    status = subprocess.run([str(exe), "--sweep", str(work), "--threads", ",".join(map(str, args.threads)),
                             "--runs", str(args.runs), "--sizes", ",".join(map(str, args.sizes))]).returncode
    if status not in (0, 1):
        raise SystemExit(f"atlas-repro failed with status {status}")
    info = json.loads((work / "build.json").read_text(encoding="utf-8"))
    with open(work / "runs.csv", encoding="utf-8", newline="") as f:
        rows = [[*r[:-1], float.fromhex(r[-1]).hex()] for r in list(csv.reader(f))[1:]]
    cells = list(dict.fromkeys((r[5], int(r[4])) for r in rows))
    skipped = info.pop("skipped")
    numpy_meta = None
    try:
        importlib.metadata.version("numpy")
    except importlib.metadata.PackageNotFoundError:
        skipped.append({"library": "NumPy", "reason": "not installed for the Python that ran the script"})
    else:
        numpy_rows, numpy_meta = run_numpy(work, args.threads, args.runs, cells)
        rows += numpy_rows
    for s in skipped:
        print(f"SKIPPED {s['library']}: {s['reason']}")

    out.mkdir(parents=True, exist_ok=True)
    with open(out / "runs.csv", "w", encoding="utf-8", newline="") as f:
        csv.writer(f, lineterminator="\n").writerows([FIELDS, *rows])
    meta = {"date_utc": dt.datetime.now(dt.timezone.utc).strftime("%Y-%m-%d %H:%M"), "commit": commit, "dirty": dirty,
            "cpu": cpu_name(), "os": f"{platform.system()} {platform.version()} {platform.machine()}",
            "python": platform.python_version(), "threads": args.threads, "repetitions": args.runs, "sizes": args.sizes,
            "cmake": cache_flags(args.build_dir), "build": info, "numpy": numpy_meta, "skipped": skipped,
            "references": exact_reference(work, cells)}
    write(out / "metadata.json", json.dumps(meta, indent=1) + "\n")
    summary, atlas_ok = summarize(out)
    write(out / "summary.md", summary)
    if args.docs_page:
        write(args.docs_page, docs_block(args.docs_page, summary)[1])
    print(summary)
    return 0 if atlas_ok and status == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
