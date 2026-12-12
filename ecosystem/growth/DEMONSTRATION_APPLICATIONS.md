# Demonstration applications

**Where they live:** `examples/apps/<name>/` in this repository. Each app is a **stand-alone CMake project** that consumes Atlas through FetchContent (or `find_package` in CI), so it doubles as an install test. A companion repository is justified only if an app needs large data or extra dependencies.

**Common acceptance criteria for every app:**
- Builds independently with documented commands.
- Has a CI job (Linux plus one other OS).
- Has a correctness test with a known answer.
- Has a README covering what it does, which Atlas APIs it uses, how to run it, sample output, and timings with their machine.
- Fails clearly on bad input.

Priority order: **1. Atlas Scientific, 2. Atlas DataFlow**, then GraphLab, BenchLab and TaskFlow Examples.

> Scientific goes first rather than DataFlow (the plan's original order) because every API it needs exists and is tested, and it gives research evaluators a real workload on day one. DataFlow follows within the same sprint.

---

## 1. Atlas Scientific — "solve a real sparse system from the SuiteSparse collection"

**Use case:** a researcher has a sparse SPD matrix in Matrix Market format and wants a parallel, reproducible CG solve with a residual history and timings.

**APIs:**
- `compute::read_matrix_market` → `CooMatrix` → CSR (`compute/sparse.hpp`).
- `compute::conjugate_gradient` (`compute/solvers.hpp`) with an `ExecutionPolicy` for thread count and grain.
- `compute::residual_norm`.
- `profiling::Profiler` for phase timings.
- `write_json` for a machine-readable report.

**Program:** `atlas-solve <matrix.mtx> [--threads N] [--tol 1e-8] [--max-iter K] [--json out.json]`
1. Load and validate the matrix (square, symmetric for CG; report clearly if not).
2. Build the right-hand side b = A·1 (so the exact solution is all ones and the error is known).
3. Solve, then print the iterations, final residual, ‖x − 1‖∞, and time per phase.
4. With `--json`, write a report including `build_info()` and `platform_info()`.
5. With `--check-determinism`, solve at 1 and N threads and assert bit-identical x.

**Data:**
- **CI:** a small bundled matrix (`tests/data/poisson1d_4.mtx`) plus the generated `poisson_2d(256,256)`.
- **README:** instructions to download a public SuiteSparse SPD matrix (e.g. a small structural-mechanics one), citing the collection's licence and terms.
- No large data is committed.

**Acceptance:**
- poisson_2d(256,256) converges with ‖x − 1‖∞ < 1e-6.
- The determinism check passes at 1 vs. 4 threads.
- A non-SPD input gives a clear error and a non-zero exit code.
- The JSON validates with the existing JSON validator test helper.

**Tests:** a ctest that runs the app on the bundled and generated matrices and compares against the known solution.

**Docs:** a README plus a tutorial page, "Solving a SuiteSparse matrix with Atlas", linked from the research package.

**Why it shows Atlas's value:** reproducible parallel CG, with a machine-readable provenance report, in one command. This is exactly what research evaluators need.

**Milestones:**
1. Load, solve and print (2–3 h).
2. JSON report and determinism flag (2 h).
3. Tests and CI (2 h).
4. README and tutorial (2 h).

---

## 2. Atlas DataFlow — "parallel log analytics with a task graph"

**Use case:** process a large CSV-like event log (synthetic, generated deterministically) through a pipeline:

> parse → filter → group-by key → per-key statistics (count, mean, p95) → top-K report

It shows how a task graph expresses a pipeline and how parallel loops and reductions fill each stage.

**APIs:**
- `runtime::TaskGraph` (`add_task`, `add_dependency`, `run` → `GraphRunReport` with the critical path).
- `parallel_for` for parsing chunks; `parallel_reduce` for global statistics (deterministic).
- `memory::Arena` for per-chunk scratch.
- `ThreadPool` stats.
- `CancellationSource` to stop early when an error threshold is exceeded.

**Program:** `atlas-dataflow --generate N --seed S --threads T [--stop-after-errors E]`
1. Generate N synthetic records into memory with a fixed seed.
2. Stages as task-graph nodes, chunked: parse and filter are parallel per chunk; group-by uses per-chunk local maps merged in a fixed order (deterministic); stats and top-K follow.
3. Print the stage timings and the critical path from `GraphRunReport`, plus the top-K table.
4. `--threads 1` and `--threads T` produce identical reports (the determinism test).

**Acceptance:**
- Output is identical across thread counts for the same seed.
- A known small seed matches a golden output file.
- Cancellation stops the run within one chunk and reports a partial result.
- Runtime stats are printed.

**Tests:** a golden-file ctest; a cancellation ctest; determinism at 1 vs. 4 threads.

**Why it shows Atlas's value:** a realistic, non-numeric workload. It shows task graphs, deterministic parallel aggregation, cancellation and introspection together, which many C++ developers recognize from their own jobs.

**Milestones:**
1. Generator and sequential pipeline with a golden output (3 h).
2. Task-graph parallel version (3 h).
3. Cancellation and stats (2 h).
4. Tests, CI and README (2 h).

---

## 3. Atlas GraphLab (after 1–2)

- **What:** BFS, connected components and PageRank on R-MAT and grid graphs, plus an edge-list file loader.
- **APIs:** `graph::make_rmat`, `make_grid_2d`, `read_edge_list`, `bfs`, `connected_components`, `pagerank`.
- **Acceptance:** results checked against sequential versions; PageRank sums to 1 within 1e-9; documented timings.

## 4. Atlas BenchLab (after 1–2)

- **What:** an educational wrapper around `atlas-compare` that runs a small, fixed suite. It records machine metadata, interleaves repetitions, and produces a Markdown report with medians, spread and a "how to read this" section.
- **Purpose:** volunteers can contribute cross-platform performance data (a v0.4 roadmap candidate).
- **Acceptance:** the report is reproducible from the raw CSV; the script refuses to run on battery when it can detect that.

## 5. Atlas TaskFlow Examples (after 1–2)

- **What:** three realistic programs: a build-system-like DAG with dependencies, a parallel image-tile pipeline (synthetic images) with cancellation, and a mixed CPU-bound plus wait workload.
- **APIs:** `TaskGraph`, `TaskGroup`, `CancellationToken`.
- **Acceptance:** each runs in under 10 s, has a test, and is explained in a README.
