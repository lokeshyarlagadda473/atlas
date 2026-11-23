# Changelog

All notable changes to Atlas are documented here. The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and Atlas uses [Semantic Versioning](https://semver.org/). Before 1.0.0, minor versions may contain breaking API changes; these are always listed under **Changed**.

## [Unreleased]

## [0.1.0] — release candidate (not yet published)

First release.

### Added

- **Core**: `Error`, `AtlasError`, `Result<T>`, `Status`; INI-style `Config` with typed accessors and environment import; thread-safe `Logger`; `platform_info()` with CPU model, features (via CPUID on x86-64), memory and cache-line size; portable xoshiro256** `Rng`; streaming `JsonWriter`; `Stopwatch`; version and build information.
- **Runtime**: `ThreadPool` with work-stealing and central-queue schedulers, `submit()` futures, `post()`, `try_run_one()` helping, draining `shutdown()`, per-worker statistics and optional busy-time measurement; `TaskGroup` with exception propagation and cancellation; `CancellationSource`/`CancellationToken`; `parallel_for`, `parallel_for_range`, `parallel_reduce` (bitwise deterministic across thread counts), `parallel_transform`; static, dynamic, guided and recursive loop schedules with configurable grain; `TaskGraph` with cycle detection, dependency-driven execution, per-node timing and critical-path computation.
- **Memory**: `aligned_allocate`, `AlignedAllocator`, `aligned_vector`, `CachePadded`; `FixedBlockPool`; `Arena`; `BufferPool`; `TrackingResource` (`std::pmr`); `AllocationCounter`.
- **Compute**: vector operations; row-major `Matrix`, `gemv`, cache-blocked parallel `gemm`, reference GEMM, LU `solve_dense`; `CooMatrix`, `CsrMatrix`, `CscMatrix`, `spmv`; Matrix Market reader/writer; Conjugate Gradient, restarted GMRES(m), Jacobi preconditioner; matrix generators.
- **Graph**: `EdgeList`, `AdjacencyListGraph`, `CsrGraph`; sequential and parallel BFS; union-find and label-propagation connected components; PageRank; path/cycle/star/grid/Erdős–Rényi/R-MAT generators; edge-list I/O.
- **Profiling**: `Profiler` with `ScopedRegion`, JSON and Chrome trace export; `process_memory_usage()`; JSON reports for runtime and allocation statistics.
- **Backend**: `Backend` interface, `CpuBackend`, `create_backend()` (non-CPU kinds return `unsupported`).
- **AtlasBench**: benchmark registry, runner, statistics (median, percentiles, mean, stddev, CV), hardware/compiler metadata, CSV/JSON export, 22 workloads with per-case verification; `run_benchmarks.py`, `report.py`, `compare.py` (regression detection).
- Test suite (GoogleTest), examples executed by CTest, MkDocs documentation, static website, research infrastructure, GitHub Actions workflows, CMake package export.

### Fixed during development (guarded by tests)

- Steal counters were incremented after task execution, so statistics read right after a dependent task completed could miss them (now counted at acquisition).
- Matrix Market reader reserved memory based on the untrusted header (could throw `std::length_error` on crafted input).
- `TaskGroup::wait()` could sleep while stealable subtasks existed, serializing recursive work (regression test R-009).
- Stack-use-after-scope in `parallel_for` with dynamic/guided schedules (found by ASan in CI).
- The installed CMake package failed `find_package(Atlas COMPONENTS ...)` (component `_FOUND` variables were not set).
- Benchmark harness: measured work now runs inside a pool worker, so a thread count of p means exactly p executing threads.

### Performance

- Bounded spin-before-sleep for idle workers, round-robin injection of external submissions, and minimum chunk sizes for level-1/SpMV kernels; measured effect documented in `PERFORMANCE_AUDIT.md`.
