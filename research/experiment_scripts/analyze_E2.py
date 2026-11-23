#!/usr/bin/env python3
"""Pre-specified analysis of experiment E2 (research/research_questions/H2_prospective.md).

Written and committed before any E2 data existed. It implements the decision rules
of H2a-H2d exactly as registered, plus the noise controls, and prints descriptive
tables for everything else. It states outcomes (supported / refuted / inconclusive)
mechanically; interpretation belongs in the report, which must not claim more.

Usage: python research/experiment_scripts/analyze_E2.py research/results/<E2 run dir> [--out analysis.md]
Standard library only.
"""

from __future__ import annotations

import argparse
import json
import random
import statistics
import sys
from collections import defaultdict
from pathlib import Path

MARGIN = 1.05
RESAMPLES = 5000
SEED = 20261124
ALPHA = 0.05


def load(run_dir: Path):
    """-> {(dist, schedule, grain, scheduler, threads): {block: [samples]}}, metadata, failures"""
    data = defaultdict(lambda: defaultdict(list))
    meta, failed = None, []
    for sub in sorted(run_dir.glob("block*_p*")):
        block = int(sub.name.split("_")[0][len("block"):])
        res = json.loads((sub / "results.json").read_text(encoding="utf-8"))
        meta = meta or res["metadata"]
        for r in res["results"]:
            if r["name"] != "research.irregular_loop":
                continue
            p = r["params"]
            key = (p["distribution"], p["schedule"], str(p["grain"]), r["scheduler"], r["threads"])
            if not r["verified"]:
                failed.append((key, block))
                continue
            data[key][block].extend(r["samples_s"])
    return data, meta, failed


def pooled(data, key):
    return [s for b in sorted(data[key]) for s in data[key][b]]


def boot_ratio(num: list[float], den: list[float]):
    """Resampled median(num)/median(den); returns (point, lo, hi, resamples)."""
    rng = random.Random(SEED)
    rs = []
    for _ in range(RESAMPLES):
        rs.append(statistics.median(rng.choices(num, k=len(num))) / statistics.median(rng.choices(den, k=len(den))))
    rs.sort()
    return statistics.median(num) / statistics.median(den), rs[int(0.025 * RESAMPLES)], rs[int(0.975 * RESAMPLES) - 1], rs


def p_superior(rs):  # H1: R > 1
    return (sum(1 for r in rs if r <= 1.0) + 1) / (len(rs) + 1)


def p_noninferior(rs):  # H1: R <= MARGIN
    return (sum(1 for r in rs if r > MARGIN) + 1) / (len(rs) + 1)


def p_equivalent(rs):  # H1: 1/MARGIN <= R <= MARGIN
    return (max(sum(1 for r in rs if r > MARGIN), sum(1 for r in rs if r < 1 / MARGIN)) + 1) / (len(rs) + 1)


def holm(pvals: dict[str, float]) -> dict[str, float]:
    order = sorted(pvals, key=pvals.get)
    m, adj, running = len(order), {}, 0.0
    for i, k in enumerate(order):
        running = max(running, min(1.0, (m - i) * pvals[k]))
        adj[k] = running
    return adj


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("run_dir", type=Path)
    ap.add_argument("--out", type=Path, default=None)
    args = ap.parse_args()
    data, meta, failed = load(args.run_dir)
    if meta is None:
        print("no block results found", file=sys.stderr)
        return 1

    S, D, WS, CQ = "static", "dynamic", "work_stealing", "central_queue"
    # (id, test label, kind, numerator key, denominator key); R = median(num)/median(den)
    tests = []
    for p in (4, 8, 16):
        tests.append(("H2a", f"uniform p={p}: T_static/T_dynamic64", "noninferior",
                      ("uniform", S, "auto", WS, p), ("uniform", D, "64", WS, p)))
    tests.append(("H2b", "linear p=16: T_static/T_dynamic(auto)", "superior",
                  ("linear", S, "auto", WS, 16), ("linear", D, "auto", WS, 16)))
    for p in (8, 16):
        tests.append(("H2c", f"heavy_tail p={p}: T_static/T_dynamic64", "superior",
                      ("heavy_tail", S, "auto", WS, p), ("heavy_tail", D, "64", WS, p)))
    for sched, grain in ((S, "auto"), (D, "64")):
        for p in (4, 16):
            tests.append(("H2d", f"uniform {sched}/{grain} p={p}: T_central/T_ws", "equivalent",
                          ("uniform", sched, grain, CQ, p), ("uniform", sched, grain, WS, p)))

    rows, pv = [], {}
    for i, (hid, label, kind, num, den) in enumerate(tests):
        if num not in data or den not in data:
            rows.append((hid, label, kind, None))
            continue
        point, lo, hi, rs = boot_ratio(pooled(data, num), pooled(data, den))
        pfun = {"superior": p_superior, "noninferior": p_noninferior, "equivalent": p_equivalent}[kind]
        pv[str(i)] = pfun(rs)
        rows.append((hid, label, kind, (point, lo, hi, pv[str(i)], str(i))))
    adj = holm(pv)

    def test_ok(kind, lo, hi, padj):
        if kind == "superior":
            return lo > 1.0 and padj < ALPHA
        if kind == "noninferior":
            return hi <= MARGIN and padj < ALPHA
        return lo >= 1 / MARGIN and hi <= MARGIN and padj < ALPHA

    out: list[str] = []
    w = out.append
    plat = meta["platform"]
    w(f"# E2 analysis: {args.run_dir.name}")
    w("")
    w(f"Machine: {plat['cpu_model']} ({plat['logical_cores']} logical cores), {meta['atlas']['compiler']}, "
      f"Atlas {meta['atlas']['version']} commit {meta['atlas']['git_commit']}. "
      f"Blocks: {len({b for k in data for b in data[k]})}; samples per configuration: "
      f"{len(next(iter(data.values())) and pooled(data, next(iter(data))))}.")
    w("")
    if failed:
        w(f"**{len(failed)} instance(s) failed verification and are excluded:** {failed}")
        w("")

    # Noise controls
    w("## Noise controls (H2-noise)")
    w("")
    w("At p = 1 all schedules do identical work per distribution and scheduler.")
    w("")
    w("| distribution | scheduler | configs | min median (ms) | max median (ms) | max/min | flag |")
    w("|---|---|---|---|---|---|---|")
    noisy = False
    for dist in sorted({k[0] for k in data}):
        for sch in sorted({k[3] for k in data}):
            meds = [statistics.median(pooled(data, k)) for k in data if k[0] == dist and k[3] == sch and k[4] == 1]
            if not meds:
                continue
            ratio = max(meds) / min(meds)
            flag = "NOISY (>10%)" if ratio > 1.10 else "ok"
            noisy = noisy or ratio > 1.10
            w(f"| {dist} | {sch} | {len(meds)} | {min(meds) * 1e3:.2f} | {max(meds) * 1e3:.2f} | {ratio:.3f} | {flag} |")
    w("")
    drifty = []
    for k in sorted(data):
        bm = [statistics.median(v) for v in data[k].values() if v]
        if len(bm) > 1 and max(bm) / min(bm) > 1.10:
            drifty.append((k, max(bm) / min(bm)))
    w(f"Configurations whose block medians differ by more than 10%: {len(drifty)} of {len(data)}.")
    for k, r in drifty[:15]:
        w(f"- {k}: block max/min = {r:.2f}")
    w("")
    if noisy:
        w("**The run is flagged NOISY: per the protocol, confirmatory outcomes whose margin is within the noise are inconclusive.**")
        w("")

    # Confirmatory tests
    w("## Confirmatory tests (Holm-adjusted across all tests, family-wise α = 0.05)")
    w("")
    w("R = median(first) / median(second) as labelled; 95% bootstrap CI.")
    w("")
    w("| hyp | comparison | rule | R [95% CI] | p (one-sided) | p (Holm) | passes |")
    w("|---|---|---|---|---|---|---|")
    by_h = defaultdict(list)
    for hid, label, kind, res in rows:
        if res is None:
            w(f"| {hid} | {label} | {kind} | missing data | | | no |")
            by_h[hid].append(None)
            continue
        point, lo, hi, p, idx = res
        ok = test_ok(kind, lo, hi, adj[idx])
        by_h[hid].append((ok, kind, lo, hi))
        w(f"| {hid} | {label} | {kind} | {point:.3f} [{lo:.3f}, {hi:.3f}] | {p:.4f} | {adj[idx]:.4f} | {'yes' if ok else 'no'} |")
    w("")
    w("## Outcomes (mechanical, from the registered rules)")
    w("")
    for hid in ("H2a", "H2b", "H2c", "H2d"):
        items = by_h.get(hid, [])
        if not items or any(i is None for i in items):
            outcome = "inconclusive (missing data)"
        elif all(i[0] for i in items):
            outcome = "SUPPORTED"
        else:
            # refutation rules as registered
            if hid == "H2a":
                refuted = any(i[2] > MARGIN for i in items)  # CI entirely above the margin
            elif hid == "H2b":
                refuted = any(i[3] < 1.0 or (i[2] >= 1 / MARGIN and i[3] <= MARGIN) for i in items)
            elif hid == "H2c":
                refuted = any(i[3] < 1.0 or (i[2] >= 1 / MARGIN and i[3] <= MARGIN) for i in items)
            else:  # H2d: any CI outside the margin
                refuted = any(i[2] > MARGIN or i[3] < 1 / MARGIN for i in items)
            outcome = "REFUTED" if refuted else "inconclusive"
        if noisy and outcome != "inconclusive (missing data)":
            outcome += " (run flagged noisy: treat as inconclusive unless the effect exceeds the noise)"
        w(f"- **{hid}**: {outcome}")
    w("")

    # Exploratory descriptive table
    w("## Exploratory descriptive results (no claims)")
    w("")
    w("Median time (ms) [95% bootstrap CI of the median] and speedup vs the same configuration at p = 1.")
    w("")
    w("| distribution | schedule | grain | scheduler | p | median ms | CI | CV | speedup |")
    w("|---|---|---|---|---|---|---|---|---|")
    rng_cache = {}
    for k in sorted(data):
        s = pooled(data, k)
        m = statistics.median(s)
        rng = random.Random(SEED)
        meds = sorted(statistics.median(rng.choices(s, k=len(s))) for _ in range(2000))
        base = (k[0], k[1], k[2], k[3], 1)
        sp = statistics.median(pooled(data, base)) / m if base in data else float("nan")
        cv = statistics.stdev(s) / statistics.mean(s) if len(s) > 1 else 0.0
        w(f"| {k[0]} | {k[1]} | {k[2]} | {k[3]} | {k[4]} | {m * 1e3:.2f} | "
          f"[{meds[49] * 1e3:.2f}, {meds[1949] * 1e3:.2f}] | {cv:.2f} | {sp:.2f} |")
    w("")
    text = "\n".join(out)
    sys.stdout.reconfigure(encoding="utf-8")
    print(text)
    (args.out or args.run_dir / "analysis.md").write_text(text + "\n", encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
