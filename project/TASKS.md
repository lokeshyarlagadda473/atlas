# Atlas Task List

Status legend: ✅ done and verified · 🟡 done, verification pending outside this environment · ⬜ not started

## Stage 1: Inspect and plan

- ✅ Survey toolchain (GCC 14.2, MSVC without SDK, no CMake/Ninja/Clang/Doxygen preinstalled)
- ✅ Install CMake 4.x and Ninja via pip; pin GoogleTest by SHA-256
- ✅ project/PROJECT_SPEC.md, project/IMPLEMENTATION_PLAN.md, project/TASKS.md

## Stage 2: Foundation

- ✅ CMake project, component macro, compiler options (warnings, hardening, sanitizers), presets
- ✅ GoogleTest integration, CTest labels, examples run as tests
- ✅ CI workflows written (`ci.yml`, `sanitizers.yml`, `docs.yml`, `release.yml`)
- 🟡 CI workflows executed on GitHub (requires a remote repository)

## Stage 3: Modules

- ✅ Core: errors, Result/Status, Config, logging, platform/CPU features, RNG, JSON, version
- ✅ Runtime: thread pool (2 schedulers), futures, TaskGroup, cancellation, 4 loop schedules, deterministic reduce, transform, TaskGraph, statistics
- ✅ Memory: aligned allocation, FixedBlockPool, Arena, BufferPool, TrackingResource
- ✅ Compute: vector ops, Matrix, gemv, blocked gemm, LU solve, COO/CSR/CSC, SpMV, Matrix Market, CG, GMRES, Jacobi, generators
- ✅ Graph: edge list, adjacency list, CSR, BFS (seq/par), CC (union-find/label propagation), PageRank, generators, I/O
- ✅ Profiling: regions, JSON/Chrome trace, process memory, stats reports
- ✅ Backend: interface, CPU backend, unsupported GPU kinds
- ✅ AtlasBench: framework, 22 verified workloads, configs, run/report/compare scripts

## Stage 4: Continuous validation

- ✅ Build with zero warnings (GCC, strict warning set; `-Wsign-conversion` added)
- ✅ Test suite: 360 tests; concurrency tests stress-repeated; opt-in long stress (40× scale run locally, no failures)
- ✅ Defects found and fixed with regression tests (R-006 … R-028; see reports/QUALITY_AUDIT.md)
- ✅ CI on every platform passed on commit 670696e (private repo): Linux GCC 13 and Clang 18, Windows MSVC, macOS (macos-15, Apple Clang), ASan+UBSan, TSan, clang-tidy, clang-format 19.1.5, docs, install-and-consume, benchmark smoke. Commits after 670696e have **not** been through CI yet (see the final report)
- ✅ Independent numerical references, property-based tests, parser fuzz-lite, JSON validity, mutation sanity checks
- ✅ libFuzzer targets + bounded `Fuzz` workflow; corpus replay in every build
- ✅ Coverage measurement (CI job, 93.4% lines / 88.2% branches on Linux, 2026-11-27) · ⬜ continuous fuzzing · ⬜ tests for the uncovered solver-failure, cancellation-skip and `Arena` move-assignment paths

## Stage 5: Public-facing infrastructure

- ✅ MkDocs documentation site (strict build)
- ✅ Doxygen configuration; 🟡 generated reference (Doxygen not installable here; CI generates it)
- ✅ Static website with data-driven benchmark and research pages; local build and link check
- ✅ GitHub templates, CONTRIBUTING, CODE_OF_CONDUCT, SECURITY, GOVERNANCE, CITATION, AUTHORS
- ✅ Research infrastructure: RQ1–RQ4, hypotheses, configs, scripts, templates, E1 pilot report
- ✅ Benchmark documentation and stored results

## Stage 6: Audits

- ✅ reports/ARCHITECTURE_AUDIT.md
- ✅ reports/QUALITY_AUDIT.md
- ✅ reports/PERFORMANCE_AUDIT.md
- ✅ reports/EXTERNAL_DEVELOPER_READINESS.md (simulated first-time user on this machine)
- ✅ reports/FINAL_AUDIT.md

## Stage 7: Release preparation

- ✅ Version single-sourced in CMake; `check_version.py`; release notes draft; release checklist; packaging script
- ✅ Clean-copy build and install/consume test
- ✅ Owner decisions: repository URL, contacts, authors (2026-11-27)
- ✅ Published v0.1.0: public repo, tag, release, website (2026-11-27)

## Prioritized remaining work

1. Owner decisions in project/OWNER_DECISIONS.md; then run the early evaluator program (docs/community/early_evaluators.md).
2. Investigate why Atlas fork-join and task-spawn times grow with thread count (measured in reports/PERFORMANCE_REPORT.md; oneTBB is 2-6x faster on this machine). Cause not yet diagnosed.
3. Faster GEMM micro-kernel (currently 3-6x slower than OpenBLAS/Eigen); remove the per-task heap allocation (small-buffer `Task`).
4. Repeat the comparison on Linux and macOS and with pinned/fixed-frequency CPUs; add compare workloads for graph and task graphs where a fair equivalent exists.
5. E2 follow-ups: E2b on a different machine (independent confirmation), E3 grain sweep.
6. Coverage measurement; libFuzzer targets for the three parsers.
7. Review Dependabot major-version upgrades of the pinned Actions (PRs 1-3) after v0.1.0.
8. External developer trials (at least three people, at least two operating systems); vcpkg/Conan recipes.
9. Owner decisions: license confirmation, authors, contacts, repository URL, visibility, tagging and release, site deployment.
