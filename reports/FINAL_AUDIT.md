# Final Audit and Report — Atlas v0.1.0 (release candidate)

*Updated 2026-11-23 after the release-readiness phase. Everything stated as done below was executed (locally or in GitHub Actions on the private repository), and "not run" means not run. Environment: Windows 11, GCC 14.2.0 (MSYS2 UCRT64), CMake 4.4.5, Ninja 1.13.2, Python 3.14, Intel i7-11800H (8C/16T).*

## Definition of done (18 items)

| # | Item | Status | Evidence |
|---|---|---|---|
| 1 | Builds from a clean checkout | ✅ | Fresh copy of the source tree → `cmake --preset release` + build: success, 0 warnings |
| 2 | Core architecture implemented | ✅ | 7 component libraries, acyclic dependencies (ARCHITECTURE_AUDIT) |
| 3 | CPU parallel runtime works | ✅ | 189 concurrency tests; 50× stress repetition clean |
| 4 | Task scheduling and task graphs work | ✅ | 4 schedules × 2 schedulers tested; DAG tests incl. 2000-node random graph |
| 5 | Memory module works | ✅ | unit + concurrent pool tests |
| 6 | Numerical module works | ✅ | validated against LU and analytic solutions; bitwise seq/par equality |
| 7 | Graph module works | ✅ | BFS/CC/PageRank validated against sequential and closed-form results |
| 8 | Profiling works | ✅ | profiler tests; Chrome trace and JSON outputs |
| 9 | Benchmarks produce reproducible results | ✅ | 22 verified workloads plus a verified comparison suite (OpenMP, oneTBB, Eigen, OpenBLAS); stored runs with raw samples and metadata; reports generated from files. Results are from one laptop |
| 10 | Automated tests pass on supported configurations | ✅ (commit 2413b56) | 363/363 on Linux GCC 13, Linux Clang 18, Windows MSVC, macOS, local Windows/GCC 14; ASan+UBSan 361/361, TSan 221/221; clang-tidy, format, docs, install, benchmark and comparison smoke, fuzz: all green (CI runs 45891954447, 45891954548, 45891954442, 45891954422) |
| 11 | API documentation generated | 🟡 | Headers documented, Doxyfile ready; **Doxygen not available locally**, so not generated |
| 12 | User tutorials complete | ✅ | runtime, memory, numerical, graph, profiling, benchmarking |
| 13 | Website builds locally | ✅ | `python website/build.py`; 0 broken internal links; checked in browser (light/dark, 375 px) |
| 14 | GitHub contribution infrastructure ready | ✅ | templates, workflows, CONTRIBUTING, GOVERNANCE, CoC, SECURITY (contacts pending owner) |
| 15 | Research templates ready | ✅ | RQ1–RQ4, hypothesis/report/paper templates, E1 pilot executed |
| 16 | Installation independently verified | 🟡 | Install + external consumer project verified (after fixing Q-9). "Independently" in the strict sense (another person or machine) is **not done** |
| 17 | Security and license documentation present | ✅ | SECURITY.md, reports/SECURITY_REVIEW.md, LICENSE, dependency inventory (section K). License: Apache-2.0, confirmed by the owner 2026-11-26 |
| 18 | Final engineering audit complete | ✅ | this document plus four audit reports |

**16 verified, 2 partial (items 11 and 16): Doxygen output has not been generated here, and no independent person or machine has done the install. Item 10 is verified at 2413b56; documentation-only commits after it must pass CI again before tagging.**

---

## A. Project overview

Atlas is an open-source C++20 computing platform providing a CPU parallel runtime (work-stealing thread pool, task groups, loop schedules, deterministic reductions, task graphs), memory utilities, dense and sparse linear algebra with Krylov solvers, graph algorithms, profiling, a backend abstraction with a CPU implementation, and the AtlasBench benchmarking framework, together with documentation, a website, research infrastructure and project governance. Size: about 6,800 lines of library code (include + src), about 1,850 lines of tests, plus examples and benchmarks.

## B. Repository map

See `docs/contributing/repository.md`. In brief: `include/atlas/` (public headers by module), `src/` (implementations), `tests/` (unit, concurrency, numerical, integration, regression, data), `examples/`, `benchmarks/` (framework, workloads, configs, baselines, results), `research/`, `docs/`, `website/`, `scripts/`, `cmake/`, `.github/`.

## C. Technical architecture

Core ← {memory, runtime} ← {compute, graph, profiling, backend}. All data-parallel algorithms take an `ExecutionPolicy` (sequential or a pool, plus schedule, grain and cancellation token). Waiting threads help execute tasks, so nested parallelism shares one pool. Reductions partition by problem size only, which makes results deterministic. Details: `docs/architecture/`, ADR-0001 to ADR-0004.

## D. Implemented features (verified)

Listed in CHANGELOG.md under 0.1.0, each covered by tests or examples. Not implemented: GPU or distributed backends, NUMA, float/complex, external baselines, package-manager distribution.

## E. Build instructions (clean checkout)

```sh
cmake --preset release
cmake --build --preset release
ctest --preset release
cmake --install build/release --prefix <prefix>
python scripts/test/install_test.py --prefix <prefix>
```

Requirements: C++20 compiler, CMake ≥ 3.25 (presets), Ninja, Python ≥ 3.9, network access for GoogleTest when tests are on. Windows/MSYS2: put `<msys2>/ucrt64/bin` first on PATH.

## F. Testing report

- 360 CTest entries (unit 81, concurrency 189, numerical 48, integration 4, regression 28, examples 8, benchmark 2): 360 passed locally; the CI matrix passed at 670696e (details in reports/QUALITY_AUDIT.md).
- Validation phase added independent numerical references, property-based tests, parser fuzz-lite, strict JSON validation, mutation sanity checks and an opt-in long stress suite; it found and fixed about 19 further defects (R-010 … R-028, each regression test shown to fail on the unfixed code).
- **Not run:** code coverage, coverage-guided fuzzing, ARM/32-bit/other compilers, days-long soak tests.

## G. Benchmark report

- Atlas-only suite and E1: stored under `benchmarks/results/` and `research/results/` (see reports/PERFORMANCE_AUDIT.md); regenerate on the release commit.
- **Library comparison (new, measured):** `benchmarks/results/20261123T204221Z_comparison/`, summarised in `reports/PERFORMANCE_REPORT.md`. Atlas is 3–6× slower than OpenBLAS/Eigen on GEMM at ≤ 8 threads, and about 2–6× slower than oneTBB on fork–join and task spawning on this machine; against hand-written OpenMP loops it is faster or indistinguishable on loop-shaped workloads (MinGW libgomp). No general "faster than" claim is supported.
- Prospective experiment E2 (research/reports/E2_report.md): two of four registered hypotheses supported, two refuted; run flagged noisy; single machine.

## H. Documentation

README, CONTRIBUTING, CODE_OF_CONDUCT, SECURITY, GOVERNANCE, CHANGELOG, ROADMAP, AUTHORS, CITATION.cff, PROJECT_SPEC, IMPLEMENTATION_PLAN, TASKS, five audit reports. MkDocs site with 39 pages: getting started, installation, first program, troubleshooting, 7 tutorials, 10 architecture pages plus 4 ADRs, benchmark methodology, generated results, research, API header map, 8 developer-guide pages, release notes. Doxygen configuration.

## I. Website

```sh
pip install -r docs/requirements.txt   # optional; without MkDocs the docs page is a placeholder
python website/build.py                # -> website/_site/ (docs embedded under docs/)
python -m http.server 8765 --directory website/_site
python scripts/documentation/check_links.py
```

Pages: Home, Platform, Docs, Research, Benchmarks (generated from result files, with an empty state if there are none), Community, Roadmap, About. The site uses no external requests, analytics or cookies. **Not deployed.**

## J. Known limitations

CPU only; no GPU or distributed backends; `double` only; no NUMA awareness; lock-based queues with per-task heap allocation; **fork–join and task-spawn time grows with thread count and is well behind oneTBB (measured, cause undiagnosed)**; GEMM is not BLAS-class (3–6× behind OpenBLAS/Eigen); 32-bit vertex ids; benchmark and research data from one noisy laptop; coverage not measured; no coverage-guided fuzzing; Doxygen reference not generated locally; E1 is an exploratory pilot and E2 a single-machine prospective study.

## K. Security and dependency audit

| Dependency | Version | License | Use | How obtained |
|---|---|---|---|---|
| C++ standard library, threads | toolchain | toolchain's | runtime | — |
| GoogleTest | 1.15.2 | BSD-3-Clause | tests only | FetchContent, **SHA-256 pinned** |
| CMake / Ninja | 4.4.5 / 1.13.2 | BSD-3-Clause / Apache-2.0 | build tools | pip |
| MkDocs / mkdocs-material | 1.6.1 / 9.5.49 | BSD-2-Clause / MIT | docs only | pip, pinned in docs/requirements.txt |
| Doxygen | any | GPL-2.0 (tool only; output unaffected) | API docs | CI apt |
| Contributor Covenant | 2.1 | CC-BY-4.0 | CODE_OF_CONDUCT text | official text, attribution retained |
| Apache License | 2.0 | — | LICENSE | official text from apache.org |

The library has no runtime third-party dependencies. No credentials or secrets are in the tree. No telemetry. Result files contain hardware metadata but no host or user names; one generated file contained a local path and was sanitized, and the script was fixed so this cannot recur. Hardening flags are on by default. Parser robustness was improved (R-006). Sanitizers ran clean in CI; see reports/SECURITY_REVIEW.md. Outstanding: coverage-guided fuzzing; pinning GitHub Actions by SHA; private security and conduct contacts (owner decision).

## L. Release readiness

**Is Atlas genuinely ready for v0.1.0? As a source release for early adopters: close to ready, with conditions. As a polished or performance-competitive library: no.**

What is established: correctness evidence is strong for a 0.1 library (360 tests, five CI platforms, sanitizers, independent numerical references, about 19 audit defects fixed with regression tests). What is not: no external person has installed it; coverage and coverage-guided fuzzing are absent; performance is behind the established libraries in several measured areas (see reports/PERFORMANCE_REPORT.md) and release notes must say so.

Done since the last audit: CI green on 2413b56, release benchmark on 2413b56 (210/210 verified), Actions pinned by SHA, bounded libFuzzer runs with no findings. Conditions before tagging: (1) CI green on the final documentation commit; (2) the owner decisions in `project/OWNER_DECISIONS.md`; (3) owner decisions: license confirmation, authors, contacts, repository URL and visibility, tag and release; (4) privacy scan; see `docs/contributing/source_release_checklist_v0.1.0.md`. Release checklist: `docs/contributing/release.md`.

## M. Remaining work (prioritized)

See `project/TASKS.md` ("Prioritized remaining work").

## N. Expansion roadmap

v0.2.0: hardening and validation (items 2–8). Later 0.x: adaptive grain, NUMA-aware allocation, ILU(0)/BiCGStab, float/complex, direction-optimizing BFS, hardware counters. Research directions: CUDA/HIP backends behind `Backend` (design in docs/architecture/backend.md), distributed task graphs, an adaptive scheduling research programme. See ROADMAP.md.

## O. Adoption readiness

See reports/EXTERNAL_DEVELOPER_READINESS.md. An experienced C++ developer can understand, build, test, install and use Atlas from the documentation alone (shown on Windows/GCC, and the install-and-consume CI job builds `examples/consumer` against a fresh install on Linux). **Verdict: ready for an invited group of external testers; not yet for broad promotion** — first have at least three independent installs succeed and address the measured runtime-overhead gap.

> **Note on commit ids (2026-11-27).** Before the repository was made public, its history was rewritten to replace the author e-mail with a GitHub noreply address. Commit ids in the Markdown reports were updated to the new ids. Raw result files (`results.json`, `environment.json`) keep the ids recorded at run time; the mapping is in `docs/contributing/commit_id_mapping.md`.
