# Atlas Learning Track (education strategy)

> **Superseded in structure by [`ecosystem/ATLAS_ACADEMY.md`](../ecosystem/ATLAS_ACADEMY.md)** (eight modules, from 2026-12-08). The principles below (self-paced, autograded, instructor-independent, aggregate-only counting) still apply.

**Why education:** Atlas is small (~7,000 lines of library code), fully tested, documented with architecture decision records, and comes with a verified benchmarking methodology. Very few HPC code bases are this readable. The Learning Track teaches parallel programming *with* and *by reading* Atlas, and must work without the owner running cohorts.

## Structure: 7 self-paced modules, each about 4–6 hours

| # | Module | Concepts | Project (auto-graded) |
|---|---|---|---|
| 1 | C++ parallel fundamentals | threads, data races, atomics, false sharing, TSan | Fix three planted data races in a starter program; TSan must be clean |
| 2 | Thread pools and scheduling | work stealing vs central queue, grain size, the four loop schedules | Implement a mini thread pool; compare it with `atlas::runtime::ThreadPool` on the irregular-loop benchmark |
| 3 | Tasks, graphs and cancellation | task groups, DAGs, exceptions, cancellation | Build a task-graph pipeline with cancellation; tests check ordering and cancellation |
| 4 | Memory and performance | allocation cost, arenas, pools, tracking resources | Replace `new` in a hot loop with an arena; measure with `AllocationStats` |
| 5 | Sparse numerical computing | CSR, SpMV, CG, deterministic reductions, floating-point reproducibility | Implement Jacobi-preconditioned CG on a Poisson problem; must match Atlas bitwise at any thread count |
| 6 | Graph algorithms | CSR graphs, BFS, connected components, PageRank | Parallel BFS on an R-MAT graph; verified against the sequential version |
| 7 | Benchmarking and experimental design | warm-up, repetitions, CV, bootstrap CIs, pre-registration, threats to validity | Pre-register and run a small experiment with AtlasBench; submit raw data and analysis |

**Capstone (optional):** a substantial program using ≥ 3 modules, or a merged contribution to Atlas.

## Materials per module

- `learn/NN-name/README.md`: concepts, reading list (including Atlas source files and ADRs), and the exercise.
- `starter/` (builds with FetchContent), `tests/` (the auto-grader), `solution/` kept in a separate private branch or repository so learners can't copy it, `instructor_notes.md` (common mistakes, timing, discussion questions) and `assessment.md` (rubric).

## Assessment

- **Pass:** the auto-grader tests pass (correctness), TSan is clean, and a short written reflection is submitted.
- **Completion** (for metrics): a module-7 or capstone submission passing tests, or an instructor-reported aggregate count. See `METRICS_DEFINITIONS.md`.

## Adoption by instructors without the owner

- Apache-2.0 content; slides and labs reusable with attribution.
- An **educator kit**: suggested 4-week and 8-week schedules, a grading guide, and a CI template that grades student forks automatically on GitHub Actions.
- Instructors report aggregate completion counts voluntarily (no student data is collected).
- An "Adopted by" list, only with the instructor's explicit permission.

## Rollout

| When | Deliverable |
|---|---|
| Mar 2027 | Modules 1–2 + auto-grader template; piloted by 2–3 evaluators or classmates |
| Jun 2027 | Modules 3–5; educator kit v1 |
| Sep 2027 | Modules 6–7; first instructor adoption sought (start of the academic term) |
| 2028 | Revisions from instructor feedback; translations if volunteers offer |

**Honest constraint:** 5,000 completed learners by March 2028 requires adoption in several large courses or a MOOC-style platform. Neither is in sight today. Treat 50 completions by Dec 2027 as the realistic first milestone.
