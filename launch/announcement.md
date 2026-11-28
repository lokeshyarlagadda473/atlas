# DRAFT — Announcing Atlas v0.1.0

*Draft for owner review. Not posted. Replace `<…>` placeholders.*

---

**Atlas v0.1.0: a small, tested C++20 toolkit for parallel computing on multicore CPUs, with every number measured**

Today we are releasing the first version of Atlas, an open-source (`<license>`) C++20 library for parallel computing on multicore CPUs: https://github.com/lokeshyarlagadda473/atlas

**What it contains**

- A task runtime: work-stealing thread pool, task groups with cancellation, `parallel_for` / `parallel_reduce` with static, dynamic, guided and recursive schedules, and DAG task graphs. Reductions are bitwise deterministic for any thread count.
- Sparse and dense linear algebra (CSR/CSC/COO, SpMV, blocked GEMM, CG and GMRES), graph algorithms (BFS, connected components, PageRank), memory pools and arenas, and a region profiler with Chrome-trace export.
- AtlasBench, a benchmarking framework that verifies every result and stores the raw samples with hardware and compiler metadata.

**How it was tested**

363 tests run in CI on Linux (GCC 13, Clang 18), macOS and Windows (MSVC), with AddressSanitizer, UndefinedBehaviorSanitizer, ThreadSanitizer and clang-tidy. The file parsers have libFuzzer targets.

**How fast is it? Honestly:**

We compared Atlas with OpenMP, oneTBB, Eigen and OpenBLAS on one laptop and published the raw data (<link to reports/PERFORMANCE_REPORT.md>). Atlas is competitive with hand-written OpenMP loops on loop-shaped workloads. It is **slower** than OpenBLAS and Eigen for dense matrix multiplication (3–6×), and slower than oneTBB for very fine-grained tasks (2–6×). If raw speed is your only criterion, use those libraries today. Atlas aims for a coherent, readable, deterministic toolkit, and we are working on the overheads.

**What we are asking for**

Atlas has not been used outside its founding team yet. We are looking for **ten developers** to install it on their own machine, try one module, and tell us what broke or confused them: <link to docs/community/early_evaluators.md>. It takes 2–4 hours, and negative reports are as welcome as positive ones.

Limitations: CPU only, `double` only, no NUMA, source-only distribution, APIs may change before 1.0 (<link to known_limitations.md>).

— <name(s) of maintainer(s)>
