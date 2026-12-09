# Atlas Academy: learn parallel computing with C++20

*Curriculum plan. **No module is built yet, and there are no learners or educator partners.** This supersedes the seven-module "Learning Track" in `strategy/EDUCATION_STRATEGY.md`. That document's rollout, assessment and instructor-adoption principles still apply; its modules map onto modules 1–7 here.*

**Design goals:** self-paced; usable by an educator **without** the maintainer; every module builds on Windows, Linux and macOS with FetchContent; correctness checked by automated tests; content under Apache-2.0.

**Audience:** students who know basic C++ (classes, templates, `std::vector`) and want to learn parallel computing. Module 1 brings learners up to the level the rest assumes.

## Standard module package

```
academy/NN-name/
  README.md            lesson: concepts, readings (incl. Atlas source files and ADRs), exercise briefs
  starter/             CMakeLists.txt (FetchContent of a pinned Atlas tag) + skeleton code with TODOs
  tests/               the autograder (GoogleTest, fetched with FetchContent); also run in CI on student forks
  assessment.md        pass criteria + rubric for the written part
  instructor_notes.md  timing, common mistakes, discussion questions, how to adapt
  (solution kept in a separate private location so it can't be copied)
```

**Completion criterion (all modules):** the autograder passes, ThreadSanitizer is clean where the module involves threads (Linux and macOS; Windows learners use the CI run on their fork), and a reflection of 150–300 words is submitted. Completion is counted only as defined in `METRIC_COLLECTION.md`.

---

## Module 1: Modern C++ foundations for parallel work (≈ 5 h)

**Objectives:** use CMake targets and FetchContent; explain the C++ memory model at the level of "data race = undefined behaviour"; use `std::thread`, `std::jthread`, `std::mutex` and `std::atomic`; run a sanitizer.

**Lesson outline:**
1. Project structure: targets, `target_link_libraries`, FetchContent, Release vs Debug builds.
2. Threads and lifetime: `std::jthread`, joining, passing data safely.
3. Data races: what they are, why they are UB; atomics vs mutexes.
4. False sharing and cache lines (`alignas(64)`, Atlas's `CachePadded`).
5. Tooling: ThreadSanitizer and AddressSanitizer, and reading their reports.

**Exercises:** (1) build the starter with FetchContent on your OS; (2) fix three planted data races so TSan is clean; (3) measure a false-sharing counter before and after padding.

**Starter project:** `counter_lab`: a multi-threaded word counter with planted bugs.

**Assessment:** tests check correct counts across 1–8 threads; TSan clean; the reflection explains one race and its fix.

**Instructor notes:** Windows learners without TSan use the provided GitHub Actions workflow on their fork. Expect most time to go on build setup the first time; allocate a full session.

## Module 2: Parallel programming with loops and reductions (≈ 5 h)

**Objectives:** choose between static, dynamic and guided schedules and the grain size; write `parallel_for`, `parallel_for_range` and `parallel_reduce`; explain why floating-point sums depend on order, and what Atlas's fixed-partition reduction guarantees (same build, any thread count) and does **not** guarantee (across compilers or CPUs).

**Lesson outline:**
1. `ThreadPool` and `ExecutionPolicy`; sequential vs parallel policy.
2. Loop schedules and grain; load imbalance.
3. Reductions; associativity; floating-point non-associativity.
4. Atlas's deterministic reduction (ADR 0003) vs thread-local accumulation.
5. Speed-up, efficiency, and Amdahl's law with measured numbers.

**Exercises:** (1) parallelise an image-brightness loop; (2) compare the 4 schedules on an irregular loop; (3) sum 10⁷ doubles with a thread-local reduction and with `parallel_reduce`, then compare bits across 1/2/4/8 threads.

**Starter project:** `loops_lab`: a sequential image filter and a statistics kernel.

**Assessment:** results match the sequential reference (within a tolerance for the thread-local version; bit-exact for `parallel_reduce`); speed-up table submitted.

**Instructor notes:** the pilot module, and the best single-session workshop. Laptops vary wildly, so grade the explanation of the speed-up, not its size.

## Module 3: Task scheduling (≈ 5 h)

**Objectives:** use `TaskGroup`, `TaskGraph` (`add_task`, `add_dependency`) and cancellation (`CancellationSource`/`CancellationToken`); explain work stealing vs a central queue; reason about task overhead and granularity.

**Lesson outline:**
1. Tasks vs threads; fork-join with `TaskGroup`.
2. DAGs: dependencies, critical path, `TaskGraph`.
3. Exceptions and cancellation semantics.
4. Schedulers: work stealing vs central queue (Atlas supports both); the measured costs, using `reports/TASK_OVERHEAD_PROFILE.md` as a real case study of an optimisation that did **not** work.
5. Granularity: when a task is too small to be worth it.

**Exercises:** (1) recursive parallel quicksort with `TaskGroup`; (2) a build-system-like DAG with a failure that cancels downstream work; (3) find the grain size at which tasks stop paying off on your machine.

**Starter project:** `pipeline_lab`: a mini build system.

**Assessment:** tests check ordering, cancellation and exception propagation; a granularity plot with an explanation.

**Instructor notes:** the overhead case study is a good discussion of evidence-based engineering.

## Module 4: Memory systems (≈ 4 h)

**Objectives:** explain allocation cost; use `Arena`, `FixedBlockPool`, `BufferPool`, aligned allocation and `TrackingResource` (`std::pmr`); measure with `AllocationStats`.

**Lesson outline:** the allocator cost model; alignment and SIMD; arenas (lifetime-bound allocation); fixed-block pools; buffer reuse; `std::pmr` and tracking resources; measuring before optimising.

**Exercises:** (1) replace `new` in a hot loop with an arena and measure; (2) a particle simulation with a pool; (3) find an allocation hotspot with `TrackingResource`.

**Starter project:** `alloc_lab`.

**Assessment:** the allocation count drops to the target; results unchanged; a before/after measurement with repetitions.

**Instructor notes:** connects well to operating systems or architecture courses.

## Module 5: Numerical computing (≈ 6 h)

**Objectives:** use COO/CSR/CSC matrices, `spmv`, `dot`, `norm2`, `axpy`, `poisson_2d`, conjugate gradient and GMRES; read Matrix Market files; explain convergence, conditioning and reproducibility, including the expert view that bit-identical results are often unnecessary.

**Lesson outline:** sparse formats; SpMV and memory bandwidth; Krylov methods (CG for SPD, GMRES otherwise); Jacobi preconditioning; stopping criteria; error bounds vs bit-reproducibility; when determinism matters (testing, debugging) and when speed matters more.

**Exercises:** (1) implement Jacobi-preconditioned CG using Atlas kernels and match `atlas::compute` CG; (2) solve a SuiteSparse-collection matrix and report iterations and residual; (3) a determinism experiment: thread counts, and two compilers if available.

**Starter project:** `solver_lab`.

**Assessment:** residual below tolerance; iterations within the expected range; a written discussion of the reproducibility experiment, including its limits.

**Instructor notes:** pairs with numerical-methods courses; the reproducibility discussion is deliberately two-sided.

## Module 6: Graph processing (≈ 4 h)

**Objectives:** build `CsrGraph` from an `EdgeList` (`from_edge_list`, symmetrize); run `bfs`, `connected_components` and `pagerank`; generate graphs with `make_rmat` and `make_grid_2d`; verify parallel results against sequential ones.

**Lesson outline:** representations (adjacency list vs CSR); BFS frontier expansion; components; PageRank convergence; skewed degree distributions (R-MAT) and load balance.

**Exercises:** (1) degrees-of-separation on a social-network-like R-MAT; (2) count components of a road-like grid with random deletions; (3) PageRank top-10 and its sensitivity to damping.

**Starter project:** `graph_lab`.

**Assessment:** outputs match reference solutions; an edges-per-second table with method notes.

**Instructor notes:** a good second workshop; it needs no numerical background.

## Module 7: Performance engineering (≈ 6 h)

**Objectives:** design a benchmark (warm-up, repetitions, CV, confidence intervals); use AtlasBench and the `Profiler` (`ScopedRegion`); recognise noise (power state, background load) and threats to validity; pre-register an experiment.

**Lesson outline:** measurement error; statistics for benchmarks; profilers vs timers; the roofline intuition; a case study of laptop noise (3–10× variation on battery, from the Atlas profiling report); writing an honest performance claim.

**Exercises:** (1) benchmark one Atlas kernel and one of your own, with CIs; (2) profile a pipeline with `ScopedRegion`; (3) pre-register, run and report a small experiment, including a null result if that's what you get.

**Starter project:** `perf_lab`.

**Assessment:** raw data submitted; analysis reproducible from the data; claims supported by the data (rubric).

**Instructor notes:** the most transferable module; usable on its own in any systems course.

## Module 8: Capstone (≈ 10–20 h)

**Objective:** build a complete application with at least three Atlas modules, and document its correctness and performance.

**Capstone options:**
1. Reproducible Monte-Carlo estimator (runtime + reductions + performance engineering).
2. Heat-equation or Poisson solver app with a convergence and scaling study (compute + runtime + memory).
3. Image-processing pipeline as a task graph with cancellation (runtime + memory + profiling).
4. Social-network analytics on an R-MAT or SNAP dataset (graph + runtime + benchmarking).
5. A merged contribution to Atlas: a test, a doc fix or a small feature (counts as a capstone with maintainer review).

**Deliverables:** a repository that builds with FetchContent; tests; a README with method, results and limitations; raw benchmark data.

**Assessment rubric:** correctness (40%) · engineering quality (20%) · performance analysis (25%) · honesty of claims and limitations (15%).

---

## Build order and pilots

| Order | Module | Why first | Pilot with |
|---|---|---|---|
| 1 | 2 Loops and reductions | the most self-contained; shows Atlas's distinctive feature | the owner's school club, 2–3 evaluators |
| 2 | 1 Foundations | removes setup friction for everyone else | the same group |
| 3 | 6 Graphs | a workshop-friendly second topic | a university club |
| 4 | 3, 4, 5, 7 | — | instructors (from Sep 2027) |
| 5 | 8 Capstone | needs earlier modules | — |

The autograder CI template (GitHub Actions on student forks) is built alongside module 2.

## Path to the 5,000-learner moonshot (planning assumptions, not secured)

| Channel | Assumption | Learners |
|---|---|---|
| University classes or clubs | 20 × 50 | 1,000 |
| Independent educators | 40 × 50 | 2,000 |
| Workshops and events | 20 × 50 | 1,000 |
| Self-paced | — | 1,000 |
| **Total** | | **5,000** |

**Realistic operating milestone: 50 completed learners by December 2027.** Reaching 5,000 needs several large courses or a MOOC-style platform. Neither exists or is in sight; this is stated plainly in every progress report.
