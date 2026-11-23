# Quality and Reliability Audit — Atlas v0.1.0

*Reviewer stance: Atlas's independent QA and reliability team. Every result below was obtained on the development machine (Windows 11, GCC 14.2.0 MSYS2 UCRT64, Release build, i7-11800H 8C/16T) unless stated otherwise. Nothing listed as "not run" was run.*

## 1. Test inventory

| Layer | Files | GoogleTest cases (CTest entries) |
|---|---|---|
| Unit (core, memory, graph, profiling, backend) | 4 | 43 |
| Concurrency (pool, parallel algorithms, task graphs) | 3 | 189 (parameterized over schedulers, schedules, grains, thread counts) |
| Numerical (dense, sparse, solvers) | 3 | 30 |
| Integration | 1 | 4 |
| Regression | 1 | 9 (R-001 … R-009) |
| Examples run as tests | 8 programs | 8 |
| Benchmark smoke + list | — | 2 |
| **Total CTest entries** | | **285** |

## 2. Results

| Run | Result |
|---|---|
| Full suite (`ctest -j 8`) | **285 / 285 passed** |
| Concurrency + integration + regression, repeated 50× (`--repeat until-fail:50`), after the final runtime change | **10,050 / 10,050 passed** (201 tests × 50) |
| Benchmark smoke (every one of 22 workloads at small size, verified) | passed |
| Full benchmark suite (210 instances) and E1 (240 instances) | all instances passed `verify()` |
| Compiler warnings (`-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wold-style-cast -Wdouble-promotion …`) | **0 warnings** in library, test, example and benchmark code |

## 3. Defects found and fixed during this audit

| ID | Defect | How found | Fix | Guard |
|---|---|---|---|---|
| Q-1 | Steal counters incremented after task execution, so they were not visible to threads synchronizing on task completion | `IdleWorkersSteal` failed 1 in about 30 stress repetitions | count at acquisition | R-007 + 50× stress |
| Q-2 | Test `IdleWorkersSteal` asserted a scheduling outcome the runtime does not guarantee (that a steal happens when the owner could do all the work itself) | second intermittent failure after Q-1 | rewrote the test so the owner cannot help: steals are then guaranteed; bounds `children ≤ steals ≤ children + 1` (the root itself may be stolen) | the test itself |
| Q-3 | `TryRunOneHelpsFromOutside` could deadlock if the test thread picked up the blocking task itself | code review of the test | wait until the worker owns the blocker | — |
| Q-4 | Matrix Market reader reserved memory from the untrusted header, so a crafted file threw `std::length_error` from a `Result` API | security review (SECURITY.md scope) | capped reservation | R-006 |
| Q-5 | **`TaskGroup::wait()` waiter could sleep while stealable work existed**, serializing recursive splits (bimodal timings) | E1 research data: anomalous speedup at p = 2 | waiters block on the pool's wake-up channel (work queued OR group done) | R-009 (confirmed to **fail** with the defect reintroduced and pass with the fix) + 50× stress |
| Q-6 | Benchmark harness let the waiting external thread execute work (p+1 threads for some schedules) | E1 single-thread control | `run_inside_pool` | documented; superseded runs archived |
| Q-7 | CG benchmark `verify()` used an invalid criterion (CG does not guarantee a decreasing residual 2-norm) | benchmark smoke failed | verify bitwise equality with a sequential run | smoke test |
| Q-8 | `FixedBlockPool::deallocate` precondition unchecked | review | debug-build ownership check | — |
| Q-9 | **Installed package rejected `find_package(Atlas COMPONENTS …)`**: the config file never set `Atlas_<comp>_FOUND`, so `check_required_components` failed for every requested component | clean-copy install plus external consumer project (`scripts/test/install_test.py`) | set per-component `_FOUND` variables; unknown components still fail with a message | install test (CI job `install-consumer`), re-run locally: passes; negative check with a bogus component: correctly NOT FOUND |
| Q-10 | **Stack-use-after-scope in `parallel_for` (dynamic/guided schedules)**: the shared chunk counter was declared inside a `case` block while tasks using it ran until `group.wait()` after the `switch` — undefined behaviour, invisible on GCC/Windows and to TSan | first GitHub CI run, ASan+UBSan job (Clang 18): 80 test failures | counter moved to function scope | ASan job in CI |
| Q-11 | Portability: Clang's `-Wconversion` implies `-Wsign-conversion` (3 sites in tests/benchmarks); MSVC C4324 on intentional `alignas` padding | first CI run (Clang 18, MSVC) | sites fixed; `-Wsign-conversion` added to the GCC/Clang warning set so local builds catch it; C4324 disabled with justification | CI |
| Q-12 | Ten clang-tidy findings (uninitialized `BuildInfo::cxx_standard`, int multiplications widened to `size_t`, empty catch, missing `reserve`, `getenv` thread-safety) | first CI clang-tidy job | all fixed or annotated with a justified `NOLINT` (getenv; documented in the header) | CI |

No test was disabled, skipped, or loosened to make it pass. The one assertion that changed (Q-2) moved from a non-guaranteed outcome to a guaranteed one with exact bounds.

## 4. Coverage by risk area

| Risk | Tests |
|---|---|
| Race conditions | concurrent producers (8 × 5000 posts), concurrent pool use from 4 threads, stress repetition. **TSan not run** (unavailable on Windows; configured in CI). |
| Deadlocks | nested waits on a 1-worker pool (recursive Fibonacci), wait_idle/shutdown from inside a task rejected, shutdown with nested posts, repeated create/destroy (R-002), bursty submit/wait (R-003), no-spin pools (R-008) |
| Task dependencies | diamond graph × 50, 2000-node random DAG checking predecessors, cycle detection, failure skipping dependents |
| Exception safety | futures, TaskGroup first-exception rethrow, parallel_for exceptions under all 32 schedule configurations, graph node failure, uncaught post exceptions counted |
| Memory errors | pool reuse and ownership, arena alignment and reset, buffer pool caps, tracking-resource balance. **ASan/UBSan not run locally** (GCC on MinGW lacks ASan; configured in CI). |
| Numerical accuracy | analytic solution, LU comparison, n-step CG termination, GMRES vs LU, bitwise sequential/parallel equality, breakdown detection |
| Boundary conditions | empty ranges, n = 1, zero RHS, exact initial guess, single-vertex/empty graphs, restart > n, unreachable vertices, malformed and truncated input files |
| Platform | **only Windows/GCC verified**. Linux, macOS and MSVC are configured in CI, not run. |
| Benchmark reliability | per-case verification; noise floor quantified in E1 (1.21–1.49× spread of single-thread medians on this laptop) |

## 5. Static analysis

| Tool | Result |
|---|---|
| GCC 14 strict warning set | 0 warnings |
| clang-format 19.1.5 (`scripts/build/format.py --check`) | first run: 55 of 94 files deviated. Formatter applied once, then all 285 tests re-run (all pass). Final check: **0 of 94 need formatting**. |
| clang-tidy 19.1.5 (Visual Studio's bundled LLVM, against the GCC/MinGW compile database) | **Partial run.** The bundled LLVM lacks its compiler resource headers, so every translation unit reported one `mm_malloc.h` not-found error, and type information from those headers was incomplete. The 11 diagnostics it reported were triaged manually: 8 × `pro-type-member-init` on members whose types are `std::mutex`/`std::vector`/`std::unique_ptr` (unresolved because of the header failure), 2 × `bugprone-branch-clone` on `if (m) m->apply(...) else copy(...)` (the branches are different calls), and 1 × narrowing on an inline-asm operand. **None is a genuine defect.** A full run is configured in CI (`sanitizers.yml`, Linux, clang-tidy-18) and has not been executed. |

## 6. Outstanding quality items

1. Run the CI matrix (Linux GCC/Clang, macOS, MSVC); expect portability fixes.
2. Run ASan/UBSan and TSan in CI and resolve every report.
3. Add a code-coverage job (gcov/llvm-cov) to measure line coverage, which has not been measured.
4. Fuzz the Matrix Market, edge-list and config parsers (libFuzzer) — not done.
