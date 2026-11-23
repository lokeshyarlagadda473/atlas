#!/usr/bin/env python3
"""Compare two AtlasBench results.json files and detect regressions.

An instance (name, size, threads, scheduler, params) is flagged as a
REGRESSION when both hold:
  1. its median time increased by more than --threshold (default 10%), and
  2. the candidate's p10 is above the baseline's p90 (the central
     distributions do not overlap), which guards against flagging noise.
IMPROVEMENT is the symmetric case. Everything else is "unchanged".

Exit status: 0 if no regressions, 1 if at least one regression, 2 on error.
Only compare results from the same machine and build configuration; the
script warns when the metadata differ.

Usage: python scripts/benchmark/compare.py baseline.json candidate.json [--threshold 0.10]
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path


def _key(r: dict) -> tuple:
    return (r["name"], r["size"], r["threads"], r["scheduler"], json.dumps(r["params"], sort_keys=True))


def compare(baseline: dict, candidate: dict, threshold: float) -> tuple[list[tuple], list[str]]:
    warnings = []
    bm, cm = baseline["metadata"], candidate["metadata"]
    for field in ("cpu_model", "os", "logical_cores"):
        if bm["platform"][field] != cm["platform"][field]:
            warnings.append(f"platform.{field} differs: {bm['platform'][field]!r} vs {cm['platform'][field]!r}")
    for field in ("compiler", "build_type"):
        if bm["atlas"][field] != cm["atlas"][field]:
            warnings.append(f"atlas.{field} differs: {bm['atlas'][field]!r} vs {cm['atlas'][field]!r}")

    base = {_key(r): r for r in baseline["results"] if r["verified"]}
    rows = []
    for r in candidate["results"]:
        k = _key(r)
        if k not in base:
            continue
        if not r["verified"]:
            rows.append((k, "UNVERIFIED", 0.0))
            continue
        b, c = base[k]["stats"], r["stats"]
        if b["median"] <= 0:
            continue
        change = c["median"] / b["median"] - 1.0
        if change > threshold and c["p10"] > b["p90"]:
            verdict = "REGRESSION"
        elif change < -threshold and c["p90"] < b["p10"]:
            verdict = "IMPROVEMENT"
        else:
            verdict = "unchanged"
        rows.append((k, verdict, change))
    return rows, warnings


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("candidate", type=Path)
    parser.add_argument("--threshold", type=float, default=0.10)
    args = parser.parse_args()
    try:
        baseline = json.loads(args.baseline.read_text(encoding="utf-8"))
        candidate = json.loads(args.candidate.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"compare.py: {exc}", file=sys.stderr)
        return 2
    rows, warnings = compare(baseline, candidate, args.threshold)
    for w in warnings:
        print(f"warning: {w}")
    if not rows:
        print("no comparable instances")
        return 2
    regressions = 0
    for (name, size, threads, sched, params), verdict, change in sorted(rows):
        regressions += verdict in ("REGRESSION", "UNVERIFIED")
        print(f"{verdict:12s} {change:+7.1%}  {name} size={size} threads={threads} {sched} {params}")
    print(f"\n{len(rows)} compared, {regressions} regression(s) at threshold {args.threshold:.0%}")
    return 1 if regressions else 0


if __name__ == "__main__":
    sys.exit(main())
