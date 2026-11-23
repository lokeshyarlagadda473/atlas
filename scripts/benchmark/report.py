#!/usr/bin/env python3
"""Generate a Markdown report from an AtlasBench results.json file.

Every number in the report is read from the results file; nothing is
estimated or extrapolated. Speedups are computed only between instances of
the same benchmark, size, scheduler and parameters, relative to the
smallest thread count that was actually measured.

Usage: python scripts/benchmark/report.py path/to/results.json > report.md
"""

from __future__ import annotations

import json
import sys
from collections import defaultdict
from pathlib import Path


def _fmt_time(seconds: float) -> str:
    if seconds >= 1:
        return f"{seconds:.3f} s"
    if seconds >= 1e-3:
        return f"{seconds * 1e3:.3f} ms"
    return f"{seconds * 1e6:.1f} µs"


def _fmt_rate(value: float, unit: str) -> str:
    if value <= 0:
        return "–"
    for scale, prefix in ((1e9, "G"), (1e6, "M"), (1e3, "k")):
        if value >= scale:
            return f"{value / scale:.2f} {prefix}{unit}/s"
    return f"{value:.1f} {unit}/s"


def _params(p: dict) -> str:
    return ", ".join(f"{k}={v}" for k, v in sorted(p.items())) or "–"


def render(path: Path) -> str:
    data = json.loads(Path(path).read_text(encoding="utf-8"))
    meta = data["metadata"]
    atlas = meta["atlas"]
    plat = meta["platform"]
    results = data["results"]
    lines: list[str] = []
    w = lines.append

    w(f"# AtlasBench report: {meta.get('label') or 'unlabelled run'}")
    w("")
    w("Generated from `results.json`. All values are measured; see the raw samples in that file.")
    w("")
    w("## Environment")
    w("")
    w("| Property | Value |")
    w("|---|---|")
    w(f"| Timestamp (UTC) | {meta['timestamp_utc']} |")
    w(f"| Atlas | {atlas['version']} (commit {atlas['git_commit']}, {atlas['build_type']}) |")
    w(f"| Compiler | {atlas['compiler']} |")
    w(f"| Sanitizer | {atlas['sanitizer'] or 'none'} |")
    w(f"| OS / arch | {plat['os']} / {plat['arch']} |")
    w(f"| CPU | {plat['cpu_model']} |")
    w(f"| Logical cores | {plat['logical_cores']} |")
    w(f"| Memory | {plat['total_memory_bytes'] / 2**30:.1f} GiB |")
    w(f"| CPU features | {', '.join(plat['cpu_features']) or 'unknown'} |")
    w(f"| Warm-up / repetitions | {meta['settings']['warmup']} / {meta['settings']['repetitions']} |")
    w("")

    failed = [r for r in results if not r["verified"]]
    if failed:
        w("## ⚠ Verification failures")
        w("")
        for r in failed:
            w(f"- `{r['name']}` ({r['size']}, threads={r['threads']}): {r['error'] or 'verify() returned false'}")
        w("")
        w("Timings of failed instances must not be used.")
        w("")

    by_name: dict[str, list[dict]] = defaultdict(list)
    for r in results:
        by_name[r["name"]].append(r)

    w("## Results")
    w("")
    w("Median of the measured repetitions; CV = stddev / mean (values above ~0.05 indicate a noisy measurement). "
      "Speedup is relative to the smallest measured thread count of the same configuration.")
    for name in sorted(by_name):
        rows = by_name[name]
        w("")
        w(f"### `{name}`")
        w("")
        w("| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |")
        w("|---|---|---|---|---|---|---|---|---|---|---|")
        groups: dict[tuple, list[dict]] = defaultdict(list)
        for r in rows:
            key = (r["size"], r["scheduler"], json.dumps(r["params"], sort_keys=True))
            groups[key].append(r)
        for key in sorted(groups):
            grp = sorted(groups[key], key=lambda r: r["threads"])
            base = next((r for r in grp if r["verified"] and r["stats"]["median"] > 0), None)
            for r in grp:
                s = r["stats"]
                thr = r["items_per_run"] / s["median"] if r["items_per_run"] and s["median"] else 0.0
                speedup = (f"{base['stats']['median'] / s['median']:.2f}×"
                           if base and r is not base and s["median"] > 0 and r["threads"] > 0 else "–")
                w(f"| {r['size']} | {r['n']} | {r['threads'] or 'seq'} | {r['scheduler']} | {_params(r['params'])} | "
                  f"{_fmt_time(s['median'])} | {_fmt_time(s['p10'])}–{_fmt_time(s['p90'])} | {s['cv']:.3f} | "
                  f"{_fmt_rate(thr, r['items_unit'])} | {speedup} | {'yes' if r['verified'] else '**no**'} |")
    w("")
    w("## Interpretation limits")
    w("")
    w("- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.")
    w("- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.")
    w("- Baselines are in-tree sequential references, not external libraries. No comparison with "
      "Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.")
    w("")
    return "\n".join(lines)


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__, file=sys.stderr)
        return 1
    sys.stdout.reconfigure(encoding="utf-8")
    print(render(Path(sys.argv[1])))
    return 0


if __name__ == "__main__":
    sys.exit(main())
