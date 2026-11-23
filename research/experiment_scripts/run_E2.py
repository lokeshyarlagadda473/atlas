#!/usr/bin/env python3
"""Run experiment E2 exactly as registered in research/research_questions/H2_prospective.md.

For each of `blocks` blocks, runs one atlas-bench process per thread count, with the
thread counts in a seeded random order (different per block). All per-process
results are kept; analyze_E2.py pools them.

Output: research/results/<UTC timestamp>_<label>/block<k>_p<threads>/results.json
        plus config.cfg, order.json (the realized run order) and command.txt.

Usage: python research/experiment_scripts/run_E2.py [--build-dir build/release] [--config ...]
Standard library only.
"""

from __future__ import annotations

import argparse
import datetime as dt
import json
import random
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]


def parse_cfg(path: Path) -> dict[str, str]:
    cfg = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if "=" in line:
            k, v = line.split("=", 1)
            cfg[k.strip()] = v.strip()
    return cfg


def find_exe(build_dir: Path) -> Path:
    for name in ("atlas-bench.exe", "atlas-bench"):
        for cand in (build_dir / "benchmarks" / name, build_dir / name,
                     build_dir / "benchmarks" / "framework" / name):
            if cand.exists():
                return cand
    raise SystemExit(f"atlas-bench not found under {build_dir}")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--build-dir", type=Path, default=REPO / "build" / "release")
    ap.add_argument("--config", type=Path, default=REPO / "research" / "experiment_configs" / "scheduling_E2.cfg")
    ap.add_argument("--results-root", type=Path, default=REPO / "research" / "results")
    args = ap.parse_args()
    cfg = parse_cfg(args.config)
    exe = find_exe(args.build_dir.resolve())
    threads = [int(t) for t in cfg["threads"].split(",")]
    blocks = int(cfg["blocks"])
    rng = random.Random(int(cfg["order_seed"]))

    stamp = dt.datetime.now(dt.timezone.utc).strftime("%Y%m%dT%H%M%SZ")
    out_root = args.results_root / f"{stamp}_{cfg['label']}"
    out_root.mkdir(parents=True, exist_ok=False)
    shutil.copyfile(args.config, out_root / "config.cfg")

    order = []
    for b in range(blocks):
        ts = threads[:]
        rng.shuffle(ts)
        order.append(ts)
    (out_root / "order.json").write_text(json.dumps(order) + "\n", encoding="utf-8")
    (out_root / "command.txt").write_text(
        f"{exe.name} --filter {cfg['filter']} --sizes {cfg['sizes']} --threads <p> --schedulers {cfg['schedulers']} "
        f"--warmup {cfg['warmup']} --repetitions {cfg['repetitions']} --out block<k>_p<p>  (order: order.json)\n",
        encoding="utf-8")

    status = 0
    for b, ts in enumerate(order):
        for p in ts:
            out = out_root / f"block{b}_p{p}"
            out.mkdir()
            cmd = [str(exe), "--filter", cfg["filter"], "--sizes", cfg["sizes"], "--threads", str(p),
                   "--schedulers", cfg["schedulers"], "--warmup", cfg["warmup"],
                   "--repetitions", cfg["repetitions"], "--out", str(out), "--quiet",
                   "--label", f"{cfg['label']}-block{b}-p{p}"]
            print(f"block {b} p={p}", flush=True)
            rc = subprocess.call(cmd)
            status = status or rc
    print(f"results: {out_root}")
    return status


if __name__ == "__main__":
    sys.exit(main())
