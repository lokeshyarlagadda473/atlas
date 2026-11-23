#!/usr/bin/env python3
"""Run a research experiment defined by an AtlasBench config file.

Results are stored under research/results/<UTC timestamp>_<label>/ with the
exact config, command, raw results (JSON/CSV) and a generated report. Run the
matching analysis script afterwards, e.g. analyze_scheduling.py.

Usage:
  python research/experiment_scripts/run_experiment.py research/experiment_configs/scheduling_study.cfg \
      [--build-dir build/release]
"""

from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("config", type=Path)
    parser.add_argument("--build-dir", type=Path, default=REPO / "build" / "release")
    args = parser.parse_args()
    cmd = [sys.executable, str(REPO / "scripts" / "benchmark" / "run_benchmarks.py"),
           "--config", str(args.config), "--build-dir", str(args.build_dir),
           "--results-root", str(REPO / "research" / "results")]
    return subprocess.call(cmd)


if __name__ == "__main__":
    sys.exit(main())
