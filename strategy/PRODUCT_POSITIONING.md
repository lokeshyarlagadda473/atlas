# Product positioning (post-v0.1.0)

*Written 2026-11-27 after an audit of the released repository. Planning document: nothing here is a commitment or a measured adoption result.*

## 1. Audit: what Atlas actually is today

### What exists (verified in the repository)

| Area | Evidence | Size |
|---|---|---|
| Runtime | `include/atlas/runtime/{thread_pool,task,task_group,parallel,task_graph}.hpp`: work-stealing and central-queue pools, task groups with cancellation, four loop schedules, deterministic `parallel_reduce`, DAG task graphs | |
| Memory | `include/atlas/memory/*`: aligned allocation, fixed-block pool, arena, buffer pool, tracking `memory_resource` | |
| Compute | `include/atlas/compute/*`: COO/CSR/CSC, SpMV, blocked GEMM, CG, GMRES(m), Jacobi, Matrix Market I/O | |
| Graph | `include/atlas/graph/*`: CSR graphs, BFS, connected components, PageRank, R-MAT, edge-list I/O | |
| Code base | 39 public headers (~2,850 lines), `src/` ~4,400 lines, tests ~4,400 lines, 363 tests | small and readable |
| Quality | 6 workflows (`.github/workflows/`): 4 platforms, ASan+UBSan, TSan, clang-tidy, format, fuzzing, docs, install-and-consume | strong for a 0.1 |
| Benchmarks | AtlasBench (22 verified workloads), `atlas-compare`, stored raw samples, registered experiment E2 | unusual rigour |
| Packaging | `cmake/AtlasConfig.cmake.in` exports `Atlas::atlas` and components; `examples/consumer` tested in CI | |

**Verified during this audit (not previously documented):** consuming Atlas with `FetchContent` works. A scratch project using `FetchContent_Declare(atlas SOURCE_DIR …)` with `FetchContent_MakeAvailable` configured, built only the library (31 compile steps, because tests, examples and benchmarks default to off when Atlas is not the top-level project), and ran `examples/consumer/main.cpp` correctly. The GIT_REPOSITORY form has not been tested.

### Public baseline on 2026-11-27, read from the GitHub API

0 stars, 0 forks, 0 issues. The release assets show 1 download each; that is not evidence of a user. Clones: 256 total from 3 unique sources, which is essentially all CI. The repository has no topics and no homepage set. **No external user exists yet.**

### Gaps and problems found

| # | Finding | Where | Effect on adoption |
|---|---|---|---|
| G1 | FetchContent works but is not documented anywhere | `docs/installation/index.md`, README | The most common way C++ users try a library is invisible |
| G2 | Not on any package manager | `docs/known_limitations.md` | Excludes vcpkg/Conan users entirely |
| G3 | Task-spawn and fork-join overhead is 2–6× worse than oneTBB **and grows with thread count**. Every task heap-allocates; queues are lock-based | `reports/PERFORMANCE_REPORT.md`, `known_limitations.md` | Disqualifies Atlas as a general task runtime until fixed |
| G4 | GEMM is 3–6× slower than BLAS | same | Fine if stated; fatal if Atlas is pitched as a dense linear-algebra library |
| G5 | Coverage has never been measured | `project/TASKS.md` | Trust gap for anyone evaluating Atlas as a dependency |
| G6 | `ROADMAP.md` v0.2.0 section is stale: CI, sanitizers and comparisons are listed as "next" but are already done | `ROADMAP.md` | Makes the project look less finished than it is (corrected alongside this document) |
| G7 | About 20 Markdown files at the repository root (audits, plans, reports) | root | A newcomer can't find the three that matter (README, CONTRIBUTING, LICENSE) |
| G8 | No API stability policy, no thread-safety or ownership guide, no support policy | `docs/` | Library adopters ask these questions first |
| G9 | The `evaluator-feedback` label referenced by the evaluator program does not exist; there are no repo topics and no homepage | GitHub settings | Feedback is harder to triage; the repo is invisible in topic search |
| G10 | `double` only, no NUMA, 32-bit vertex ids, CPU only | `known_limitations.md` | Acceptable for 0.x; matters for research users |
| G11 | All performance evidence comes from one laptop (i7-11800H, Windows), and day-to-day variation of 10–55% has been observed | `reports/PERFORMANCE_REPORT.md` | Claims can't be generalised; an independent rerun is needed |
| G12 | Single maintainer | `AUTHORS.md` | Bus factor 1; this is the main risk to any "regular contributors" goal |

### Claims that lack evidence

- "Composable" or "easy" programming model: no outside developer has used the API.
- Any statement about usefulness to researchers: no research group has tried Atlas.
- OpenMP comparisons are against MinGW libgomp only (already stated in the report; keep that caveat in all future material).

## 2. The three candidate positions

### A. Composable parallel task runtime

- **Likely users:** C++ application developers who need parallel loops, task graphs and cancellation without OpenMP pragmas.
- **Alternatives:** oneTBB (mature, fast, Apache-2.0), Taskflow (popular header-only task graphs), HPX, OpenMP, `std::execution` (C++26 senders/receivers), and a plain `std::jthread` pool.
- **Atlas's strengths:** one coherent API covering pool, loops, groups, cancellation, graphs and reductions; **bitwise-deterministic reductions** for any thread count (`include/atlas/runtime/parallel.hpp:295`, ADR 0003), which oneTBB offers only through a separate `parallel_deterministic_reduce` and OpenMP does not offer; and readable source code.
- **Weaknesses:** measured task overhead is the worst of the libraries compared (G3). Both Taskflow and oneTBB are better known.
- **Five workloads:** (1) image or tile processing pipeline; (2) build-system-like DAG with mixed task sizes; (3) Monte-Carlo simulation with reproducible sums; (4) parallel file and CSV ingestion; (5) game or simulation frame jobs with cancellation.
- **What would make it useful:** task spawn within about 1.5× of oneTBB, a documented determinism guarantee, and a cancellation story better than the alternatives.
- **How to validate demand:** ask evaluators to port one existing `std::thread` or OpenMP loop. Measure whether they would keep the port.

### B. Scientific computing infrastructure (sparse and iterative)

- **Likely users:** students and researchers writing their own solvers or PDE codes; people who find PETSc or Trilinos too heavy and Eigen's parallelism too limited.
- **Alternatives:** Eigen, PETSc, Trilinos, Ginkgo, AMGCL, SuiteSparse, Armadillo.
- **Atlas's strengths:** CG and GMRES give **bitwise-identical results for any pool size** (tested); sparse kernels are in the same range as Eigen (0.3–1.4×); strict Matrix Market I/O; integrated profiling and benchmarking.
- **Weaknesses:** `double` only; Jacobi is the only preconditioner; no ILU, AMG or BiCGStab; GEMM is not BLAS-class; no MPI.
- **Five workloads:** (1) 2-D/3-D Poisson with CG; (2) SuiteSparse-collection matrices solved and timed; (3) a teaching FEM assembly + solve; (4) graph Laplacian solves; (5) reproducible-solver regression tests in a research code.
- **What would make it useful:** ILU(0) or SSOR, BiCGStab, float support, and an optional BLAS backend for dense work. The selling point is "reproducible results on any core count", not speed.
- **How to validate demand:** recruit 3–5 students or research groups to solve a matrix they already care about and report whether determinism mattered.

### C. Parallel graph processing

- **Likely users:** graph-analytics students and researchers.
- **Alternatives:** GAP Benchmark Suite, Ligra, Galois, GraphBLAS (SuiteSparse:GraphBLAS), NetworKit, Boost.Graph.
- **Atlas's strengths:** a simple CSR API, parallel BFS (1.49 Gedge/s at 16 threads on R-MAT scale 18 on the test laptop), and an integrated benchmark harness.
- **Weaknesses:** no comparison against any external graph library; no direction-optimizing BFS, SSSP or triangle counting; 32-bit ids. The established alternatives are research-grade and fast.
- **Five workloads:** (1) BFS and connected components on SNAP datasets; (2) PageRank on a web graph; (3) social-network analytics; (4) road-network reachability; (5) dependency-graph analysis.
- **What would make it useful:** competitive BFS against GAP, plus SSSP and triangle counting. That is a substantial research engineering effort.
- **How to validate demand:** low priority until A or B shows pull.

## 3. Recommendation

**Primary: "the reproducible parallel-computing toolkit for C++20".** This is A narrowed to what is actually distinctive: a small, readable runtime whose parallel reductions and solvers give the same bits on any core count, shipped with a verified benchmarking methodology. It serves people who need trustworthy, reproducible parallel results (scientific code, simulations, testing, teaching) more than raw peak speed.

- Condition: G3 must be fixed or substantially reduced in v0.2.0. Determinism does not compensate for task overhead that grows with thread count.
- Do **not** claim Atlas is faster than oneTBB, Taskflow, Eigen or BLAS.

**Secondary: B, reproducible sparse iterative solvers built on that runtime.** CG and GMRES determinism already exists and is tested; this is where the primary differentiator has a concrete payoff.

**Graph processing (C):** keep it as a module and as teaching material, not as a positioning claim. Revisit only if evaluators pull it.

**Education** is a distribution channel, not a position: a 7,000-line, fully tested, benchmarked HPC code base is unusually teachable. See `EDUCATION_STRATEGY.md`.

### What would falsify this recommendation

- Evaluators never mention or use determinism. Re-run the positioning with their actual usage.
- Task overhead cannot be brought within about 2× of oneTBB without a redesign. Then lean harder on B, where per-task overhead matters less.
- Nobody in the first 30 evaluators builds a second program with Atlas. Then the problem is usefulness, not positioning.
