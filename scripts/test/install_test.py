#!/usr/bin/env python3
"""Verify that an installed Atlas can be consumed by an external CMake project.

Creates a throw-away project outside the source tree that calls
find_package(Atlas 0.1 REQUIRED), links Atlas::atlas, builds it and runs it.

Usage: python scripts/test/install_test.py --prefix /path/to/install [--generator Ninja]
"""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
import tempfile
from pathlib import Path

CMAKELISTS = """cmake_minimum_required(VERSION 3.21)
project(atlas_consumer LANGUAGES CXX)
find_package(Atlas 0.1 REQUIRED COMPONENTS runtime compute graph)
add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE Atlas::atlas)
"""

MAIN = r"""#include <atlas/atlas.hpp>
#include <iostream>

int main() {
  atlas::runtime::ThreadPool pool({.num_threads = 2});
  const atlas::runtime::ExecutionPolicy par(pool);
  auto a = atlas::compute::poisson_2d(32, 32);
  atlas::compute::Vector b(a.rows(), 1.0), x(a.rows(), 0.0);
  auto r = atlas::compute::conjugate_gradient(par, atlas::compute::CsrOperator(a), b, x);
  auto g = atlas::graph::CsrGraph::from_edge_list(atlas::graph::make_grid_2d(10, 10), {.symmetrize = true});
  auto d = atlas::graph::bfs(par, g, 0);
  std::cout << "Atlas " << atlas::version_string() << ": cg converged=" << r.converged()
            << " iterations=" << r.iterations << " bfs(99)=" << d[99] << "\n";
  return (r.converged() && d[99] == 18) ? 0 : 1;
}
"""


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
        src.mkdir()
        (src / "CMakeLists.txt").write_text(CMAKELISTS)
        (src / "main.cpp").write_text(MAIN)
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
