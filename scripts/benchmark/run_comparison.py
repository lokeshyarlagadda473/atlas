#!/usr/bin/env python3
"""Reproducibly run the Atlas-vs-external-library comparison.

Steps (each recorded in the result directory):
  1. Optionally (re)build atlas-compare and record the build wall time in
     environment.json, SEPARATELY from any benchmark timing.
  2. Run atlas-compare with the exact command line stored in command.txt.
  3. Generate report.md and comparison.csv from results.json.

Result directory: benchmarks/results/<UTC timestamp>_<label>/
  results.json     raw samples + statistics + hardware/compiler/library metadata
  results.csv      one row per instance
  comparison.csv   ratios and verdicts
  report.md        generated report
  config.cfg       exact AtlasBench configuration
  command.txt      exact command line (no local paths)
  environment.json build seconds, tool versions, git commit, working-tree state

Usage:
  python scripts/benchmark/run_comparison.py --build-dir build/compare \\
      [--config benchmarks/configs/compare.cfg] [--blas-lib /path/to/libopenblas.so] [--rebuild]
Standard library only.
"""

from __future__ import annotations

import argparse
import datetime as dt
import json
import os
import platform
import shutil
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import compare_report  # noqa: E402


def find_exe(build_dir: Path) -> Path:
    for name in ("atlas-compare.exe", "atlas-compare"):
        for cand in (build_dir / "benchmarks" / "compare" / name, build_dir / name):
            if cand.exists():
                return cand
    raise SystemExit(f"atlas-compare not found under {build_dir}; configure with -DATLAS_BUILD_COMPARE=ON")


def git(*args: str) -> str:
    try:
        return subprocess.run(["git", *args], cwd=REPO, capture_output=True, text=True, check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        return "unknown"


def tool_version(cmd: list[str]) -> str:
    try:
        return subprocess.run(cmd, capture_output=True, text=True, check=True).stdout.splitlines()[0]
    except (OSError, subprocess.CalledProcessError, IndexError):
        return "unknown"


def read_label(config: Path) -> str:
    for line in config.read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if line.startswith("label") and "=" in line:
            return line.split("=", 1)[1].strip()
    return config.stem


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--build-dir", type=Path, default=REPO / "build" / "compare")
    ap.add_argument("--config", type=Path, default=REPO / "benchmarks" / "configs" / "compare.cfg")
    ap.add_argument("--blas-lib", type=Path, default=None, help="CBLAS shared library for the GEMM comparison")
    ap.add_argument("--rebuild", action="store_true", help="clean-build atlas-compare first and record the time")
    ap.add_argument("--results-root", type=Path, default=REPO / "benchmarks" / "results")
    args = ap.parse_args()
    build_dir = args.build_dir.resolve()
    config = args.config.resolve()

    env_info: dict = {"python": platform.python_version(), "platform": platform.platform()}
    if args.rebuild:
        print("building atlas-compare (timed; not part of any measurement)...", flush=True)
        start = time.perf_counter()
        subprocess.run(["cmake", "--build", str(build_dir), "--target", "atlas-compare", "--clean-first"], check=True)
        env_info["compile_seconds"] = round(time.perf_counter() - start, 1)
    else:
        env_info["compile_seconds"] = None
        env_info["compile_note"] = "build not repeated for this run; use --rebuild to record compile time"
    exe = find_exe(build_dir)

    label = read_label(config)
    stamp = dt.datetime.now(dt.timezone.utc).strftime("%Y%m%dT%H%M%SZ")
    out_dir = (args.results_root / f"{stamp}_{label}").resolve()
    out_dir.mkdir(parents=True, exist_ok=False)
    shutil.copyfile(config, out_dir / "config.cfg")

    command = [str(exe), "--config", str(config), "--out", str(out_dir)]
    recorded = [exe.name, "--config", "config.cfg", "--out", "."]
    if args.blas_lib:
        command += ["--blas-lib", str(args.blas_lib)]
        recorded += ["--blas-lib", "<path to " + args.blas_lib.name + ">"]
    (out_dir / "command.txt").write_text(" ".join(recorded) + "\n", encoding="utf-8")

    env_info.update({
        "git_commit": git("rev-parse", "--short=12", "HEAD"),
        "git_dirty": bool(git("status", "--porcelain")),
        "cmake": tool_version(["cmake", "--version"]),
        "ninja": tool_version(["ninja", "--version"]),
        "cxx_compiler": tool_version([os.environ.get("CXX", "g++"), "--version"]),
        "logical_cpus": os.cpu_count(),
    })
    (out_dir / "environment.json").write_text(json.dumps(env_info, indent=2) + "\n", encoding="utf-8")

    print("running:", " ".join(recorded), flush=True)
    status = subprocess.call(command)
    results = out_dir / "results.json"
    if not results.exists():
        print("atlas-compare produced no results.json", file=sys.stderr)
        return status or 1
    data = json.loads(results.read_text(encoding="utf-8"))
    (out_dir / "report.md").write_text(compare_report.render(data, out_dir / "comparison.csv"), encoding="utf-8")
    print(f"results: {out_dir}")
    if status != 0:
        print(f"atlas-compare exited with status {status} (some results failed verification)", file=sys.stderr)
    return status


if __name__ == "__main__":
    sys.exit(main())
