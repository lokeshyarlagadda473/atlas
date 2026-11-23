#!/usr/bin/env python3
"""Check that a release tag (vX.Y.Z) matches the version in CMakeLists.txt,
CITATION.cff and CHANGELOG.md, and that release notes exist.

Usage: python scripts/release/check_version.py v0.1.0
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]


def main() -> int:
    if len(sys.argv) != 2 or not re.fullmatch(r"v\d+\.\d+\.\d+", sys.argv[1]):
        print(__doc__, file=sys.stderr)
        return 2
    version = sys.argv[1][1:]
    problems = []
    cmake = (REPO / "CMakeLists.txt").read_text(encoding="utf-8")
    m = re.search(r"project\(Atlas\s+VERSION\s+(\d+\.\d+\.\d+)", cmake)
    if not m or m.group(1) != version:
        problems.append(f"CMakeLists.txt project version is {m.group(1) if m else '?'}")
    cff = (REPO / "CITATION.cff").read_text(encoding="utf-8")
    if f"version: {version}" not in cff:
        problems.append("CITATION.cff version does not match")
    if f"## [{version}]" not in (REPO / "CHANGELOG.md").read_text(encoding="utf-8"):
        problems.append("CHANGELOG.md has no section for this version")
    if not (REPO / "docs" / "release_notes" / f"v{version}.md").exists():
        problems.append(f"docs/release_notes/v{version}.md is missing")
    for p in problems:
        print(f"version check: {p}", file=sys.stderr)
    if not problems:
        print(f"version {version}: consistent")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
