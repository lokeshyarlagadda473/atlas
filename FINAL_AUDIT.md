# Final Audit and Report — Atlas v0.1.0 (release candidate)

*Date: 2026-11-23. Everything stated as done below was executed in this environment, and "not run" means not run. Environment: Windows 11, GCC 14.2.0 (MSYS2 UCRT64), CMake 4.4.5, Ninja 1.13.2, Python 3.14, Intel i7-11800H (8C/16T).*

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
| 9 | Benchmarks produce reproducible results | ✅ | 22 verified workloads; stored runs with raw samples and metadata; reports generated from files |
| 10 | Automated tests pass on supported configurations | 🟡 | 285/285 on Windows/GCC. Linux/macOS/MSVC configured in CI, **not run** |
| 11 | API documentation generated | 🟡 | Headers documented, Doxyfile ready; **Doxygen not available locally**, so not generated |
| 12 | User tutorials complete | ✅ | runtime, memory, numerical, graph, profiling, benchmarking |
| 13 | Website builds locally | ✅ | `python website/build.py`; 0 broken internal links; checked in browser (light/dark, 375 px) |
| 14 | GitHub contribution infrastructure ready | ✅ | templates, workflows, CONTRIBUTING, GOVERNANCE, CoC, SECURITY (contacts pending owner) |
| 15 | Research templates ready | ✅ | RQ1–RQ4, hypothesis/report/paper templates, E1 pilot executed |
| 16 | Installation independently verified | 🟡 | Install + external consumer project verified (after fixing Q-9). "Independently" in the strict sense (another person or machine) is **not done** |
| 17 | Security and license documentation present | ✅ | SECURITY.md, LICENSE, dependency inventory (section K) |
| 18 | Final engineering audit complete | ✅ | this document plus four audit reports |

**15 fully verified, 3 partially (items 10, 11, 16), all blocked on external infrastructure or people.**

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

- 285 CTest entries (275 GoogleTest cases, 8 examples, 2 benchmark checks): **285 passed, 0 failed** on the original tree and on a clean copy.
- Concurrency, integration and regression tests repeated 50× after the final runtime change: **10,050 / 10,050 passed**. R-009, added afterwards, was repeated 30× (all passed) and was shown to fail with the defect reintroduced.
- Nine defects found and fixed during development (QUALITY_AUDIT Q-1 … Q-9). None was hidden by weakening a test.
- **Not run:** ASan/UBSan/TSan (unsupported with MinGW on Windows), MSVC (no Windows SDK installed), Clang builds, Linux, macOS, code coverage, fuzzing.

## G. Benchmark report

Measured runs (all instances verified):

- `benchmarks/results/20261123T013646Z_default-suite/` — 210 instances
- `benchmarks/results/20261123T013548Z_fork-join/` — 20 instances
- `research/results/20261123T013259Z_scheduling-study-E1/` — 240 instances

Selected measured values (medium sizes, medians): GEMM n=384 at 21.1 GFLOP/s on 16 threads (6.9× over 1 thread); SpMV saturates at about 4 threads (bandwidth-bound; triad 21.2 GB/s); parallel BFS on R-MAT scale 18 at 1.09 G edges/s (3.5× over sequential CSR BFS); fork/join latency of 0.40 µs at 1 thread and 34.7 µs at 16 (work stealing), 130.8 µs at 16 (central queue). Full data: PERFORMANCE_AUDIT.md and docs/performance/results.md (generated). Superseded runs are kept with explanations. **No external library comparisons were made.**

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

CPU only; no GPU or distributed backends; `double` only; no NUMA awareness; lock-based queues with per-task heap allocation (about 0.6–1.3 µs/task); fork/join latency grows with thread count (P-4, open); GEMM is not BLAS-class; 32-bit vertex ids; verified on one OS/compiler only; sanitizers, clang-tidy (fully), Doxygen, coverage and fuzzing not run locally; benchmark data from one noisy laptop; E1 is an exploratory pilot.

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

The library has no runtime third-party dependencies. No credentials or secrets are in the tree. No telemetry. Result files contain hardware metadata but no host or user names; one generated file contained a local path and was sanitized, and the script was fixed so this cannot recur. Hardening flags are on by default. Parser robustness was improved (R-006). Outstanding: fuzzing; sanitizer runs; private security and conduct contacts (owner decision).

## L. Release readiness

**Ready to tag v0.1.0 as a source release once the owner completes the one-time setup** (repository URL, contacts, authors) and **CI passes on at least Linux**. It is not ready to be advertised as cross-platform until the CI matrix and sanitizer jobs have run green. All versioning, release-notes, packaging and checklist infrastructure is in place (`docs/contributing/release.md`).

## M. Remaining work (prioritized)

1. Owner setup: repository, contacts, authors, license confirmation.
2. Run CI (Linux GCC/Clang, macOS, MSVC); fix findings.
3. ASan/UBSan/TSan and full clang-tidy in CI; resolve reports.
4. Generate the Doxygen reference (CI).
5. Fork/join latency (P-4); small-buffer `Task`; reduction scratch reuse.
6. External developer trials (at least 3 people, Linux and macOS).
7. Coverage measurement and parser fuzzing.
8. 32-bit sparse indices; external baselines (OpenMP, oneTBB, Eigen, OpenBLAS).
9. vcpkg/Conan recipes.
10. Research: E1b on fixed-frequency machines; E3 grain sweep.

## N. Expansion roadmap

v0.2.0: hardening and validation (items 2–8). Later 0.x: adaptive grain, NUMA-aware allocation, ILU(0)/BiCGStab, float/complex, direction-optimizing BFS, hardware counters. Research directions: CUDA/HIP backends behind `Backend` (design in docs/architecture/backend.md), distributed task graphs, an adaptive scheduling research programme. See ROADMAP.md.

## O. Adoption readiness

See EXTERNAL_DEVELOPER_READINESS.md. An experienced C++ developer can understand, build, test, install and use Atlas from the documentation alone (shown on Windows/GCC, including an external consumer project). Contributing requires the public repository. **Verdict: ready for an invited group of external testers; not yet for broad promotion** — the international-adoption campaign should start only after CI has run on all platforms and at least three independent installs succeed.
