#!/usr/bin/env python3
"""Run AtlasBench reproducibly and store raw results with a generated report.

Creates benchmarks/results/<UTC timestamp>_<label>/ containing:
  results.json   raw samples, statistics, hardware/compiler/build metadata
  results.csv    one row per benchmark instance
  config.cfg     the exact configuration used
  command.txt    the exact command line
  report.md      Markdown report generated from results.json

Only the Python standard library is required.
"""

from __future__ import annotations

import argparse
import json
import datetime as dt
import os
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import report  # noqa: E402  (local module)


def find_executable(build_dir: Path) -> Path:
    for name in ("atlas-bench.exe", "atlas-bench"):
        for candidate in (build_dir / "benchmarks" / name, build_dir / name):
            if candidate.exists():
                return candidate
        # Multi-config generators (Visual Studio) put binaries in a config folder.
        for config in ("Release", "RelWithDebInfo"):
            candidate = build_dir / "benchmarks" / config / name
            if candidate.exists():
                return candidate
    raise SystemExit(f"atlas-bench not found under {build_dir}; build with -DATLAS_BUILD_BENCHMARKS=ON")


def read_label(config: Path) -> str:
    for line in config.read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if line.startswith("label") and "=" in line:
            return line.split("=", 1)[1].strip()
    return config.stem


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--config", type=Path, default=REPO / "benchmarks" / "configs" / "default.cfg")
    parser.add_argument("--build-dir", type=Path, default=REPO / "build" / "release")
    parser.add_argument("--results-root", type=Path, default=REPO / "benchmarks" / "results")
    parser.add_argument("--allow-commit-mismatch", action="store_true",
                        help="keep a run whose embedded commit differs from the checked-out HEAD")
    parser.add_argument("extra", nargs="*", help="extra arguments passed to atlas-bench (after --)")
    args = parser.parse_args()

    exe = find_executable(args.build_dir.resolve())
    args.config = args.config.resolve()
    args.results_root = args.results_root.resolve()
    label = read_label(args.config)
    stamp = dt.datetime.now(dt.timezone.utc).strftime("%Y%m%dT%H%M%SZ")
    out_dir = args.results_root / f"{stamp}_{label}"
    out_dir.mkdir(parents=True, exist_ok=False)
    shutil.copyfile(args.config, out_dir / "config.cfg")

    command = [str(exe), "--config", str(args.config), "--out", str(out_dir), *args.extra]

    def portable(p: Path) -> str:
        # Record repo-relative paths so results never embed local user names.
        try:
            return p.relative_to(REPO).as_posix()
        except ValueError:
            return p.name

    recorded = [portable(exe), "--config", portable(args.config), "--out", portable(out_dir), *args.extra]
    (out_dir / "command.txt").write_text(" ".join(recorded) + "\n", encoding="utf-8")
    print("running:", " ".join(command), flush=True)
    status = subprocess.call(command)
    if not (out_dir / "results.json").exists():
        print("atlas-bench produced no results.json", file=sys.stderr)
        return status or 1
    # The commit id is embedded when CMake configures the build. A build that
    # was not reconfigured after a checkout reports a stale commit, which would
    # give the results false provenance.
    embedded = json.loads((out_dir / "results.json").read_text(encoding="utf-8"))["metadata"]["atlas"]["git_commit"]
    try:
        head = subprocess.run(["git", "rev-parse", "HEAD"], cwd=REPO, capture_output=True, text=True,
                              check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        head = ""
    if head and not head.startswith(embedded) and not args.allow_commit_mismatch:
        print(f"ERROR: the binary reports commit {embedded} but HEAD is {head[:12]}; reconfigure the build "
              f"(cmake {args.build_dir}) and rebuild, or pass --allow-commit-mismatch. Results kept in {out_dir} "
              "for inspection; do not publish them as measurements of HEAD.", file=sys.stderr)
        return 2
    (out_dir / "report.md").write_text(report.render(out_dir / "results.json"), encoding="utf-8")
    print(f"results: {out_dir}")
    if status != 0:
        print(f"atlas-bench exited with status {status} (some results failed verification)", file=sys.stderr)
    return status


if __name__ == "__main__":
    sys.exit(main())
