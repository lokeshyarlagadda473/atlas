#!/usr/bin/env python3
"""Verify that an installed Atlas can be consumed by an external CMake project.

Copies examples/consumer (a stand-alone project) outside the source tree, configures it
with find_package(Atlas 0.1 REQUIRED), links Atlas::atlas, builds it and runs it.

Usage: python scripts/test/install_test.py --prefix /path/to/install [--generator Ninja]
"""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
import shutil
import tempfile
from pathlib import Path


CONSUMER = Path(__file__).resolve().parents[2] / "examples" / "consumer"


def run(cmd: list[str], cwd: Path) -> None:
    print("+", " ".join(cmd), flush=True)
    subprocess.run(cmd, cwd=cwd, check=True)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--prefix", type=Path, required=True)
    parser.add_argument("--generator", default="Ninja")
    parser.add_argument("--cxx", default=None, help="C++ compiler for the consumer project")
    args = parser.parse_args()
    prefix = args.prefix.resolve()
    with tempfile.TemporaryDirectory(prefix="atlas-consumer-") as tmp:
        src = Path(tmp) / "src"
        build = Path(tmp) / "build"
        shutil.copytree(CONSUMER, src)
        configure = ["cmake", "-S", str(src), "-B", str(build), "-G", args.generator,
                     f"-DCMAKE_PREFIX_PATH={prefix}", "-DCMAKE_BUILD_TYPE=Release"]
        if args.cxx:
            configure.append(f"-DCMAKE_CXX_COMPILER={args.cxx}")
        run(configure, Path(tmp))
        run(["cmake", "--build", str(build)], Path(tmp))
        exe = build / ("consumer.exe" if os.name == "nt" else "consumer")
        run([str(exe)], Path(tmp))
    print("install test passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
