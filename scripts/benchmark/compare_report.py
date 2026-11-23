#!/usr/bin/env python3
"""Generate a comparison report from an atlas-compare results.json.

Method (fixed in advance; nothing here is tuned after seeing results)
---------------------------------------------------------------------
* Every number comes from the stored raw samples.
* An external implementation is compared with ONE designated Atlas variant
  (PAIRINGS below), never with the best of several Atlas variants, which
  would bias the comparison toward Atlas.
* For each (workload, size, thread count) the ratio
        r = median(other) / median(atlas)
  is reported with a 95% bootstrap confidence interval (2000 resamples of
  both sample sets, fixed seed). r > 1 means Atlas took less time.
* Verdict: "Atlas faster" if the CI lies entirely above 1, "Atlas slower" if
  entirely below 1, otherwise "indistinguishable". The magnitude is always
  shown, so a statistically detectable 2% difference is not mistaken for a
  large one.
* Instances that failed verification are excluded and listed.
* Comparisons that were not performed (missing libraries, unsupported
  workloads) are listed explicitly.

Usage: python scripts/benchmark/compare_report.py results.json [--csv out.csv] > report.md
"""

from __future__ import annotations

import argparse
import csv
import json
import random
import statistics
import sys
from collections import defaultdict
from pathlib import Path

# (external impl, its variant) -> (atlas variant) pairing, per workload.
# Params are compared as sorted "key=value;..." strings; a missing key in the
# pattern is a wildcard. Declared before the first comparison run.
PAIRINGS = {
    "irregular_loop": {
        ("openmp", "schedule=static"): "schedule=static;grain=auto",
        ("openmp", "schedule=dynamic"): "schedule=dynamic;grain=64",
        ("openmp", "schedule=guided"): "schedule=guided;grain=64",
        ("tbb", "schedule=auto"): "schedule=recursive;grain=auto",
        ("tbb", "schedule=simple"): "schedule=recursive;grain=64",
        ("tbb", "schedule=static"): "schedule=static;grain=auto",
        ("std", ""): "schedule=static;grain=auto",
    },
    "reduce_sum": {("*", ""): "schedule=static"},
    "fork_join": {("*", ""): "schedule=static"},
}
DEFAULT_ATLAS_VARIANT = ""  # workloads with a single Atlas variant


def key_of(params: dict) -> str:
    return ";".join(f"{k}={v}" for k, v in sorted(params.items() if isinstance(params, dict) else params))


def matches(variant: str, pattern: str) -> bool:
    """True if every key=value in `pattern` appears in `variant`."""
    if not pattern:
        return True
    have = set(variant.split(";"))
    return all(p in have for p in pattern.split(";"))


def boot_ratio_ci(a: list[float], b: list[float], reps: int = 2000, seed: int = 20261123):
    rng = random.Random(seed)
    ratios = []
    for _ in range(reps):
        ma = statistics.median(rng.choices(a, k=len(a)))
        mb = statistics.median(rng.choices(b, k=len(b)))
        if ma > 0:
            ratios.append(mb / ma)
    ratios.sort()
    return ratios[int(0.025 * len(ratios))], ratios[int(0.975 * len(ratios)) - 1]


def fmt_time(s: float) -> str:
    if s >= 1:
        return f"{s:.3f} s"
    if s >= 1e-3:
        return f"{s * 1e3:.3f} ms"
    return f"{s * 1e6:.1f} µs"


def variant_name(params: dict) -> str:
    return key_of(params)


def render(data: dict, csv_path: Path | None = None) -> str:
    meta = data["metadata"]
    results = data["results"]
    lines: list[str] = []
    w = lines.append
    plat, atlas = meta["platform"], meta["atlas"]
    libs = meta.get("libraries", {})

    w(f"# Atlas comparison report: {meta.get('label') or 'unlabelled run'}")
    w("")
    w("All values are measured and read from `results.json`. See *Method* and *Limitations* below before "
      "drawing conclusions; they apply to this machine and these inputs only.")
    w("")
    w("## Environment")
    w("")
    w("| Property | Value |")
    w("|---|---|")
    w(f"| Measured (UTC) | {meta['timestamp_utc']} |")
    w(f"| CPU | {plat['cpu_model']} ({plat['logical_cores']} logical cores) |")
    w(f"| Memory / OS | {plat['total_memory_bytes'] / 2**30:.1f} GiB / {plat['os']} {plat['arch']} |")
    w(f"| Compiler | {atlas['compiler']} |")
    w(f"| Compile flags | `{meta.get('build', {}).get('cxx_flags', 'unknown')}`; {meta.get('build', {}).get('configure_notes', '')} |")
    w(f"| Atlas | {atlas['version']} (commit {atlas['git_commit']}) |")
    w(f"| Warm-up / repetitions | {meta['settings']['warmup']} / {meta['settings']['repetitions']} (all raw samples stored) |")
    for k in sorted(libs):
        w(f"| {k} | {libs[k]} |")
    w("")

    failed = [r for r in results if not r["verified"]]
    w("## Validity")
    w("")
    w(f"{len(results)} instances measured; **{len(failed)} failed verification** (excluded below).")
    for r in failed:
        w(f"- `{r['name']}` {r['size']} threads={r['threads']} {key_of(r['params'])}: {r['error'] or 'wrong result'}")
    w("")

    w("## Comparisons NOT performed")
    w("")
    unavailable = meta.get("unavailable", [])
    if unavailable:
        for u in unavailable:
            w(f"- **{u['what']}**: {u['reason']}")
    else:
        w("- None recorded.")
    w("")

    # index: (workload, impl, size) -> variant -> threads -> result
    index = defaultdict(lambda: defaultdict(lambda: defaultdict(dict)))
    for r in results:
        if not r["name"].startswith("compare.") or not r["verified"]:
            continue
        _, workload, impl = r["name"].split(".", 2)
        index[(workload, r["size"])][impl][variant_name(r["params"])][r["threads"]] = r

    csv_rows = []
    claims = []
    w("## Results")
    w("")
    w("Median time per run. *Ratio* = other / Atlas (> 1: Atlas faster) with its 95% bootstrap CI; "
      "verdict from the CI. Atlas variant used for each comparison is named in the heading.")
    for (workload, size) in sorted(index):
        impls = index[(workload, size)]
        if "atlas" not in impls:
            continue
        w("")
        w(f"### {workload} (size = {size})")
        atlas_variants = impls["atlas"]
        for impl in sorted(impls):
            for variant, by_threads in sorted(impls[impl].items()):
                # Choose the designated Atlas variant.
                pairing = PAIRINGS.get(workload, {})
                kv = dict(x.split("=", 1) for x in variant.split(";") if "=" in x)
                dist = kv.get("distribution")
                sched_key = f"schedule={kv['schedule']}" if "schedule" in kv else ""
                pattern = pairing.get((impl, sched_key), pairing.get(("*", ""), DEFAULT_ATLAS_VARIANT))
                if dist:
                    pattern = (pattern + ";" if pattern else "") + f"distribution={dist}"
                atlas_variant = next((v for v in sorted(atlas_variants) if matches(v, pattern)), None)
                if impl == "atlas":
                    continue
                if atlas_variant is None:
                    continue
                ref = atlas_variants[atlas_variant]
                w("")
                w(f"**{impl}** `{variant or 'default'}` vs **atlas** `{atlas_variant or 'default'}`")
                w("")
                w("| threads | atlas | " + impl + " | ratio [95% CI] | verdict |")
                w("|---|---|---|---|---|")
                threads_list = sorted(set(by_threads) | set(ref))
                for t in threads_list:
                    o = by_threads.get(t)
                    a = ref.get(t)
                    # sequential implementations are compared with Atlas at every thread count
                    if o is None and 0 in by_threads:
                        o = by_threads[0]
                    if o is None or a is None:
                        continue
                    lo, hi = boot_ratio_ci(a["samples_s"], o["samples_s"])
                    ratio = o["stats"]["median"] / a["stats"]["median"]
                    verdict = "Atlas faster" if lo > 1.0 else "Atlas slower" if hi < 1.0 else "indistinguishable"
                    w(f"| {t or 'seq'} | {fmt_time(a['stats']['median'])} (cv {a['stats']['cv']:.2f}) | "
                      f"{fmt_time(o['stats']['median'])} (cv {o['stats']['cv']:.2f}) | {ratio:.2f} [{lo:.2f}, {hi:.2f}] | {verdict} |")
                    csv_rows.append([workload, size, impl, variant, atlas_variant, t, a["stats"]["median"],
                                     o["stats"]["median"], ratio, lo, hi, verdict])
                    claims.append((workload, size, impl, variant, atlas_variant, t, ratio, lo, hi, verdict))
    w("")

    w("## Summary of what the data supports")
    w("")
    w("Each line is generated from a verdict above; ranges give the ratio (other/Atlas) across the "
      "thread counts that share that verdict. Nothing outside this list is claimed.")
    w("")
    groups = defaultdict(list)
    for c in claims:
        groups[(c[0], c[1], c[2], c[3], c[4], c[9])].append(c)
    for (workload, size, impl, variant, atlas_variant, verdict), items in sorted(groups.items()):
        ts = ", ".join(str(i[5] or "seq") for i in items)
        lo, hi = min(i[6] for i in items), max(i[6] for i in items)
        sentence = {"Atlas faster": "Atlas took less time than", "Atlas slower": "Atlas took more time than",
                    "indistinguishable": "Atlas and"}[verdict]
        tail = " were indistinguishable" if verdict == "indistinguishable" else ""
        w(f"- {workload} [{size}]: {sentence} {impl}`{variant or 'default'}` "
          f"(vs atlas `{atlas_variant or 'default'}`){tail} at threads = {ts}; ratio {lo:.2f}–{hi:.2f}.")
    w("")

    w("## Method")
    w("")
    w("- Inputs are generated deterministically and shared by all implementations; every implementation's "
      "output is checked against an independent reference before its timing is used.")
    w("- `threads = p` is p threads of execution including the calling thread for every runtime "
      "(Atlas pool of p, `num_threads(p)`, `global_control(max_allowed_parallelism, p)`, "
      "`openblas_set_num_threads(p)`).")
    w("- Timed regions contain only the operation: data generation, library initialization, "
      "compilation and verification are outside them, and warm-up runs absorb thread start-up. "
      "Compile time is recorded separately in `environment.json`.")
    w("- Implementations without a thread control (`std` sequential loops, Eigen's vector kernels) have one "
      "measurement that is repeated in every thread row, so those rows compare Atlas at p threads with a sequential baseline.")
    w("- Hand-written loops parallelized with OpenMP/oneTBB are labelled as such in each benchmark's "
      "description; only Eigen's, oneTBB's `parallel_*` and OpenBLAS's routines are the libraries' own algorithms.")
    w("")
    w("## Limitations")
    w("")
    w("- One machine, one compiler, one OS state. Laptop CPUs boost and throttle; coefficients of variation "
      "are shown per cell. No CPU pinning or frequency control was applied.")
    w("- Atlas, Eigen and the hand-written loops were compiled by the same compiler with the same flags; "
      "OpenBLAS and (if prebuilt) other libraries use their own optimized kernels, as a user would get them.")
    w("- The pairings of Atlas variants with external variants are a judgement (see `PAIRINGS` in this script); "
      "other pairings could change conclusions for `irregular_loop`.")
    w("- Results at one input size do not extrapolate to other sizes or to irregular sparse matrices.")
    w("")

    if csv_path is not None:
        with csv_path.open("w", newline="", encoding="utf-8") as f:
            wr = csv.writer(f)
            wr.writerow(["workload", "size", "impl", "variant", "atlas_variant", "threads", "atlas_median_s",
                         "other_median_s", "ratio_other_over_atlas", "ci_lo", "ci_hi", "verdict"])
            wr.writerows(csv_rows)
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("results", type=Path)
    parser.add_argument("--csv", type=Path, help="also write the ratios and verdicts as CSV")
    args = parser.parse_args()
    data = json.loads(args.results.read_text(encoding="utf-8"))
    sys.stdout.reconfigure(encoding="utf-8")
    print(render(data, args.csv))
    return 0


if __name__ == "__main__":
    sys.exit(main())
