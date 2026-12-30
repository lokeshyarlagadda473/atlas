19400 runs: thread counts 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 10 repetitions at each, so 160 runs per cell (10 for the serial loop).

### Overview

A case is one operation on one data set of one size.

| Method | Cases with the same bits in every run | Cases with the same bits in every run at a fixed thread count |
|---|---|---|
| serial `plain loop`, left to right | 20 of 20 | 20 of 20 |
| Atlas `parallel_reduce`, default partitions | 20 of 20 | 20 of 20 |
| OpenMP `reduction(+)`, static | 4 of 20 | 4 of 20 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 4 of 20 | 4 of 20 |
| oneTBB `parallel_reduce`, auto_partitioner | 4 of 20 | 4 of 20 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 20 of 20 | 20 of 20 |
| NumPy `np.sum`, single-threaded | 10 of 10 | 10 of 10 |
| NumPy `np.dot`, BLAS | 6 of 10 | 10 of 10 |

### Different results: sum, n = 1,000,000

Number of different bit patterns over all runs / the most at any one thread count. `1 / 1` is reproducible.

| Method | uniform_positive | uniform_signed | wide_range | cancellation | small_integers |
|---|---|---|---|---|---|
| serial `plain loop`, left to right | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| Atlas `parallel_reduce`, default partitions | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| OpenMP `reduction(+)`, static | 29 / 3 | 34 / 4 | 36 / 4 | 67 / 7 | 1 / 1 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 83 / 10 | 111 / 10 | 121 / 10 | 149 / 10 | 1 / 1 |
| oneTBB `parallel_reduce`, auto_partitioner | 64 / 10 | 86 / 10 | 103 / 10 | 138 / 10 | 1 / 1 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| NumPy `np.sum`, single-threaded | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |

### Different results: dot, n = 1,000,000

Number of different bit patterns over all runs / the most at any one thread count. `1 / 1` is reproducible.

| Method | uniform_positive | uniform_signed | wide_range | cancellation | small_integers |
|---|---|---|---|---|---|
| serial `plain loop`, left to right | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| Atlas `parallel_reduce`, default partitions | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| OpenMP `reduction(+)`, static | 30 / 3 | 62 / 7 | 65 / 10 | 82 / 8 | 1 / 1 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 100 / 10 | 148 / 10 | 135 / 10 | 151 / 10 | 1 / 1 |
| oneTBB `parallel_reduce`, auto_partitioner | 95 / 10 | 114 / 10 | 135 / 10 | 146 / 10 | 1 / 1 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| NumPy `np.dot`, BLAS | 7 / 1 | 15 / 1 | 15 / 1 | 16 / 1 | 1 / 1 |

### Different results: sum, n = 10,000

Number of different bit patterns over all runs / the most at any one thread count. `1 / 1` is reproducible.

| Method | uniform_positive | uniform_signed | wide_range | cancellation | small_integers |
|---|---|---|---|---|---|
| serial `plain loop`, left to right | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| Atlas `parallel_reduce`, default partitions | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| OpenMP `reduction(+)`, static | 9 / 3 | 14 / 3 | 28 / 4 | 39 / 5 | 1 / 1 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 4 / 3 | 5 / 4 | 6 / 5 | 5 / 4 | 1 / 1 |
| oneTBB `parallel_reduce`, auto_partitioner | 12 / 7 | 21 / 9 | 39 / 10 | 48 / 10 | 1 / 1 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| NumPy `np.sum`, single-threaded | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |

### Different results: dot, n = 10,000

Number of different bit patterns over all runs / the most at any one thread count. `1 / 1` is reproducible.

| Method | uniform_positive | uniform_signed | wide_range | cancellation | small_integers |
|---|---|---|---|---|---|
| serial `plain loop`, left to right | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| Atlas `parallel_reduce`, default partitions | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| OpenMP `reduction(+)`, static | 10 / 3 | 14 / 3 | 9 / 3 | 61 / 9 | 1 / 1 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 4 / 3 | 6 / 5 | 5 / 4 | 7 / 5 | 1 / 1 |
| oneTBB `parallel_reduce`, auto_partitioner | 12 / 7 | 15 / 7 | 12 / 7 | 108 / 10 | 1 / 1 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |
| NumPy `np.dot`, BLAS | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |

### Relative error: sum, n = 1,000,000

Smallest to largest error over all runs, against the correctly rounded exact result.

| Method | uniform_positive | uniform_signed | wide_range | cancellation | small_integers |
|---|---|---|---|---|---|
| serial `plain loop`, left to right | 3.1e-14 | 5.2e-14 | 3.4e-14 | 2.2e-01 | 0 |
| Atlas `parallel_reduce`, default partitions | 1.2e-16 | 9.7e-16 | 2.0e-15 | 3.7e-04 | 0 |
| OpenMP `reduction(+)`, static | 0 to 3.1e-14 | 0 to 5.2e-14 | 0 to 3.6e-14 | 3.0e-03 to 3.2e-01 | 0 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 1.2e-16 to 3.5e-14 | 1.9e-16 to 7.8e-14 | 2.7e-16 to 3.4e-14 | 3.9e-04 to 3.9e-01 | 0 |
| oneTBB `parallel_reduce`, auto_partitioner | 0 to 3.1e-14 | 1.9e-16 to 5.2e-14 | 1.4e-16 to 3.4e-14 | 1.1e-03 to 2.2e-01 | 0 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 0 | 9.7e-16 | 2.7e-15 | 6.4e-04 | 0 |
| NumPy `np.sum`, single-threaded | 1.2e-16 | 1.2e-15 | 0 | 1.4e-05 | 0 |

### Relative error: dot, n = 1,000,000

Smallest to largest error over all runs, against the correctly rounded exact result.

| Method | uniform_positive | uniform_signed | wide_range | cancellation | small_integers |
|---|---|---|---|---|---|
| serial `plain loop`, left to right | 1.0e-14 | 2.4e-14 | 9.2e-14 | 2.3e-01 | 0 |
| Atlas `parallel_reduce`, default partitions | 2.3e-16 | 4.7e-14 | 2.1e-15 | 9.7e-04 | 0 |
| OpenMP `reduction(+)`, static | 1.2e-16 to 2.5e-14 | 6.8e-15 to 1.5e-13 | 1.4e-14 to 1.2e-13 | 2.3e-02 to 3.0e-01 | 0 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 0 to 3.4e-14 | 0 to 4.5e-13 | 1.2e-15 to 2.5e-13 | 9.6e-03 to 3.4e-01 | 0 |
| oneTBB `parallel_reduce`, auto_partitioner | 0 to 2.8e-14 | 5.1e-15 to 2.3e-13 | 3.8e-16 to 1.3e-13 | 5.2e-03 to 2.3e-01 | 0 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 1.2e-16 | 3.1e-14 | 3.5e-15 | 8.9e-04 | 0 |
| NumPy `np.dot`, BLAS | 0 to 1.3e-15 | 1.7e-15 to 6.0e-14 | 1.3e-15 to 5.0e-14 | 3.1e-04 to 8.1e-03 | 0 |

### Relative error: sum, n = 10,000

Smallest to largest error over all runs, against the correctly rounded exact result.

| Method | uniform_positive | uniform_signed | wide_range | cancellation | small_integers |
|---|---|---|---|---|---|
| serial `plain loop`, left to right | 1.1e-15 | 1.7e-15 | 3.0e-15 | 2.8e-03 | 0 |
| Atlas `parallel_reduce`, default partitions | 5.4e-16 | 1.9e-16 | 0 | 9.0e-04 | 0 |
| OpenMP `reduction(+)`, static | 0 to 1.3e-15 | 0 to 1.9e-15 | 0 to 5.1e-15 | 3.0e-05 to 2.8e-03 | 0 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 5.4e-16 to 1.8e-15 | 3.8e-16 to 1.7e-15 | 1.7e-15 to 4.3e-15 | 1.9e-03 to 2.9e-03 | 0 |
| oneTBB `parallel_reduce`, auto_partitioner | 0 to 1.3e-15 | 0 to 2.5e-15 | 0 to 4.3e-15 | 1.5e-05 to 2.8e-03 | 0 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 0 | 1.1e-15 | 2.8e-15 | 9.9e-04 | 0 |
| NumPy `np.sum`, single-threaded | 1.8e-16 | 0 | 1.4e-16 | 2.0e-04 | 0 |

### Relative error: dot, n = 10,000

Smallest to largest error over all runs, against the correctly rounded exact result.

| Method | uniform_positive | uniform_signed | wide_range | cancellation | small_integers |
|---|---|---|---|---|---|
| serial `plain loop`, left to right | 3.6e-16 | 5.0e-16 | 4.1e-15 | 6.0e-05 | 0 |
| Atlas `parallel_reduce`, default partitions | 1.1e-15 | 2.7e-15 | 5.9e-16 | 3.0e-03 | 0 |
| OpenMP `reduction(+)`, static | 0 to 1.5e-15 | 0 to 2.3e-15 | 0 to 4.1e-15 | 6.0e-05 to 6.9e-03 | 0 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 3.6e-16 to 2.0e-15 | 5.0e-16 to 3.0e-15 | 3.9e-16 to 4.1e-15 | 6.0e-05 to 3.0e-03 | 0 |
| oneTBB `parallel_reduce`, auto_partitioner | 0 to 1.5e-15 | 0 to 2.5e-15 | 0 to 4.1e-15 | 6.0e-05 to 8.0e-03 | 0 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 1.5e-15 | 1.7e-16 | 1.2e-15 | 5.7e-03 | 0 |
| NumPy `np.dot`, BLAS | 0 | 3.3e-16 | 2.0e-16 | 1.5e-03 | 0 |

### Exact references

The condition number is the sum of the absolute terms divided by the absolute exact result. A large value means heavy cancellation.

| Data set | n | Operation | Exact result, correctly rounded | Condition number |
|---|---|---|---|---|
| uniform_positive | 10,000 | sum | `0x1.39b0a30703aadp+12` | 1.0e+00 |
| uniform_positive | 10,000 | dot | `0x1.37d4a26256d05p+11` | 1.0e+00 |
| uniform_signed | 10,000 | sum | `-0x1.28e4a1ac5642cp+7` | 3.4e+01 |
| uniform_signed | 10,000 | dot | `-0x1.54a9410817b21p+5` | 5.9e+01 |
| wide_range | 10,000 | sum | `-0x1.8ffc6105a211ap+27` | 3.3e+01 |
| wide_range | 10,000 | dot | `-0x1.205e09c4b9ce1p+51` | 1.9e+00 |
| cancellation | 10,000 | sum | `0x1.00630298a85eap-10` | 3.9e+13 |
| cancellation | 10,000 | dot | `0x1.fd7ca90a1a8c6p-11` | 4.0e+13 |
| small_integers | 10,000 | sum | `-0x1.b18a000000000p+15` | 9.0e+01 |
| small_integers | 10,000 | dot | `-0x1.91ca660000000p+24` | 9.4e+01 |
| uniform_positive | 1,000,000 | sum | `0x1.e8b6ae0da9841p+18` | 1.0e+00 |
| uniform_positive | 1,000,000 | dot | `0x1.e8a1bd5b03bd3p+17` | 1.0e+00 |
| uniform_signed | 1,000,000 | sum | `-0x1.267f00c44d4a5p+9` | 8.5e+02 |
| uniform_signed | 1,000,000 | dot | `0x1.0bbf1a0302bb8p+5` | 7.5e+03 |
| wide_range | 1,000,000 | sum | `-0x1.a4428e10ebc10p+31` | 1.9e+02 |
| wide_range | 1,000,000 | dot | `-0x1.28262a8116d42p+50` | 3.5e+02 |
| cancellation | 1,000,000 | sum | `0x1.996b8152dea88p-4` | 4.3e+13 |
| cancellation | 1,000,000 | dot | `0x1.9932de0b40c85p-4` | 4.3e+13 |
| small_integers | 1,000,000 | sum | `0x1.6c19800000000p+17` | 2.7e+03 |
| small_integers | 1,000,000 | dot | `-0x1.029d18d000000p+28` | 9.2e+02 |

### Environment

| Item | Value |
|---|---|
| Date (UTC) | 2026-12-30 04:37 |
| CPU | 11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz, 16 hardware threads |
| Operating system | Windows 10.0.26300 AMD64 |
| Compiler | GCC 14.2.0 |
| Compiler flags | `-O3 -DNDEBUG`, ATLAS_MARCH_NATIVE=OFF |
| Atlas | 0.2.0, commit `39dbb3902a7bb9d8dce65fe9bb3504ea6f020011` |
| OpenMP | `_OPENMP` = 201511, runtime supplied by the compiler |
| oneTBB | 2023.2.0 (runtime interface 12200) |
| Python and NumPy | Python 3.14.0, NumPy 2.3.5 |
| BLAS behind `np.dot` | scipy-openblas 0.3.30, CPU kernel SkylakeX |
| BLAS threads set by | one process per thread count, with OPENBLAS_NUM_THREADS, OMP_NUM_THREADS, MKL_NUM_THREADS, BLIS_NUM_THREADS, VECLIB_MAXIMUM_THREADS set |
| BLAS threads reported (requested: reported) | 1: 1, 2: 2, 3: 3, 4: 4, 5: 5, 6: 6, 7: 7, 8: 8, 9: 9, 10: 10, 11: 11, 12: 12, 13: 13, 14: 14, 15: 15, 16: 16 |

### Threads that took part

The most threads seen working on one sum in 10 extra sums at each requested thread count. These sums are not in the raw file.

| Method | n | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Atlas `parallel_reduce`, default partitions | 10,000 | 1 | 2 | 3 | 4 | 4 | 6 | 5 | 6 | 6 | 7 | 6 | 8 | 7 | 9 | 10 | 9 |
| OpenMP `reduction(+)`, static | 10,000 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 10,000 | 1 | 2 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 |
| oneTBB `parallel_reduce`, auto_partitioner | 10,000 | 1 | 2 | 3 | 4 | 4 | 5 | 6 | 5 | 4 | 6 | 5 | 5 | 6 | 6 | 8 | 5 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 10,000 | 1 | 2 | 3 | 3 | 3 | 4 | 4 | 4 | 4 | 4 | 4 | 4 | 4 | 4 | 4 | 4 |
| Atlas `parallel_reduce`, default partitions | 1,000,000 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 15 |
| OpenMP `reduction(+)`, static | 1,000,000 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
| OpenMP `reduction(+)`, dynamic chunk=4096 | 1,000,000 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
| oneTBB `parallel_reduce`, auto_partitioner | 1,000,000 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
| oneTBB `parallel_deterministic_reduce`, simple_partitioner grain=4096 | 1,000,000 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 |
