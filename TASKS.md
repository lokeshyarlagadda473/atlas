# Atlas Task List

Status legend: ✅ done and verified · 🟡 done, verification pending outside this environment · ⬜ not started

## Stage 1: Inspect and plan

- ✅ Survey toolchain (GCC 14.2, MSVC without SDK, no CMake/Ninja/Clang/Doxygen preinstalled)
- ✅ Install CMake 4.x and Ninja via pip; pin GoogleTest by SHA-256
- ✅ PROJECT_SPEC.md, IMPLEMENTATION_PLAN.md, TASKS.md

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

- ✅ Build with zero warnings (GCC, strict warning set)
- ✅ Full test suite passing; concurrency tests stress-repeated 50×
- ✅ Defects found and fixed with regression tests (R-006 … R-009; see QUALITY_AUDIT.md)
- 🟡 ASan/UBSan/TSan runs (configured; unsupported on this Windows/MinGW host)
- 🟡 MSVC build (Windows SDK missing locally)
- ✅ clang-format clean (94/94 files)
- 🟡 clang-tidy: partial local run (all findings triaged as false positives caused by missing resource headers); full run in CI not yet executed

## Stage 5: Public-facing infrastructure

- ✅ MkDocs documentation site (strict build)
- ✅ Doxygen configuration; 🟡 generated reference (Doxygen not installable here; CI generates it)
- ✅ Static website with data-driven benchmark and research pages; local build and link check
- ✅ GitHub templates, CONTRIBUTING, CODE_OF_CONDUCT, SECURITY, GOVERNANCE, CITATION, AUTHORS
- ✅ Research infrastructure: RQ1–RQ4, hypotheses, configs, scripts, templates, E1 pilot report
- ✅ Benchmark documentation and stored results

## Stage 6: Audits

- ✅ ARCHITECTURE_AUDIT.md
- ✅ QUALITY_AUDIT.md
- ✅ PERFORMANCE_AUDIT.md
- ✅ EXTERNAL_DEVELOPER_READINESS.md (simulated first-time user on this machine)
- ✅ FINAL_AUDIT.md

## Stage 7: Release preparation

- ✅ Version single-sourced in CMake; `check_version.py`; release notes draft; release checklist; packaging script
- ✅ Clean-copy build and install/consume test
- ⬜ Owner decisions: repository URL, contacts, authors (see docs/contributing/release.md)
- ⬜ Publish (tag, push, release, deploy) — requires explicit owner authorization

## Prioritized remaining work

1. Create the public repository and run CI on all platforms; fix portability findings.
2. Sanitizer runs (ASan/UBSan/TSan) in CI; resolve all reports.
3. Reduce fork/join latency at high thread counts (PERFORMANCE_AUDIT P-4).
4. Remove the per-task heap allocation (small-buffer `Task`) and the per-reduction allocation.
5. External developer trials (at least three people, at least two operating systems).
6. Measure code coverage; fuzz the parsers.
7. External baselines (OpenMP, oneTBB, Eigen, OpenBLAS) with published methodology.
8. vcpkg/Conan recipes.
9. E1b on fixed-frequency machines; E3 grain sweep.
