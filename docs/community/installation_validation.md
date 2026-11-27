# Installation validation (for evaluators)

This is a step-by-step check that Atlas installs and works on **your** machine. Run every step, write down what happened, and include the results in your feedback report. If a step fails, stop, copy the exact error text, and report it; please do not spend more than 15 minutes working around a failure, because the failure itself is what we need to know about.

## 0. Prerequisites

| Tool | Version | Check with |
|---|---|---|
| C++20 compiler | GCC ≥ 11, Clang ≥ 15, Apple Clang (Xcode 15+), or MSVC 2022 | `g++ --version`, `clang++ --version`, `cl` |
| CMake | ≥ 3.25 | `cmake --version` |
| Ninja (recommended) | any recent | `ninja --version` |
| Git | any | `git --version` |
| Python | ≥ 3.9 (only for helper scripts) | `python3 --version` |
| Network access | needed once: tests download a pinned GoogleTest | |

Windows: use either Visual Studio 2022 ("x64 Native Tools" prompt) or MSYS2 UCRT64 (put `<msys2>/ucrt64/bin` first on `PATH`).

## 1. Clone and build

```sh
git clone https://github.com/lokeshyarlagadda473/atlas atlas
cd atlas
cmake --preset release          # Windows/MSVC: cmake --preset msvc
cmake --build --preset release  # Windows/MSVC: cmake --build --preset msvc
```

Record: time taken, any warnings or errors.

## 2. Run the tests

```sh
ctest --preset release          # Windows/MSVC: ctest --preset msvc
```

Expected: `100% tests passed` (363 tests at the time of writing). Record the summary line; if anything fails, copy the names of the failing tests and attach `build/release/Testing/Temporary/LastTest.log`.

## 3. Run the examples

```sh
./build/release/examples/hello_atlas
./build/release/examples/parallel_loops
./build/release/examples/poisson_cg
./build/release/examples/graph_analytics
```

(On Windows add `.exe`; with the MSVC preset the binaries are under `build/msvc/examples/Release/`.) Each prints its results and exits with status 0. Timings printed by examples are illustrative only.

## 4. Install and use from another project

```sh
cmake --install build/release --prefix "$HOME/atlas-install"
cmake -S examples/consumer -B build-consumer -DCMAKE_PREFIX_PATH="$HOME/atlas-install"
cmake --build build-consumer
./build-consumer/consumer
```

Expected output ends with `bfs(99)=18` and exit status 0. Or run the scripted check: `python3 scripts/test/install_test.py --prefix "$HOME/atlas-install"`.

## 5. Use a module yourself

Write a small program of your own (it does not need to be large) that uses at least one module. Starting points:

- Runtime: `docs/tutorials/runtime.md` (thread pool, `parallel_for`, `parallel_reduce`, task graphs)
- Memory: `docs/tutorials/memory.md`
- Numerical: `docs/tutorials/numerical.md` (sparse matrices, CG/GMRES)
- Graph: `docs/tutorials/graph.md` (BFS, connected components, PageRank)
- Profiling: `docs/tutorials/profiling.md`

Build it against your installed Atlas exactly as `examples/consumer/CMakeLists.txt` does.

## 6. Checklist to copy into your report

```text
[ ] 1 build succeeded            time: ___ min   notes:
[ ] 2 all tests passed           summary line:
[ ] 3 examples ran               which:
[ ] 4 install + consumer worked
[ ] 5 own program using module:  ________  worked: yes / no
OS / compiler / CMake:
Help from the Atlas team needed: yes / no
```

## Known problems to check first

See `docs/troubleshooting.md` and `docs/known_limitations.md`. Report anything not listed there.
