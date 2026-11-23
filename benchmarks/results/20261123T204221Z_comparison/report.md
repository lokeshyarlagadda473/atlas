# Atlas comparison report: comparison

All values are measured and read from `results.json`. See *Method* and *Limitations* below before drawing conclusions; they apply to this machine and these inputs only.

## Environment

| Property | Value |
|---|---|
| Measured (UTC) | 2026-11-23T20:47:10Z |
| CPU | 11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz (16 logical cores) |
| Memory / OS | 15.7 GiB / windows x86_64 |
| Compiler | gcc 14.2.0 |
| Compile flags | `-O3 -DNDEBUG`; build_type=Release, march_native=ON, hardening=ON, sanitizer= |
| Atlas | 0.1.0 (commit 781e1a2efaa7) |
| Warm-up / repetitions | 3 / 15 (all raw samples stored) |
| blas.config | OpenBLAS 0.3.30  USE64BITINT DYNAMIC_ARCH NO_AFFINITY SkylakeX MAX_THREADS=24 |
| blas.ilp64 | yes |
| blas.library | libscipy_openblas64_-9e3e5a4229c1ca39f10dc82bba9e2b2b.dll |
| blas.thread_control | yes (openblas_set_num_threads) |
| eigen.openmp_threading | yes (GEMM can use OpenMP threads) |
| eigen.simd_in_use | AVX512, FMA, AVX2, AVX, SSE, SSE2, SSE3, SSSE3, SSE4.1, SSE4.2 |
| eigen.version | 3.4.1 |
| openmp.compiler_runtime | the compiler's bundled OpenMP runtime (see compiler version) |
| openmp.default_max_threads | 16 |
| openmp.spec_date | 201511 |
| tbb.interface_version | 12200 |
| tbb.runtime_interface_version | 12200 |
| tbb.version | 2023.2.0 |

## Validity

184 instances measured; **0 failed verification** (excluded below).

## Comparisons NOT performed

- **graph algorithms (BFS, connected components, PageRank)**: not compared: no external graph library is included in this suite
- **task graphs**: not compared: oneTBB's flow graph is a different programming model; no equivalent workload was implemented
- **memory allocators**: not compared: no external allocator (jemalloc, tbb::scalable_allocator, ...) is included
- **GMRES / Jacobi preconditioning**: not compared: Eigen's equivalents differ in restart and orthogonalization details

## Results

Median time per run. *Ratio* = other / Atlas (> 1: Atlas faster) with its 95% bootstrap CI; verdict from the CI. Atlas variant used for each comparison is named in the heading.

### axpy (size = medium)

**eigen** `default` vs **atlas** `default`

| threads | atlas | eigen | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 6.170 ms (cv 0.03) | 6.312 ms (cv 0.02) | 1.02 [0.99, 1.04] | indistinguishable |
| 2 | 4.078 ms (cv 0.05) | 6.312 ms (cv 0.02) | 1.55 [1.49, 1.59] | Atlas faster |
| 4 | 3.671 ms (cv 0.05) | 6.312 ms (cv 0.02) | 1.72 [1.62, 1.78] | Atlas faster |
| 8 | 4.210 ms (cv 0.03) | 6.312 ms (cv 0.02) | 1.50 [1.47, 1.54] | Atlas faster |
| 16 | 4.390 ms (cv 0.06) | 6.312 ms (cv 0.02) | 1.44 [1.37, 1.50] | Atlas faster |

**openmp** `default` vs **atlas** `default`

| threads | atlas | openmp | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 6.170 ms (cv 0.03) | 8.387 ms (cv 0.12) | 1.36 [1.25, 1.50] | Atlas faster |
| 2 | 4.078 ms (cv 0.05) | 5.806 ms (cv 0.11) | 1.42 [1.34, 1.65] | Atlas faster |
| 4 | 3.671 ms (cv 0.05) | 5.576 ms (cv 0.12) | 1.52 [1.33, 1.68] | Atlas faster |
| 8 | 4.210 ms (cv 0.03) | 4.984 ms (cv 0.09) | 1.18 [1.17, 1.28] | Atlas faster |
| 16 | 4.390 ms (cv 0.06) | 5.025 ms (cv 0.08) | 1.14 [1.09, 1.20] | Atlas faster |

**std** `default` vs **atlas** `default`

| threads | atlas | std | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 6.170 ms (cv 0.03) | 6.649 ms (cv 0.03) | 1.08 [1.05, 1.11] | Atlas faster |
| 2 | 4.078 ms (cv 0.05) | 6.649 ms (cv 0.03) | 1.63 [1.57, 1.69] | Atlas faster |
| 4 | 3.671 ms (cv 0.05) | 6.649 ms (cv 0.03) | 1.81 [1.71, 1.88] | Atlas faster |
| 8 | 4.210 ms (cv 0.03) | 6.649 ms (cv 0.03) | 1.58 [1.55, 1.63] | Atlas faster |
| 16 | 4.390 ms (cv 0.06) | 6.649 ms (cv 0.03) | 1.51 [1.45, 1.58] | Atlas faster |

**tbb** `default` vs **atlas** `default`

| threads | atlas | tbb | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 6.170 ms (cv 0.03) | 6.309 ms (cv 0.07) | 1.02 [0.98, 1.08] | indistinguishable |
| 2 | 4.078 ms (cv 0.05) | 4.963 ms (cv 0.25) | 1.22 [1.13, 1.60] | Atlas faster |
| 4 | 3.671 ms (cv 0.05) | 4.680 ms (cv 0.08) | 1.27 [1.19, 1.34] | Atlas faster |
| 8 | 4.210 ms (cv 0.03) | 4.265 ms (cv 0.04) | 1.01 [0.97, 1.04] | indistinguishable |
| 16 | 4.390 ms (cv 0.06) | 4.072 ms (cv 0.02) | 0.93 [0.89, 0.97] | Atlas slower |

### cg (size = medium)

**eigen** `default` vs **atlas** `default`

| threads | atlas | eigen | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 1.092 s (cv 0.10) | 666.397 ms (cv 0.06) | 0.61 [0.57, 0.68] | Atlas slower |
| 2 | 793.601 ms (cv 0.10) | 666.397 ms (cv 0.06) | 0.84 [0.81, 0.90] | Atlas slower |
| 4 | 526.737 ms (cv 0.09) | 666.397 ms (cv 0.06) | 1.27 [1.19, 1.38] | Atlas faster |
| 8 | 459.238 ms (cv 0.06) | 666.397 ms (cv 0.06) | 1.45 [1.39, 1.55] | Atlas faster |
| 16 | 458.124 ms (cv 0.08) | 666.397 ms (cv 0.06) | 1.45 [1.41, 1.59] | Atlas faster |

### fork_join (size = medium)

**openmp** `schedule=static` vs **atlas** `schedule=static`

| threads | atlas | openmp | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 8.462 ms (cv 0.36) | 100.394 ms (cv 0.12) | 11.86 [8.69, 15.54] | Atlas faster |
| 2 | 37.351 ms (cv 0.12) | 430.585 ms (cv 0.13) | 11.53 [10.45, 12.63] | Atlas faster |
| 4 | 70.724 ms (cv 0.09) | 571.583 ms (cv 0.12) | 8.08 [7.23, 9.33] | Atlas faster |
| 8 | 167.990 ms (cv 0.14) | 815.457 ms (cv 0.05) | 4.85 [4.54, 5.26] | Atlas faster |
| 16 | 350.765 ms (cv 0.11) | 1.368 s (cv 0.04) | 3.90 [3.67, 4.24] | Atlas faster |

**tbb** `schedule=auto` vs **atlas** `schedule=static`

| threads | atlas | tbb | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 8.462 ms (cv 0.36) | 4.784 ms (cv 0.34) | 0.57 [0.33, 0.74] | Atlas slower |
| 2 | 37.351 ms (cv 0.12) | 10.226 ms (cv 0.10) | 0.27 [0.25, 0.30] | Atlas slower |
| 4 | 70.724 ms (cv 0.09) | 18.778 ms (cv 0.11) | 0.27 [0.23, 0.27] | Atlas slower |
| 8 | 167.990 ms (cv 0.14) | 43.405 ms (cv 0.04) | 0.26 [0.24, 0.28] | Atlas slower |
| 16 | 350.765 ms (cv 0.11) | 70.780 ms (cv 0.02) | 0.20 [0.19, 0.22] | Atlas slower |

### gemm (size = medium)

**blas** `default` vs **atlas** `default`

| threads | atlas | blas | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 20.316 ms (cv 0.17) | 4.286 ms (cv 0.17) | 0.21 [0.17, 0.23] | Atlas slower |
| 2 | 12.058 ms (cv 0.11) | 2.168 ms (cv 0.20) | 0.18 [0.17, 0.23] | Atlas slower |
| 4 | 6.287 ms (cv 0.10) | 1.928 ms (cv 0.08) | 0.31 [0.29, 0.33] | Atlas slower |
| 8 | 4.495 ms (cv 0.08) | 1.047 ms (cv 0.06) | 0.23 [0.22, 0.25] | Atlas slower |
| 16 | 3.031 ms (cv 0.12) | 676.9 µs (cv 0.16) | 0.22 [0.21, 0.26] | Atlas slower |

**eigen** `default` vs **atlas** `default`

| threads | atlas | eigen | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 20.316 ms (cv 0.17) | 4.377 ms (cv 0.18) | 0.22 [0.15, 0.24] | Atlas slower |
| 2 | 12.058 ms (cv 0.11) | 2.755 ms (cv 0.27) | 0.23 [0.16, 0.30] | Atlas slower |
| 4 | 6.287 ms (cv 0.10) | 1.857 ms (cv 0.14) | 0.30 [0.25, 0.31] | Atlas slower |
| 8 | 4.495 ms (cv 0.08) | 984.5 µs (cv 0.15) | 0.22 [0.20, 0.25] | Atlas slower |
| 16 | 3.031 ms (cv 0.12) | 6.227 ms (cv 0.38) | 2.05 [1.51, 2.47] | Atlas faster |

**naive** `default` vs **atlas** `default`

| threads | atlas | naive | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 20.316 ms (cv 0.17) | 91.812 ms (cv 0.09) | 4.52 [3.87, 4.97] | Atlas faster |
| 2 | 12.058 ms (cv 0.11) | 91.812 ms (cv 0.09) | 7.61 [6.65, 8.23] | Atlas faster |
| 4 | 6.287 ms (cv 0.10) | 91.812 ms (cv 0.09) | 14.60 [13.18, 15.40] | Atlas faster |
| 8 | 4.495 ms (cv 0.08) | 91.812 ms (cv 0.09) | 20.42 [18.53, 21.83] | Atlas faster |
| 16 | 3.031 ms (cv 0.12) | 91.812 ms (cv 0.09) | 30.29 [27.00, 32.23] | Atlas faster |

**openmp** `default` vs **atlas** `default`

| threads | atlas | openmp | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 20.316 ms (cv 0.17) | 18.834 ms (cv 0.17) | 0.93 [0.81, 1.05] | indistinguishable |
| 2 | 12.058 ms (cv 0.11) | 11.254 ms (cv 0.18) | 0.93 [0.76, 1.01] | indistinguishable |
| 4 | 6.287 ms (cv 0.10) | 6.685 ms (cv 0.16) | 1.06 [0.98, 1.19] | indistinguishable |
| 8 | 4.495 ms (cv 0.08) | 3.656 ms (cv 0.10) | 0.81 [0.76, 0.88] | Atlas slower |
| 16 | 3.031 ms (cv 0.12) | 2.745 ms (cv 0.08) | 0.91 [0.86, 0.98] | Atlas slower |

### irregular_loop (size = medium)

**openmp** `distribution=heavy_tail;grain=64;schedule=dynamic` vs **atlas** `distribution=heavy_tail;grain=64;schedule=dynamic`

| threads | atlas | openmp | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 75.393 ms (cv 0.11) | 72.887 ms (cv 0.09) | 0.97 [0.86, 1.05] | indistinguishable |
| 2 | 34.803 ms (cv 0.12) | 40.578 ms (cv 0.06) | 1.17 [1.01, 1.29] | Atlas faster |
| 4 | 17.724 ms (cv 0.09) | 17.930 ms (cv 0.11) | 1.01 [0.98, 1.16] | indistinguishable |
| 8 | 9.611 ms (cv 0.05) | 9.862 ms (cv 0.05) | 1.03 [0.97, 1.08] | indistinguishable |
| 16 | 5.955 ms (cv 0.08) | 6.708 ms (cv 0.07) | 1.13 [1.08, 1.20] | Atlas faster |

**openmp** `distribution=heavy_tail;grain=64;schedule=guided` vs **atlas** `distribution=heavy_tail;grain=64;schedule=guided`

| threads | atlas | openmp | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 63.797 ms (cv 0.18) | 73.973 ms (cv 0.10) | 1.16 [1.03, 1.25] | Atlas faster |
| 2 | 32.547 ms (cv 0.07) | 41.059 ms (cv 0.15) | 1.26 [1.15, 1.47] | Atlas faster |
| 4 | 19.297 ms (cv 0.05) | 21.780 ms (cv 0.10) | 1.13 [1.05, 1.22] | Atlas faster |
| 8 | 8.968 ms (cv 0.09) | 11.375 ms (cv 0.09) | 1.27 [1.16, 1.38] | Atlas faster |
| 16 | 5.417 ms (cv 0.07) | 6.635 ms (cv 0.08) | 1.22 [1.17, 1.34] | Atlas faster |

**openmp** `distribution=heavy_tail;grain=auto;schedule=static` vs **atlas** `distribution=heavy_tail;grain=auto;schedule=static`

| threads | atlas | openmp | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 54.160 ms (cv 0.04) | 58.674 ms (cv 0.13) | 1.08 [0.97, 1.19] | indistinguishable |
| 2 | 32.447 ms (cv 0.14) | 41.173 ms (cv 0.08) | 1.27 [1.19, 1.49] | Atlas faster |
| 4 | 21.017 ms (cv 0.10) | 21.579 ms (cv 0.08) | 1.03 [0.98, 1.20] | indistinguishable |
| 8 | 11.547 ms (cv 0.05) | 11.975 ms (cv 0.06) | 1.04 [0.95, 1.07] | indistinguishable |
| 16 | 6.988 ms (cv 0.06) | 8.594 ms (cv 0.06) | 1.23 [1.18, 1.32] | Atlas faster |

**std** `distribution=heavy_tail` vs **atlas** `distribution=heavy_tail;grain=auto;schedule=static`

| threads | atlas | std | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 54.160 ms (cv 0.04) | 54.153 ms (cv 0.13) | 1.00 [0.95, 1.11] | indistinguishable |
| 2 | 32.447 ms (cv 0.14) | 54.153 ms (cv 0.13) | 1.67 [1.55, 2.01] | Atlas faster |
| 4 | 21.017 ms (cv 0.10) | 54.153 ms (cv 0.13) | 2.58 [2.40, 3.00] | Atlas faster |
| 8 | 11.547 ms (cv 0.05) | 54.153 ms (cv 0.13) | 4.69 [4.31, 5.15] | Atlas faster |
| 16 | 6.988 ms (cv 0.06) | 54.153 ms (cv 0.13) | 7.75 [7.31, 8.78] | Atlas faster |

**tbb** `distribution=heavy_tail;grain=64;schedule=simple` vs **atlas** `distribution=heavy_tail;grain=64;schedule=recursive`

| threads | atlas | tbb | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 67.928 ms (cv 0.11) | 54.676 ms (cv 0.10) | 0.80 [0.74, 0.91] | Atlas slower |
| 2 | 36.697 ms (cv 0.08) | 28.303 ms (cv 0.06) | 0.77 [0.71, 0.82] | Atlas slower |
| 4 | 20.376 ms (cv 0.06) | 14.621 ms (cv 0.05) | 0.72 [0.68, 0.76] | Atlas slower |
| 8 | 10.444 ms (cv 0.05) | 8.435 ms (cv 0.05) | 0.81 [0.76, 0.83] | Atlas slower |
| 16 | 6.575 ms (cv 0.10) | 4.746 ms (cv 0.07) | 0.72 [0.67, 0.80] | Atlas slower |

**tbb** `distribution=heavy_tail;grain=auto;schedule=auto` vs **atlas** `distribution=heavy_tail;grain=auto;schedule=recursive`

| threads | atlas | tbb | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 67.706 ms (cv 0.15) | 56.679 ms (cv 0.13) | 0.84 [0.77, 1.04] | indistinguishable |
| 2 | 33.262 ms (cv 0.13) | 27.416 ms (cv 0.06) | 0.82 [0.77, 0.90] | Atlas slower |
| 4 | 19.866 ms (cv 0.06) | 14.450 ms (cv 0.06) | 0.73 [0.69, 0.77] | Atlas slower |
| 8 | 10.902 ms (cv 0.07) | 8.172 ms (cv 0.08) | 0.75 [0.70, 0.80] | Atlas slower |
| 16 | 6.794 ms (cv 0.09) | 4.701 ms (cv 0.06) | 0.69 [0.62, 0.71] | Atlas slower |

**tbb** `distribution=heavy_tail;grain=auto;schedule=static` vs **atlas** `distribution=heavy_tail;grain=auto;schedule=static`

| threads | atlas | tbb | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 54.160 ms (cv 0.04) | 51.291 ms (cv 0.08) | 0.95 [0.84, 0.98] | Atlas slower |
| 2 | 32.447 ms (cv 0.14) | 38.742 ms (cv 0.08) | 1.19 [1.13, 1.36] | Atlas faster |
| 4 | 21.017 ms (cv 0.10) | 23.277 ms (cv 0.11) | 1.11 [0.94, 1.24] | indistinguishable |
| 8 | 11.547 ms (cv 0.05) | 20.464 ms (cv 0.06) | 1.77 [1.60, 1.80] | Atlas faster |
| 16 | 6.988 ms (cv 0.06) | 7.015 ms (cv 0.15) | 1.00 [0.88, 1.10] | indistinguishable |

### reduce_sum (size = medium)

**eigen** `default` vs **atlas** `schedule=static`

| threads | atlas | eigen | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 5.736 ms (cv 0.03) | 1.860 ms (cv 0.08) | 0.32 [0.31, 0.33] | Atlas slower |
| 2 | 2.761 ms (cv 0.03) | 1.860 ms (cv 0.08) | 0.67 [0.64, 0.69] | Atlas slower |
| 4 | 1.335 ms (cv 0.09) | 1.860 ms (cv 0.08) | 1.39 [1.32, 1.44] | Atlas faster |
| 8 | 718.6 µs (cv 0.14) | 1.860 ms (cv 0.08) | 2.59 [2.27, 2.80] | Atlas faster |
| 16 | 741.0 µs (cv 0.14) | 1.860 ms (cv 0.08) | 2.51 [2.31, 2.76] | Atlas faster |

**openmp** `default` vs **atlas** `schedule=static`

| threads | atlas | openmp | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 5.736 ms (cv 0.03) | 9.831 ms (cv 0.10) | 1.71 [1.59, 1.85] | Atlas faster |
| 2 | 2.761 ms (cv 0.03) | 5.047 ms (cv 0.06) | 1.83 [1.75, 1.87] | Atlas faster |
| 4 | 1.335 ms (cv 0.09) | 2.852 ms (cv 0.15) | 2.14 [1.84, 2.34] | Atlas faster |
| 8 | 718.6 µs (cv 0.14) | 1.308 ms (cv 0.23) | 1.82 [1.58, 2.03] | Atlas faster |
| 16 | 741.0 µs (cv 0.14) | 995.4 µs (cv 0.12) | 1.34 [1.17, 1.56] | Atlas faster |

**std** `default` vs **atlas** `schedule=static`

| threads | atlas | std | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 5.736 ms (cv 0.03) | 5.646 ms (cv 0.02) | 0.98 [0.96, 1.00] | Atlas slower |
| 2 | 2.761 ms (cv 0.03) | 5.646 ms (cv 0.02) | 2.04 [1.98, 2.08] | Atlas faster |
| 4 | 1.335 ms (cv 0.09) | 5.646 ms (cv 0.02) | 4.23 [4.01, 4.35] | Atlas faster |
| 8 | 718.6 µs (cv 0.14) | 5.646 ms (cv 0.02) | 7.86 [6.94, 8.47] | Atlas faster |
| 16 | 741.0 µs (cv 0.14) | 5.646 ms (cv 0.02) | 7.62 [7.16, 8.35] | Atlas faster |

**tbb** `default` vs **atlas** `schedule=static`

| threads | atlas | tbb | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 5.736 ms (cv 0.03) | 7.076 ms (cv 0.17) | 1.23 [0.99, 1.38] | indistinguishable |
| 2 | 2.761 ms (cv 0.03) | 3.411 ms (cv 0.14) | 1.24 [1.08, 1.36] | Atlas faster |
| 4 | 1.335 ms (cv 0.09) | 1.669 ms (cv 0.09) | 1.25 [1.18, 1.40] | Atlas faster |
| 8 | 718.6 µs (cv 0.14) | 899.5 µs (cv 0.07) | 1.25 [1.11, 1.36] | Atlas faster |
| 16 | 741.0 µs (cv 0.14) | 628.3 µs (cv 0.12) | 0.85 [0.79, 0.96] | Atlas slower |

### spmv (size = medium)

**eigen** `default` vs **atlas** `default`

| threads | atlas | eigen | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 9.623 ms (cv 0.24) | 3.102 ms (cv 0.03) | 0.32 [0.27, 0.36] | Atlas slower |
| 2 | 8.124 ms (cv 0.10) | 3.102 ms (cv 0.03) | 0.38 [0.37, 0.39] | Atlas slower |
| 4 | 4.391 ms (cv 0.06) | 3.102 ms (cv 0.03) | 0.71 [0.68, 0.75] | Atlas slower |
| 8 | 3.333 ms (cv 0.08) | 3.102 ms (cv 0.03) | 0.93 [0.89, 1.00] | indistinguishable |
| 16 | 4.178 ms (cv 0.05) | 3.102 ms (cv 0.03) | 0.74 [0.70, 0.77] | Atlas slower |

**openmp** `default` vs **atlas** `default`

| threads | atlas | openmp | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 9.623 ms (cv 0.24) | 13.861 ms (cv 0.09) | 1.44 [1.20, 1.65] | Atlas faster |
| 2 | 8.124 ms (cv 0.10) | 7.179 ms (cv 0.12) | 0.88 [0.83, 0.97] | Atlas slower |
| 4 | 4.391 ms (cv 0.06) | 4.071 ms (cv 0.08) | 0.93 [0.89, 1.01] | indistinguishable |
| 8 | 3.333 ms (cv 0.08) | 4.506 ms (cv 0.09) | 1.35 [1.28, 1.48] | Atlas faster |
| 16 | 4.178 ms (cv 0.05) | 4.512 ms (cv 0.11) | 1.08 [0.98, 1.15] | indistinguishable |

**std** `default` vs **atlas** `default`

| threads | atlas | std | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 9.623 ms (cv 0.24) | 8.965 ms (cv 0.14) | 0.93 [0.75, 1.07] | indistinguishable |
| 2 | 8.124 ms (cv 0.10) | 8.965 ms (cv 0.14) | 1.10 [0.97, 1.15] | indistinguishable |
| 4 | 4.391 ms (cv 0.06) | 8.965 ms (cv 0.14) | 2.04 [1.83, 2.19] | Atlas faster |
| 8 | 3.333 ms (cv 0.08) | 8.965 ms (cv 0.14) | 2.69 [2.37, 2.89] | Atlas faster |
| 16 | 4.178 ms (cv 0.05) | 8.965 ms (cv 0.14) | 2.15 [1.91, 2.28] | Atlas faster |

**tbb** `default` vs **atlas** `default`

| threads | atlas | tbb | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 9.623 ms (cv 0.24) | 10.711 ms (cv 0.22) | 1.11 [0.87, 1.35] | indistinguishable |
| 2 | 8.124 ms (cv 0.10) | 4.403 ms (cv 0.10) | 0.54 [0.48, 0.57] | Atlas slower |
| 4 | 4.391 ms (cv 0.06) | 2.850 ms (cv 0.13) | 0.65 [0.62, 0.71] | Atlas slower |
| 8 | 3.333 ms (cv 0.08) | 3.163 ms (cv 0.09) | 0.95 [0.91, 1.03] | indistinguishable |
| 16 | 4.178 ms (cv 0.05) | 3.380 ms (cv 0.03) | 0.81 [0.77, 0.84] | Atlas slower |

### task_overhead (size = medium)

**openmp** `default` vs **atlas** `default`

| threads | atlas | openmp | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 58.405 ms (cv 0.18) | 5.388 ms (cv 0.24) | 0.09 [0.06, 0.11] | Atlas slower |
| 2 | 107.763 ms (cv 0.15) | 53.819 ms (cv 0.13) | 0.50 [0.43, 0.56] | Atlas slower |
| 4 | 122.466 ms (cv 0.06) | 241.764 ms (cv 0.03) | 1.97 [1.94, 2.06] | Atlas faster |
| 8 | 137.785 ms (cv 0.07) | 611.430 ms (cv 0.02) | 4.44 [4.31, 4.64] | Atlas faster |
| 16 | 154.143 ms (cv 0.09) | 761.595 ms (cv 0.01) | 4.94 [4.73, 5.07] | Atlas faster |

**tbb** `default` vs **atlas** `default`

| threads | atlas | tbb | ratio [95% CI] | verdict |
|---|---|---|---|---|
| 1 | 58.405 ms (cv 0.18) | 19.412 ms (cv 0.17) | 0.33 [0.29, 0.41] | Atlas slower |
| 2 | 107.763 ms (cv 0.15) | 20.103 ms (cv 0.12) | 0.19 [0.17, 0.22] | Atlas slower |
| 4 | 122.466 ms (cv 0.06) | 21.965 ms (cv 0.13) | 0.18 [0.16, 0.19] | Atlas slower |
| 8 | 137.785 ms (cv 0.07) | 23.070 ms (cv 0.06) | 0.17 [0.16, 0.18] | Atlas slower |
| 16 | 154.143 ms (cv 0.09) | 24.249 ms (cv 0.06) | 0.16 [0.15, 0.17] | Atlas slower |

## Summary of what the data supports

Each line is generated from a verdict above; ranges give the ratio (other/Atlas) across the thread counts that share that verdict. Nothing outside this list is claimed.

- axpy [medium]: Atlas took less time than eigen`default` (vs atlas `default`) at threads = 2, 4, 8, 16; ratio 1.44–1.72.
- axpy [medium]: Atlas and eigen`default` (vs atlas `default`) were indistinguishable at threads = 1; ratio 1.02–1.02.
- axpy [medium]: Atlas took less time than openmp`default` (vs atlas `default`) at threads = 1, 2, 4, 8, 16; ratio 1.14–1.52.
- axpy [medium]: Atlas took less time than std`default` (vs atlas `default`) at threads = 1, 2, 4, 8, 16; ratio 1.08–1.81.
- axpy [medium]: Atlas took less time than tbb`default` (vs atlas `default`) at threads = 2, 4; ratio 1.22–1.27.
- axpy [medium]: Atlas took more time than tbb`default` (vs atlas `default`) at threads = 16; ratio 0.93–0.93.
- axpy [medium]: Atlas and tbb`default` (vs atlas `default`) were indistinguishable at threads = 1, 8; ratio 1.01–1.02.
- cg [medium]: Atlas took less time than eigen`default` (vs atlas `default`) at threads = 4, 8, 16; ratio 1.27–1.45.
- cg [medium]: Atlas took more time than eigen`default` (vs atlas `default`) at threads = 1, 2; ratio 0.61–0.84.
- fork_join [medium]: Atlas took less time than openmp`schedule=static` (vs atlas `schedule=static`) at threads = 1, 2, 4, 8, 16; ratio 3.90–11.86.
- fork_join [medium]: Atlas took more time than tbb`schedule=auto` (vs atlas `schedule=static`) at threads = 1, 2, 4, 8, 16; ratio 0.20–0.57.
- gemm [medium]: Atlas took more time than blas`default` (vs atlas `default`) at threads = 1, 2, 4, 8, 16; ratio 0.18–0.31.
- gemm [medium]: Atlas took less time than eigen`default` (vs atlas `default`) at threads = 16; ratio 2.05–2.05.
- gemm [medium]: Atlas took more time than eigen`default` (vs atlas `default`) at threads = 1, 2, 4, 8; ratio 0.22–0.30.
- gemm [medium]: Atlas took less time than naive`default` (vs atlas `default`) at threads = 1, 2, 4, 8, 16; ratio 4.52–30.29.
- gemm [medium]: Atlas took more time than openmp`default` (vs atlas `default`) at threads = 8, 16; ratio 0.81–0.91.
- gemm [medium]: Atlas and openmp`default` (vs atlas `default`) were indistinguishable at threads = 1, 2, 4; ratio 0.93–1.06.
- irregular_loop [medium]: Atlas took less time than openmp`distribution=heavy_tail;grain=64;schedule=dynamic` (vs atlas `distribution=heavy_tail;grain=64;schedule=dynamic`) at threads = 2, 16; ratio 1.13–1.17.
- irregular_loop [medium]: Atlas and openmp`distribution=heavy_tail;grain=64;schedule=dynamic` (vs atlas `distribution=heavy_tail;grain=64;schedule=dynamic`) were indistinguishable at threads = 1, 4, 8; ratio 0.97–1.03.
- irregular_loop [medium]: Atlas took less time than openmp`distribution=heavy_tail;grain=64;schedule=guided` (vs atlas `distribution=heavy_tail;grain=64;schedule=guided`) at threads = 1, 2, 4, 8, 16; ratio 1.13–1.27.
- irregular_loop [medium]: Atlas took less time than openmp`distribution=heavy_tail;grain=auto;schedule=static` (vs atlas `distribution=heavy_tail;grain=auto;schedule=static`) at threads = 2, 16; ratio 1.23–1.27.
- irregular_loop [medium]: Atlas and openmp`distribution=heavy_tail;grain=auto;schedule=static` (vs atlas `distribution=heavy_tail;grain=auto;schedule=static`) were indistinguishable at threads = 1, 4, 8; ratio 1.03–1.08.
- irregular_loop [medium]: Atlas took less time than std`distribution=heavy_tail` (vs atlas `distribution=heavy_tail;grain=auto;schedule=static`) at threads = 2, 4, 8, 16; ratio 1.67–7.75.
- irregular_loop [medium]: Atlas and std`distribution=heavy_tail` (vs atlas `distribution=heavy_tail;grain=auto;schedule=static`) were indistinguishable at threads = 1; ratio 1.00–1.00.
- irregular_loop [medium]: Atlas took more time than tbb`distribution=heavy_tail;grain=64;schedule=simple` (vs atlas `distribution=heavy_tail;grain=64;schedule=recursive`) at threads = 1, 2, 4, 8, 16; ratio 0.72–0.81.
- irregular_loop [medium]: Atlas took more time than tbb`distribution=heavy_tail;grain=auto;schedule=auto` (vs atlas `distribution=heavy_tail;grain=auto;schedule=recursive`) at threads = 2, 4, 8, 16; ratio 0.69–0.82.
- irregular_loop [medium]: Atlas and tbb`distribution=heavy_tail;grain=auto;schedule=auto` (vs atlas `distribution=heavy_tail;grain=auto;schedule=recursive`) were indistinguishable at threads = 1; ratio 0.84–0.84.
- irregular_loop [medium]: Atlas took less time than tbb`distribution=heavy_tail;grain=auto;schedule=static` (vs atlas `distribution=heavy_tail;grain=auto;schedule=static`) at threads = 2, 8; ratio 1.19–1.77.
- irregular_loop [medium]: Atlas took more time than tbb`distribution=heavy_tail;grain=auto;schedule=static` (vs atlas `distribution=heavy_tail;grain=auto;schedule=static`) at threads = 1; ratio 0.95–0.95.
- irregular_loop [medium]: Atlas and tbb`distribution=heavy_tail;grain=auto;schedule=static` (vs atlas `distribution=heavy_tail;grain=auto;schedule=static`) were indistinguishable at threads = 4, 16; ratio 1.00–1.11.
- reduce_sum [medium]: Atlas took less time than eigen`default` (vs atlas `schedule=static`) at threads = 4, 8, 16; ratio 1.39–2.59.
- reduce_sum [medium]: Atlas took more time than eigen`default` (vs atlas `schedule=static`) at threads = 1, 2; ratio 0.32–0.67.
- reduce_sum [medium]: Atlas took less time than openmp`default` (vs atlas `schedule=static`) at threads = 1, 2, 4, 8, 16; ratio 1.34–2.14.
- reduce_sum [medium]: Atlas took less time than std`default` (vs atlas `schedule=static`) at threads = 2, 4, 8, 16; ratio 2.04–7.86.
- reduce_sum [medium]: Atlas took more time than std`default` (vs atlas `schedule=static`) at threads = 1; ratio 0.98–0.98.
- reduce_sum [medium]: Atlas took less time than tbb`default` (vs atlas `schedule=static`) at threads = 2, 4, 8; ratio 1.24–1.25.
- reduce_sum [medium]: Atlas took more time than tbb`default` (vs atlas `schedule=static`) at threads = 16; ratio 0.85–0.85.
- reduce_sum [medium]: Atlas and tbb`default` (vs atlas `schedule=static`) were indistinguishable at threads = 1; ratio 1.23–1.23.
- spmv [medium]: Atlas took more time than eigen`default` (vs atlas `default`) at threads = 1, 2, 4, 16; ratio 0.32–0.74.
- spmv [medium]: Atlas and eigen`default` (vs atlas `default`) were indistinguishable at threads = 8; ratio 0.93–0.93.
- spmv [medium]: Atlas took less time than openmp`default` (vs atlas `default`) at threads = 1, 8; ratio 1.35–1.44.
- spmv [medium]: Atlas took more time than openmp`default` (vs atlas `default`) at threads = 2; ratio 0.88–0.88.
- spmv [medium]: Atlas and openmp`default` (vs atlas `default`) were indistinguishable at threads = 4, 16; ratio 0.93–1.08.
- spmv [medium]: Atlas took less time than std`default` (vs atlas `default`) at threads = 4, 8, 16; ratio 2.04–2.69.
- spmv [medium]: Atlas and std`default` (vs atlas `default`) were indistinguishable at threads = 1, 2; ratio 0.93–1.10.
- spmv [medium]: Atlas took more time than tbb`default` (vs atlas `default`) at threads = 2, 4, 16; ratio 0.54–0.81.
- spmv [medium]: Atlas and tbb`default` (vs atlas `default`) were indistinguishable at threads = 1, 8; ratio 0.95–1.11.
- task_overhead [medium]: Atlas took less time than openmp`default` (vs atlas `default`) at threads = 4, 8, 16; ratio 1.97–4.94.
- task_overhead [medium]: Atlas took more time than openmp`default` (vs atlas `default`) at threads = 1, 2; ratio 0.09–0.50.
- task_overhead [medium]: Atlas took more time than tbb`default` (vs atlas `default`) at threads = 1, 2, 4, 8, 16; ratio 0.16–0.33.

## Method

- Inputs are generated deterministically and shared by all implementations; every implementation's output is checked against an independent reference before its timing is used.
- `threads = p` is p threads of execution including the calling thread for every runtime (Atlas pool of p, `num_threads(p)`, `global_control(max_allowed_parallelism, p)`, `openblas_set_num_threads(p)`).
- Timed regions contain only the operation: data generation, library initialization, compilation and verification are outside them, and warm-up runs absorb thread start-up. Compile time is recorded separately in `environment.json`.
- Implementations without a thread control (`std` sequential loops, Eigen's vector kernels) have one measurement that is repeated in every thread row, so those rows compare Atlas at p threads with a sequential baseline.
- Hand-written loops parallelized with OpenMP/oneTBB are labelled as such in each benchmark's description; only Eigen's, oneTBB's `parallel_*` and OpenBLAS's routines are the libraries' own algorithms.

## Limitations

- One machine, one compiler, one OS state. Laptop CPUs boost and throttle; coefficients of variation are shown per cell. No CPU pinning or frequency control was applied.
- Atlas, Eigen and the hand-written loops were compiled by the same compiler with the same flags; OpenBLAS and (if prebuilt) other libraries use their own optimized kernels, as a user would get them.
- The pairings of Atlas variants with external variants are a judgement (see `PAIRINGS` in this script); other pairings could change conclusions for `irregular_loop`.
- Results at one input size do not extrapolate to other sizes or to irregular sparse matrices.

