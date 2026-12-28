# Known limitations (v0.2.0)

Read this before deciding whether Atlas fits your problem. Everything here is a current fact about v0.2.0, not a promise about later versions.

## Scope

- **CPU only.** There are no GPU (CUDA/HIP/SYCL) or distributed (MPI) backends. The `Backend` interface exists; `create_backend()` returns `unsupported` for non-CPU kinds.
- **`double` only** in the numerical module; no `float`, complex or mixed precision.
- **No NUMA awareness**: no thread or memory placement by socket.
- **32-bit vertex ids** in the graph module (up to about 4.29 billion vertices).
- **Not on package managers yet** (vcpkg, Conan, Spack, distribution packages). Use CMake FetchContent (see the [quickstart](getting_started/quickstart.md)) or build from source. A vcpkg overlay port is in `ports/atlas-hpc/`; it is not in the upstream vcpkg registry.
- **Python package not on PyPI.** pip builds `atlas_hpc` from source. MinGW is not supported for it: in a test on one Windows laptop the process did not exit after using the thread pool.
- **APIs may change** in any 0.x minor version (Semantic Versioning, pre-1.0 rules).

## Performance (measured; see reports/PERFORMANCE_REPORT.md)

These come from one laptop (Intel i7-11800H, Windows, GCC 14) and may differ on your machine. The library comparisons were measured with v0.1.0 and have not been repeated, except the fork–join figure, which is for the v0.2.0 scheduler.

- **Dense GEMM is not BLAS-class**: 3–6× slower than OpenBLAS and Eigen at ≤ 8 threads. Use a BLAS for dense linear algebra.
- **Task-spawn overhead is still higher than OpenMP's.** Lock-free Chase–Lev deques (ADR-0005, December 2026) halved fork–join time at 4–16 threads; Atlas is now about 1.6× oneTBB at 8 threads on the development laptop, down from 2–6×. Details are in `reports/CHASE_LEV_DEQUES.md`. Very fine-grained parallelism is still a weak spot, so use tasks of roughly 20 µs or more.
- **Irregular `parallel_for`**: oneTBB's dynamic partitioners were 1.2–1.5× faster than Atlas's comparable schedules.
- Sparse kernels (SpMV, CG) are within roughly 0.3–1.4× of Eigen, OpenMP and oneTBB depending on thread count, with no uniform winner.
- Every task submission allocates on the heap. Tasks posted from outside the pool use a locked inbox; worker-spawned tasks use lock-free deques.

## Reproducibility: exactly what is guaranteed

`parallel_reduce`, `dot`, `norm2`, conjugate gradient and GMRES return **bit-identical results for any thread count and either scheduler**, provided all of the following are the same: the input data, the Atlas version, the compiler and its version, the build flags (including optimisation and `-ffast-math`-style options), the CPU architecture and the floating-point environment (rounding mode, denormal handling). This is tested.

Not guaranteed and not tested: identical results **across** compilers, compiler versions, operating systems, CPU models or architectures. Results will usually agree to within floating-point rounding, not bit-for-bit. Many numerical users do not need bit-identical results at all — error bounds matter more — so this guarantee is useful mainly for debugging, regression testing, teaching and reproducibility research. A faster reduction mode with relaxed ordering is under consideration.

## Platforms

- Tested in CI: Linux (GCC 13, Clang 18), macOS (Apple Clang, arm64), Windows (MSVC 2022), plus local Windows/GCC (MSYS2). Sanitizers (ASan, UBSan, TSan) run on Linux/Clang only.
- **Untested**: ARM Linux, 32-bit targets, FreeBSD, compilers older than those above, big-endian systems.

## Quality and security

- Code coverage was first measured on 2026-11-27: 93.4% of lines and 88.2% of branches in library code on Linux CI (94.5% / 88.9% locally on Windows) (details and the known uncovered paths in `reports/QUALITY_AUDIT.md`). CI reports it on every push.
- Parsers (Matrix Market, edge lists, configuration files) have regression tests, a corpus-replay test, and a libFuzzer setup with bounded CI runs (see `reports/SECURITY_REVIEW.md` for exactly what has run). Treat files from untrusted sources with care and cap sizes before calling Atlas.
- No independent users have reported their experience yet. The early evaluator program (`docs/community/early_evaluators.md`) exists to change that.

## Research results

The scheduling studies (E1, E2) were run on one laptop. E1 is an exploratory pilot; E2 is a single-machine prospective study whose run was flagged noisy. Neither supports general claims about other machines.
