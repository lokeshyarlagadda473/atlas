# Phase 1 — Product validation (2026-12-11)

Before recruiting strangers, check what Atlas can actually claim. Each claim below is marked **Verified** (with its evidence), **Partly verified** (with what is missing), or **Not verified**.

## Performance claims

| Claim | Status | Evidence | Gap |
|---|---|---|---|
| Lock-free deques make fork–join about 2× faster at 4–16 threads | Verified on one machine | `reports/CHASE_LEV_DEQUES.md`: laptop, 16 hardware threads, 3 interleaved rounds; every round's ratio was 0.42–0.63 | One machine. Needs volunteer machines (different CPUs, Linux, macOS) |
| fork_join is 3.5× faster at 4 threads on Linux | Partly verified | GitHub runner, 4 vCPU, runs 48446825017 and 48456504667 | A single run on each side, on shared cloud hardware. Repeat 3× before quoting it externally |
| task_overhead is about 2× faster on Linux | Partly verified | Same runs | Same gap. The laptop shows no clear change: the median at 16 threads was 1.12× (noise range 0.93–1.28) |
| Atlas is about 1.6× slower than oneTBB on fork_join at 8 threads | Verified on one machine | Same laptop run, using the `atlas-compare` harness with identical workloads and verification | oneTBB has not been measured on Linux in CI (the perf workflow compares against OpenMP only). **Always quote this with "on one Windows laptop".** |
| Comparison methodology is fair | Verified | `atlas-compare`: the same workload and output check for every implementation; reports median and spread; anything not run is reported as *not performed* | No independent party has reviewed the methodology yet. Ask a parallel-computing evaluator to |

**Rule for external use:** quote a performance number only with its machine, thread count and benchmark name, and link the report. Never generalize a single-machine result.

## Platforms and compilers

Verified in CI on every push to `main`:
- Linux with GCC 13 and Clang 18.
- macOS (Apple Clang, arm64).
- Windows with MSVC.
- ASan+UBSan, TSan and clang-tidy.

The owner also builds locally with Windows GCC (MSYS2 UCRT64). **Not covered:** ARM Linux, Intel compilers, and GCC below 13 or Clang below 18. `docs/installation` should list only the verified set.

## Lock-free deque correctness

The design is ADR-0005, a Chase–Lev deque using the Lê et al. 2013 orderings, with `seq_cst` on `top`/`bottom`.

| Property | How it is argued or tested |
|---|---|
| A task is never lost or run twice | **New stress test** `Stress.ChaseLevDequesRunEveryTaskExactlyOnceAcrossGrowthAndSteals`. Each of 8,000 tasks per round has its own slot, and the test asserts every slot was hit exactly once (a sum can hide one loss plus one duplicate). Runs at 2, 4 and 8 threads with an external helper thread stealing. Passed 5 runs at 3× scale locally. |
| The growth path is exercised | The same test asserts the peak deque depth exceeds the initial capacity of 256 |
| Memory reclamation is safe | No reclamation while the pool is alive: grown arrays are retained until the deque is destroyed, so a thief holding an old array pointer never reads freed memory. The cost is memory bounded by about 2× the peak depth. Remaining tasks are freed in the destructor, after all threads have joined. |
| ABA on `top` cannot happen | `top` only increases (64-bit), so the compare-and-swap cannot see a recycled value |
| Last element: owner vs. thief race | Both sides compare-and-swap on `top`; exactly one wins (standard Chase–Lev argument) |
| Publication on weakly ordered CPUs | The slot store happens before the `bottom` release store, and thieves load `bottom` with `seq_cst`. The new array is published with a release store and loaded with acquire. CI runs the full suite on arm64 macOS. |
| Data races | ThreadSanitizer (Clang 18) and stress-tsan pass in CI |

**Honest limit:** TSan and stress tests can only find bugs in interleavings that actually happen. They do not prove correctness. Recommended next step: model-check the deque in isolation with a C11 memory-model checker (for example GenMC or CDSChecker) on push/pop/steal litmus tests. Until then, the claim is "a published algorithm, implemented with conservative orderings and stress-tested", not "proven correct".

## Installation

| Route | Status |
|---|---|
| FetchContent from a clean project at tag v0.1.0 | Verified: a clean Windows project, plus CI consumer jobs on Linux, macOS and Windows |
| vcpkg overlay port (`ports/atlas-hpc`) | Verified in CI on ubuntu-24.04 and windows-2022 |
| vcpkg upstream registry | Not submitted; deferred until after v0.2.0 |
| Spack, Conan | Not available (see INTEGRATION_PROSPECTS.md) |

Note: the FetchContent and vcpkg routes install **v0.1.0**, which does **not** include the lock-free deques. Evaluators who should see the new performance must use `main` until v0.2.0 is tagged. This is the strongest argument for releasing v0.2.0 soon.

## v0.2.0 release readiness

Answer: **almost — only a few tasks remain.**

| Roadmap item | Status |
|---|---|
| FetchContent, coverage, policies, quickstart, thread-safety guide, roadmap | Done |
| Task-startup overhead | Done (ADR-0005; documented in known limitations) |
| Tests for high-risk uncovered paths | Done (`tests/regression/test_coverage_gaps.cpp`; new deque stress test) |
| vcpkg overlay port | Done; upstream submission after release |
| Fixes from external evaluators | Waiting: no evaluators yet |
| Remaining release steps | Update `CHANGELOG.md` (done in this commit) → version bump → the release checklist in `docs/contributing/release.md` → tag (owner only) |

**Recommendation:** release v0.2.0 **before** inviting the first 10 evaluators, so they install a tagged version that includes the fix. Alternatively, have the first evaluators use `main` and let their fixes become v0.2.0. The second option matches the original roadmap ("fixes for whatever the first external evaluators report") and costs one or two weeks.
