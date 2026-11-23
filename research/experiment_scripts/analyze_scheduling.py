#!/usr/bin/env python3
"""Analyse a scheduling-study (E1) results.json produced by run_experiment.py.

Computes, from stored measurements only:
  * median time per (distribution, schedule, grain, scheduler, threads)
  * speedup T(1 thread) / T(p threads) within each configuration
  * time relative to schedule=static at the same distribution/grain/scheduler/threads
  * the 95% bootstrap confidence interval of each median (fixed RNG seed)

Writes analysis.md next to results.json and prints it.

Usage: python research/experiment_scripts/analyze_scheduling.py research/results/<run>/results.json
"""

from __future__ import annotations

import json
import random
import statistics
import sys
from collections import defaultdict
from pathlib import Path


def bootstrap_ci(samples: list[float], reps: int = 2000, seed: int = 12345) -> tuple[float, float]:
    rng = random.Random(seed)
    meds = sorted(statistics.median(rng.choices(samples, k=len(samples))) for _ in range(reps))
    return meds[int(0.025 * reps)], meds[int(0.975 * reps) - 1]


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__, file=sys.stderr)
        return 1
    path = Path(sys.argv[1])
    data = json.loads(path.read_text(encoding="utf-8"))
    rows = [r for r in data["results"] if r["name"] == "research.irregular_loop"]
    if not rows:
        print("no research.irregular_loop results in file", file=sys.stderr)
        return 1
    unverified = [r for r in rows if not r["verified"]]

    med = {}
    ci = {}
    for r in rows:
        if not r["verified"]:
            continue
        p = r["params"]
        key = (p["distribution"], p["schedule"], p["grain"], r["scheduler"], r["threads"])
        med[key] = r["stats"]["median"]
        ci[key] = bootstrap_ci(r["samples_s"])

    dists = sorted({k[0] for k in med})
    scheds = ["static", "dynamic", "guided", "recursive"]
    grains = sorted({k[2] for k in med})
    schedulers = sorted({k[3] for k in med})
    threads = sorted({k[4] for k in med})
    meta = data["metadata"]

    out: list[str] = []
    w = out.append
    w(f"# Analysis: {meta.get('label')}")
    w("")
    w(f"Source: `{path.as_posix()}` (timestamp {meta['timestamp_utc']}, CPU {meta['platform']['cpu_model']}, "
      f"{meta['platform']['logical_cores']} logical cores, {meta['atlas']['compiler']}, "
      f"{meta['settings']['repetitions']} repetitions after {meta['settings']['warmup']} warm-up runs).")
    w("")
    if unverified:
        w(f"**{len(unverified)} instance(s) failed verification and are excluded.**")
        w("")
    w("All numbers below are computed from the stored samples. Brackets give 95% bootstrap confidence intervals of the median.")
    w("")
    # Noise floor: at p = 1 every schedule/grain/scheduler combination performs
    # identical work for a given distribution, so the spread of their medians
    # measures machine noise (frequency scaling, thermal, background load).
    w("## Noise floor (single-thread control)")
    w("")
    w("At 1 thread, all configurations of a distribution do identical work, so the spread of their medians shows how much the machine itself varies.")
    w("")
    w("| distribution | configurations | min median (ms) | max median (ms) | max / min |")
    w("|---|---|---|---|---|")
    for d in dists:
        vals = [v for k, v in med.items() if k[0] == d and k[4] == 1]
        if vals:
            w(f"| {d} | {len(vals)} | {min(vals) * 1e3:.2f} | {max(vals) * 1e3:.2f} | {max(vals) / min(vals):.2f} |")
    w("")
    w("Differences between configurations that are smaller than this ratio cannot be attributed to the schedule on this machine.")
    w("")

    for scheduler in schedulers:
        for grain in grains:
            w(f"## Scheduler `{scheduler}`, grain `{grain}`")
            w("")
            w("### Speedup over 1 thread (same schedule)")
            w("")
            w("| distribution | schedule | " + " | ".join(f"p={t}" for t in threads) + " |")
            w("|---|---|" + "---|" * len(threads))
            for d in dists:
                for s in scheds:
                    base = med.get((d, s, grain, scheduler, 1))
                    cells = []
                    for t in threads:
                        m = med.get((d, s, grain, scheduler, t))
                        cells.append(f"{base / m:.2f}" if base and m else "–")
                    w(f"| {d} | {s} | " + " | ".join(cells) + " |")
            w("")
            w("### Time relative to `static` at the same thread count (< 1 = faster than static)")
            w("")
            w("| distribution | schedule | " + " | ".join(f"p={t}" for t in threads) + " |")
            w("|---|---|" + "---|" * len(threads))
            for d in dists:
                for s in scheds[1:]:
                    cells = []
                    for t in threads:
                        m = med.get((d, s, grain, scheduler, t))
                        st = med.get((d, "static", grain, scheduler, t))
                        cells.append(f"{m / st:.2f}" if m and st else "–")
                    w(f"| {d} | {s} | " + " | ".join(cells) + " |")
            w("")

    w("## Median times (ms) with 95% CI, largest thread count")
    w("")
    tmax = threads[-1]
    w("| scheduler | grain | distribution | schedule | median | CI |")
    w("|---|---|---|---|---|---|")
    for scheduler in schedulers:
        for grain in grains:
            for d in dists:
                for s in scheds:
                    k = (d, s, grain, scheduler, tmax)
                    if k in med:
                        lo, hi = ci[k]
                        w(f"| {scheduler} | {grain} | {d} | {s} | {med[k] * 1e3:.2f} | [{lo * 1e3:.2f}, {hi * 1e3:.2f}] |")
    w("")
    text = "\n".join(out) + "\n"
    (path.parent / "analysis.md").write_text(text, encoding="utf-8")
    sys.stdout.reconfigure(encoding="utf-8")
    print(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
