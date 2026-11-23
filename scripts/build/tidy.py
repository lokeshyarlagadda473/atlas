#!/usr/bin/env python3
"""Run clang-tidy (configured by .clang-tidy) over the library sources.

Requires a configured build directory containing compile_commands.json
(all Atlas presets export it).

Usage: python scripts/build/tidy.py --build-dir build/debug [--clang-tidy clang-tidy-18] [-j 8]
Exit status is 1 if clang-tidy reports any warning.
"""

from __future__ import annotations

import argparse
import concurrent.futures as cf
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--build-dir", type=Path, required=True)
    parser.add_argument("--clang-tidy", default="clang-tidy")
    parser.add_argument("-j", "--jobs", type=int, default=8)
    parser.add_argument("--extra-arg", action="append", default=[], help="passed through to clang-tidy")
    args = parser.parse_args()
    exe = shutil.which(args.clang_tidy) or (args.clang_tidy if Path(args.clang_tidy).exists() else None)
    if exe is None:
        print(f"{args.clang_tidy} not found", file=sys.stderr)
        return 2
    if not (args.build_dir / "compile_commands.json").exists():
        print(f"{args.build_dir}/compile_commands.json missing; configure the build first", file=sys.stderr)
        return 2
    files = sorted((REPO / "src").rglob("*.cpp"))

    def run(f: Path) -> tuple[Path, str]:
        cmd = [exe, "-p", str(args.build_dir), "--quiet", *(f"--extra-arg={a}" for a in args.extra_arg), str(f)]
        proc = subprocess.run(cmd, cwd=REPO, capture_output=True, text=True)
        out = "\n".join(line for line in proc.stdout.splitlines() if "warning:" in line or "error:" in line)
        return f, out

    findings = 0
    with cf.ThreadPoolExecutor(args.jobs) as pool:
        for f, out in pool.map(run, files):
            if out:
                findings += out.count("\n") + 1
                print(out)
    print(f"clang-tidy: {len(files)} files, {findings} finding(s)")
    return 1 if findings else 0


if __name__ == "__main__":
    sys.exit(main())
