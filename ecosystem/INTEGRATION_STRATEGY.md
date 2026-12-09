# Integration strategy

*No independent project uses Atlas as of 2026-12-08. This document names integration **categories** and a method for finding real candidates. It does not name external projects as candidates, because that would imply an interest nobody has expressed. Specific candidates are recorded privately with [`templates/integration_candidate.md`](templates/integration_candidate.md), after research, and nobody's code is changed without their maintainers' approval.*

## 1. Principles

1. **Small and bounded.** Never propose replacing a project's runtime (OpenMP, TBB, its own threads). Offer one function, one loop or one solver where Atlas helps.
2. **Real benefit, measured.** An integration is proposed only after a local prototype shows a benefit (simpler code, fewer dependencies, reproducibility, or measured speed) on that project's own workload.
3. **Maintainers decide.** Open an issue or discussion asking whether they want it **before** writing a PR. No drive-by PRs.
4. **No fake integrations.** Repositories created by Atlas maintainers to wrap Atlas are *examples*, not integrations, and never count.
5. **Honest limits.** State Atlas's limits up front: task overhead 3–7× behind oneTBB on tiny tasks; `double`-only solvers; 32-bit vertex IDs; CPU only.

## 2. Integration categories, ranked by fit

| # | Category | Problem Atlas could solve | Atlas API | Minimal integration | Risks and compatibility | How to validate usefulness |
|---|---|---|---|---|---|---|
| 1 | **Student and research simulation codes** (Monte-Carlo, particle, heat or Poisson solvers written by one person or a small lab) | serial loops to be parallelised; results that should not change with core count when debugging | `ThreadPool`, `parallel_for`, `parallel_reduce`, `conjugate_gradient` | replace one hot loop or one hand-written solver; keep the serial path behind a flag | C++20 required; Windows MSVC users need VS 2022 | same results; wall time vs the serial version; the maintainer keeps it after 30 days |
| 2 | **C++ teaching frameworks and course repositories** | instructors want a small, readable runtime to show scheduling and reductions | whole runtime + `AtlasBench` | a lab that uses Atlas as the library under study | course stability: pin a tag | used in a term; students complete it (`EDUCATOR_OUTREACH.md`) |
| 3 | **Graph-analysis tools for moderate graphs** (< 2³¹ vertices) | parallel BFS, components or PageRank without a heavyweight framework | `CsrGraph::from_edge_list`, `bfs`, `connected_components`, `pagerank` | an optional backend for one algorithm | 32-bit IDs; no direction-optimising BFS; not compared with GAP or GBBS | timing on their dataset vs their current code; output equality |
| 4 | **Data-processing and ETL utilities** (CSV, log or image batch processing) | embarrassingly parallel batches with cancellation | `parallel_for`, `TaskGraph`, `CancellationToken` | parallelise the per-file stage | task overhead matters only for tiny items; batch work is fine | throughput on their data; simpler code than `std::thread` management |
| 5 | **Benchmarking and performance tools** | a reproducible benchmark harness with stored raw samples | AtlasBench framework | use the harness for one benchmark suite | the harness API is not yet declared stable | their maintainers find the statistics useful |
| 6 | **Numerical prototypes needing a light sparse solver** | CG or GMRES without PETSc or Trilinos | `CsrMatrix`, `CsrOperator`, `conjugate_gradient`, `gmres`, `read_matrix_market` | one solve call | Jacobi-only preconditioning; `double` only; no MPI | iterations and time vs their current solver on their matrices |

Not targeted (would be dishonest or unrealistic today): large established HPC frameworks, game engines, anything needing GPUs or MPI, and projects that already use oneTBB or Taskflow successfully.

## 3. Finding real candidates (method)

1. **GitHub code search** (manual, by the owner), for example:
   - `language:C++ "#pragma omp parallel for reduction" stars:5..200` (small projects that have hand-parallelised reductions)
   - `language:C++ "std::thread" "join()" path:src monte carlo` (hand-rolled thread management)
   - `language:C++ "conjugate gradient" stars:5..300` (small solver codes)
   - `language:C++ "breadth first" "CSR" stars:5..300`
2. **Evaluator projects:** ask each evaluator, "Is there a project of yours where this could replace something?" These are the most likely first real integrations.
3. **Academy capstones** that become maintained repositories.
4. **Qualify** each candidate (all four required): active in the last 6 months; C++17+ and CMake (C++20 possible for them); a clearly bounded spot where Atlas helps; maintainers who accept outside issues.

## 4. Process per candidate

| Step | Action | Gate |
|---|---|---|
| 1 | Record the candidate privately (template) with the source of every fact | facts verified |
| 2 | Build their project locally; prototype the Atlas change on a **local** branch | builds; tests pass |
| 3 | Measure the benefit on their workload | real benefit exists; otherwise stop |
| 4 | Open an issue or discussion: the problem, the measured result, an offer to send a PR. Owner sends it after adult review | maintainers say yes |
| 5 | PR following their contribution guide | merged by them |
| 6 | Count as an integration only once merged into their default branch and depending on Atlas in their build | metric rule |
| 7 | Support: answer their issues quickly; add their use case to Atlas's regression tests | ongoing |

## 5. Atlas-side work that makes integration easier (v0.2–v0.4)

- vcpkg port (v0.2), Conan only on demand (v0.4).
- A stable, documented subset of the API (`docs/policies/api_stability.md`): the integration candidates' needs decide what is declared stable first.
- Interop adapters only when requested: `std::span` everywhere (mostly done); Eigen and raw CSR array views.
- An "Integrations" page listing each one with its maintainers' consent; never inflated.

## 6. Realistic milestones

| By | Operating milestone | Moonshot |
|---|---|---|
| Jun 2027 | 1–2 independent integrations (likely from evaluators) | — |
| Dec 2027 | 5 | — |
| Mar 2028 | 5–10 | 50 |
