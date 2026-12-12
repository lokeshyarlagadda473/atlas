# Technical content calendar (12 weeks)

**Publish** on the docs site under a new "Engineering notes" section, then cross-post where the community accepts it (see [DEVELOPER_COMMUNITIES.md](DEVELOPER_COMMUNITIES.md)).

**Every article has:** one technical question, real code or a reproducible experiment, measured results with their machine and limitations, links to source, and a short "try it" section at the end. **No invented data:** if the experiment hasn't been run, the article waits.

| Wk | Publish by | Title | Audience | Technical question | Evidence status |
|---|---|---|---|---|---|
| 1 | 2026-12-18 | Why we built Atlas: a C++20 parallel-computing toolkit with deterministic results | General C++ | What gap does a reproducible, CMake-first parallel toolkit fill? | Ready: existing docs and benchmarks |
| 2 | 2026-12-25 | Making task startup faster: three failed fixes and one that worked | r/cpp, isocpp | Why didn't inline task storage help, and what did the profiler actually show? | **Ready:** `reports/TASK_OVERHEAD_LINUX_PERF.md`, `reports/TASK_SBO_EXPERIMENT.md`, `reports/CHASE_LEV_DEQUES.md` |
| 3 | 2027-01-01 | Deterministic parallel reductions: what reproducibility actually means | RSEs, BSSw.io | Why is a parallel sum usually non-reproducible, and what exactly does Atlas guarantee? | Ready: ADR-0003, known_limitations reproducibility section. Needs a small demo comparing naive and Atlas results |
| 4 | 2027-01-08 | Work stealing vs. a central queue: our measurements | Parallel developers | When does the simple scheduler win? | **Needs an experiment:** `--schedulers ws,central` sweep on 2 machines |
| 5 | 2027-01-15 | Writing a Chase–Lev deque in C++20 without fooling yourself | Advanced C++ | Which memory orderings, and how do you test what TSan can't see? | Ready: ADR-0005, deque stress test. Stronger with a model-checker run |
| 6 | 2027-01-22 | Measuring parallel performance without fooling yourself | Everyone benchmarking | Medians, interleaving, power settings, verification: what changes the answer? | Ready: atlas-compare methodology; laptop vs. CI noise examples |
| 7 | 2027-01-29 | Memory arenas for parallel workloads | Systems | When does an arena beat malloc, and what goes wrong with threads? | **Needs an experiment:** arena vs. malloc micro-benchmark |
| 8 | 2027-02-05 | Sparse matrices and iterative solvers in Atlas | Scientific computing | CSR SpMV and CG: where is the time spent? | Partly ready: spmv/cg benchmarks. Needs a profile |
| 9 | 2027-02-12 | Using a C++20 library with FetchContent and vcpkg, from zero | Beginners | What's the minimal correct CMake? | Ready: quickstart, CI consumers |
| 10 | 2027-02-19 | Testing concurrent C++ with sanitizers and stress tests | Advanced C++ | What does each tool catch, and what slips through? | Ready: CI config, stress suite, the CI clang-format and `-Wshadow` stories |
| 11 | 2027-02-26 | Designing reproducible HPC experiments: preregistration for benchmarks | RSEs, academics | How do you register an experiment before running it? | Ready: E1/E2 registrations |
| 12 | 2027-03-05 | What our first independent evaluators taught us | Everyone | What broke for strangers? | **Depends on real evaluator reports, with permission.** If fewer than 5 exist, postpone |

## Per-article brief (the first three)

### 1. Why we built Atlas
- **Outline:**
  1. The problem: parallel results that change with the thread count.
  2. What Atlas is: runtime, compute, graph and memory components.
  3. A 20-line example.
  4. What it is *not*: no GPU or MPI, young, one maintainer.
  5. Measured state: link the reports.
  6. How to try it.
- **Sources:** `README.md`, `docs/project_overview.md`, `docs/known_limitations.md`.
- **Channels:** docs site, r/Cplusplus after v0.2.0.

### 2. Making task startup faster
- **Outline:**
  1. Symptom: fork-join 2–6× slower than oneTBB.
  2. Hypothesis 1: allocation. Inline tasks gave −25% on task_overhead but made fork-join worse.
  3. A Linux perf profile: mutexes ~25%, sleep/wake ~16%, allocation under 4%.
  4. Chase–Lev deques.
  5. Results on two machines, with caveats.
  6. Lessons: profile first; single-machine results.
- **Diagram:** worker deques and inbox; owner and thief ends.
- **Sources:** `src/runtime/thread_pool.cpp`, the three reports.
- **Channels:** r/cpp, isocpp.org suggestion.

### 3. Deterministic parallel reductions
- **Outline:**
  1. Floating-point addition isn't associative (a 3-line demo).
  2. Why thread-count-dependent partitioning changes results.
  3. Atlas partitions by *n*, not by thread count (ADR-0003).
  4. The cost of doing so (measure it).
  5. The guarantee's exact scope: same input, version, compiler, flags, CPU and FP environment.
  6. When you don't need it.
- **Needed experiment:** the cost of determinism, comparing `parallel_reduce` with a thread-count-partitioned reduction at 1–16 threads.
- **Channels:** BSSw.io blog PR, US-RSE Slack.
