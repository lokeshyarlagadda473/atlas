# Atlas Roadmap

This roadmap separates what **exists** from what is **planned**. Planned items are intentions, not commitments, and carry no dates until someone is working on them.

## ✅ Completed (v0.1.0)

- CPU runtime: work-stealing and central-queue thread pools, futures, task groups, cancellation, four loop schedules, deterministic reductions, DAG task graphs, runtime statistics.
- Memory: aligned allocation, block pool, arena, buffer pool, allocation tracking.
- Compute: dense and sparse (COO/CSR/CSC) kernels, Matrix Market I/O, CG, GMRES(m), Jacobi preconditioning.
- Graph: CSR and adjacency-list graphs, BFS (sequential/parallel), connected components, PageRank, R-MAT generator.
- Profiling, CPU backend abstraction, AtlasBench with 22 verified workloads.
- Tests, examples, documentation site, website, research templates, CI workflows, CMake package.

## 🔧 Next: v0.2.0 (focus: hardening and external validation)

1. Run CI on all platforms (Linux GCC/Clang, macOS Clang, Windows MSVC) and fix what it finds. *v0.1.0 was built and tested locally only with GCC 14 on Windows.*
2. ThreadSanitizer and ASan/UBSan clean runs on Linux (configured, not yet executed).
3. External developer trials: at least three independent developers install Atlas and report friction.
4. Packaging: vcpkg and Conan recipes (not yet published anywhere).
5. Baseline comparisons against established libraries (OpenMP loops, oneTBB `parallel_for`, Eigen SpMV/CG) with published methodology.
6. 32-bit sparse index option for CSR (reduces SpMV memory traffic).

## 🔭 Planned (later 0.x)

**Runtime**: adaptive (auto-tuned) grain selection; lock-free Chase–Lev deques if measurements justify them; thread affinity/pinning; task priorities; asynchronous task-graph execution.

**Memory**: NUMA-aware allocation and first-touch placement; per-thread pool caches; locality instrumentation (hardware counters via `perf_event`/PAPI where available).

**Compute**: preconditioners (ILU(0), SSOR); BiCGStab; float and complex support; SIMD-tuned kernels; optional BLAS backend.

**Graph**: direction-optimizing BFS; SSSP (delta-stepping); triangle counting; graph partitioning utilities.

**Profiling**: hardware performance counters; per-task trace integration with the runtime.

## 🌐 Future research directions (not scheduled)

- **Heterogeneous computing**: CUDA and HIP backends behind the existing `Backend` interface (design notes: [docs/architecture/backend.md](docs/architecture/backend.md)).
- **Distributed computing**: multi-node task graphs and communication layer (MPI or similar).
- **Adaptive scheduling research**: see [research/](research/README.md) — the flagship study on scheduling and memory behaviour in irregular workloads.

## 🙋 Help wanted (good first contributions)

- Add a Matrix Market *array* (dense) format reader.
- Add `CscMatrix::transpose()` and a CSR→COO converter with tests.
- Add a `graph::degree_histogram()` utility with tests and an example.
- Port `scripts/benchmark/report.py` output to include an optional plot (matplotlib, optional dependency).
- Improve docs: more worked examples in the tutorials.

## Adoption goals (aspirational, not achieved)

These are targets to aim for after v0.1.0. None has been reached; they must not be presented as achievements.

| Metric | First milestone | Long-term goal |
|---|---|---|
| External contributors | 10 | 200 |
| Regular contributors | 5 | 75 |
| University research groups using Atlas | 2 | 30 |
| Independent integrations | 3 | 50 |
