#!/usr/bin/env python3
"""Create release archives: a source tarball (from git, if available) and an
archive of the CMake install tree, plus SHA-256 checksums.

Usage: python scripts/release/package.py --version 0.1.0 --build-dir build/ci --out dist
"""

from __future__ import annotations

import argparse
import hashlib
import platform
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--version", required=True)
    parser.add_argument("--build-dir", type=Path, required=True)
    parser.add_argument("--out", type=Path, default=REPO / "dist")
    args = parser.parse_args()
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    artifacts = []

    if (REPO / ".git").exists() and shutil.which("git"):
        src = out / f"atlas-{args.version}-src.tar.gz"
        subprocess.run(["git", "archive", "--format=tar.gz", f"--prefix=atlas-{args.version}/",
                        "-o", str(src), "HEAD"], cwd=REPO, check=True)
        artifacts.append(src)
    else:
        print("not a git checkout: skipping source archive", file=sys.stderr)

    system = platform.system().lower()
    with tempfile.TemporaryDirectory() as tmp:
        prefix = Path(tmp) / f"atlas-{args.version}-{system}-{platform.machine().lower()}"
        subprocess.run(["cmake", "--install", str(args.build_dir), "--prefix", str(prefix)], check=True)
        archive = shutil.make_archive(str(out / prefix.name), "gztar", root_dir=tmp, base_dir=prefix.name)
        artifacts.append(Path(archive))

    lines = [f"{sha256(a)}  {a.name}" for a in artifacts]
    (out / "SHA256SUMS").write_text("\n".join(lines) + "\n", encoding="utf-8")
    for line in lines:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
