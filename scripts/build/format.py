#!/usr/bin/env python3
"""Format (or check formatting of) all Atlas C++ sources with clang-format.

Usage:
  python scripts/build/format.py            # rewrite files in place
  python scripts/build/format.py --check    # exit 1 if any file would change
"""

from __future__ import annotations

import argparse
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
SOURCE_DIRS = ["include", "src", "tests", "examples", "benchmarks"]
EXTENSIONS = {".hpp", ".cpp", ".h", ".cc"}


def sources() -> list[Path]:
    files = []
    for d in SOURCE_DIRS:
        files += [p for p in (REPO / d).rglob("*") if p.suffix in EXTENSIONS]
    return sorted(files)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--clang-format", default="clang-format")
    args = parser.parse_args()
    exe = shutil.which(args.clang_format)
    if exe is None:
        print(f"{args.clang_format} not found on PATH", file=sys.stderr)
        return 2
    files = sources()
    if args.check:
        bad = []
        for f in files:
            formatted = subprocess.run([exe, "--style=file", str(f)], cwd=REPO, capture_output=True, check=True).stdout
            if formatted != f.read_bytes():
                bad.append(f.relative_to(REPO).as_posix())
        for b in bad:
            print(f"needs formatting: {b}")
        print(f"{len(files)} files checked, {len(bad)} need formatting")
        return 1 if bad else 0
    subprocess.run([exe, "--style=file", "-i", *map(str, files)], cwd=REPO, check=True)
    print(f"formatted {len(files)} files")
    return 0


if __name__ == "__main__":
    sys.exit(main())
