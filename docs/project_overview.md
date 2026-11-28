# Project overview

## What Atlas is

Atlas (Open High-Performance Computing Infrastructure) is an open-source C++20 library of building blocks for parallel computing on multicore CPUs: a task runtime with deterministic parallel algorithms, memory utilities, sparse and dense linear algebra with iterative solvers, graph algorithms, profiling, and a benchmarking framework (AtlasBench) that stores raw measurements and verifies every result.

## Who it is for (today)

- C++ developers who want one coherent, documented set of parallel building blocks with **reproducible results** (bitwise-deterministic reductions and solvers).
- Students and researchers studying scheduling, irregular workloads and benchmarking methodology, who need a small, readable runtime they can modify and measure.

It is **not** yet a drop-in replacement for oneTBB, OpenMP, Eigen or a BLAS where raw performance is the main requirement; our own measurements show where it is behind (see `reports/PERFORMANCE_REPORT.md`).

## Status (v0.1.0, first release)

| Area | State |
|---|---|
| Functionality | runtime, memory, compute, graph, profiling, CPU backend, AtlasBench, comparison suite |
| Testing | 363 tests; CI on Linux (GCC, Clang), macOS, Windows (MSVC); ASan, UBSan, TSan, clang-tidy; corpus-replayed and libFuzzer fuzz targets for the parsers |
| Performance evidence | Atlas-only suite and a comparison with OpenMP, oneTBB, Eigen and OpenBLAS, measured on one laptop with raw samples stored |
| Research | E1 exploratory pilot; E2 prospective experiment with hypotheses registered before data collection |
| Users | none outside the founding team yet; an early evaluator program is prepared |
| Distribution | source only; no package-manager recipes |

## Principles

1. **Measured, not claimed.** Numbers in documentation come from stored result files; missing comparisons are stated as missing.
2. **Deterministic by default** where the algorithm allows it.
3. **Small and readable** over feature breadth.
4. **Honest limitations** (see [known limitations](known_limitations.md)).

## Where to go next

- Try it: [first-time developer guide](getting_started/first_time_developer.md)
- Evaluate it: [early evaluator program](community/early_evaluators.md)
- Contribute: [first contributions](community/first_contributions.md)
- Plans: `ROADMAP.md`
