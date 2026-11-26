# First-time developer guide

This guide takes you from "never seen Atlas" to "built it, used it, and know where to change it" in about an hour. It assumes you know C++ and CMake. It also serves as the developer onboarding guide for new contributors.

## 1. What Atlas is (5 minutes)

Atlas is a C++20 library of building blocks for parallel computing on multicore CPUs:

| Module | Use it for | Start with |
|---|---|---|
| `runtime` | thread pool, `parallel_for` / `parallel_reduce` with four schedules, task groups, cancellation, DAG task graphs | `examples/runtime/hello_atlas.cpp` |
| `memory` | arenas, fixed-block pools, buffer pools, allocation tracking | `examples/runtime/memory_pools.cpp` |
| `compute` | sparse (COO/CSR/CSC) and dense matrices, SpMV, GEMM, CG and GMRES solvers, Matrix Market I/O | `examples/numerical/poisson_cg.cpp` |
| `graph` | CSR graphs, BFS, connected components, PageRank, generators | `examples/graph/graph_analytics.cpp` |
| `profiling` | region profiler, Chrome trace export | `examples/advanced/profiled_pipeline.cpp` |
| AtlasBench | reproducible benchmarks with raw samples and verification | `docs/performance/benchmarking.md` |

Two design rules explain most of the API: every parallel algorithm takes an `ExecutionPolicy` (sequential, or a pool plus schedule/grain/cancellation), and every reduction is **deterministic** (bitwise identical for any thread count).

Read [known limitations](../known_limitations.md) now, so you know what Atlas does not do.

## 2. Build and test (15–30 minutes)

Follow [installation validation](../community/installation_validation.md), steps 0–3. On success you have `build/release/` with the library, 363 passing tests and eight examples.

## 3. Your first program (15 minutes)

[Your first program](first_program.md) walks through a thread pool and a parallel reduction. Then build `examples/consumer` against an installed Atlas (installation validation, step 4); that directory is the template for using Atlas from your own CMake project:

```cmake
find_package(Atlas 0.1 REQUIRED COMPONENTS runtime compute graph)
target_link_libraries(my_app PRIVATE Atlas::atlas)
```

## 4. Find your way around the source (10 minutes)

```text
include/atlas/<module>/   public headers (the API; documented inline)
src/<module>/             implementations
tests/                    unit, concurrency, numerical, integration, regression, fuzz, stress
examples/                 runnable examples (each is also a CTest test) and examples/consumer
benchmarks/               AtlasBench framework, workloads, configs, stored results, compare suite
research/                 experiments: questions, registered hypotheses, scripts, raw results, reports
docs/                     this documentation (MkDocs)
scripts/                  build, test, benchmark, documentation and release helpers
```

Architecture: `docs/architecture/overview.md`, then the page for the module you care about. Decisions and their reasons: `docs/architecture/decisions/`.

## 5. Making a change

1. Pick something small ([first contributions](../community/first_contributions.md)).
2. Debug build for development: `cmake --preset debug && cmake --build --preset debug && ctest --preset debug`.
3. Add or change a test first; for a bug, the test should fail before your fix.
4. Format: `python scripts/build/format.py` (clang-format 19).
5. Optional local checks if you have Clang: `cmake --preset asan` / `cmake --preset tsan`.
6. Open a pull request; CI runs Linux GCC/Clang, macOS, Windows MSVC, sanitizers, clang-tidy, format, docs, install, benchmark smoke and fuzzing.

Conventions: `docs/contributing/coding_standards.md` and `docs/contributing/api_conventions.md`.

## 6. Getting help

Open an issue (questions are welcome). Security problems: follow `SECURITY.md`, not the public tracker.
