# Atlas v0.1.0 Implementation Plan

This plan was written at the start of development and annotated as work progressed.

## Environment found (Windows 11 host)

| Tool | Status | Action |
|---|---|---|
| GCC 14.2 (MSYS2 UCRT64) | present | primary compiler |
| MSVC 14.44 (VS 2022) | compiler present, **Windows SDK missing** | cannot link locally → covered by CI only |
| Clang | not installed (only clang-format/clang-tidy from VS) | covered by CI |
| CMake, Ninja | missing | installed via `pip install cmake ninja` (Kitware PyPI wheels) |
| GoogleTest | missing | CMake FetchContent, v1.15.2 pinned by SHA-256 |
| Doxygen | missing (MSYS2 mirror out of date) | config provided; generation runs in CI |
| MkDocs | missing | installed via pip |
| Python 3.14 | present | scripts use the standard library only |

## Architecture decisions

1. **Component libraries** (`atlas_core`, `atlas_memory`, `atlas_runtime`, `atlas_profiling`, `atlas_compute`, `atlas_graph`, `atlas_backend`) with an acyclic dependency graph; umbrella target `Atlas::atlas`. (ADR-0001)
2. **Lock-based work-stealing deques** rather than lock-free Chase–Lev: simpler, TSan-checkable; revisit only with measurements. (ADR-0002)
3. **Deterministic reductions**: partitioning depends only on the problem size, never the thread count. (ADR-0003)
4. **Error model**: exceptions for precondition violations, `Result<T>` for environmental failures, status fields for numerical non-convergence. (ADR-0004)
5. **32-bit vertex ids**, 64-bit edge offsets in graphs; `size_t` indices in sparse matrices for v0.1.
6. **Portable RNG** (xoshiro256**) so generated workloads are identical on every platform.

## Stages and status

| Stage | Content | Status |
|---|---|---|
| 1 Inspect & plan | toolchain survey, specs, plan, tasks | done |
| 2 Foundation | CMake, presets, compiler options, GoogleTest, first example | done |
| 3 Modules | core → runtime → memory → compute → graph → profiling → backend | done |
| 3b Benchmarking | AtlasBench framework, 22 workloads, scripts | done |
| 4 Continuous validation | build + tests after each module, stress repetition of concurrency tests | done (local GCC only) |
| 5 Public infrastructure | docs site, website, GitHub templates/workflows, research | done |
| 6 Final audit | reports/FINAL_AUDIT.md + four audit reports | done |
| 7 Release preparation | checklist, release notes draft, install verification | done (publication requires owner authorization) |

See [TASKS.md](TASKS.md) for the detailed task list and remaining work.
