# AtlasBench report: default-suite

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-23T01:10:41Z |
| Atlas | 0.1.0 (commit unknown, Release) |
| Compiler | gcc 14.2.0 |
| Sanitizer | none |
| OS / arch | windows / x86_64 |
| CPU | 11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz |
| Logical cores | 16 |
| Memory | 15.7 GiB |
| CPU features | sse2, sse3, sse4.1, sse4.2, popcnt, avx, fma, avx2, bmi1, bmi2, avx512f |
| Warm-up / repetitions | 2 / 10 |

## Results

Median of the measured repetitions; CV = stddev / mean (values above ~0.05 indicate a noisy measurement). Speedup is relative to the smallest measured thread count of the same configuration.

### `baseline.bfs_sequential`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | seq | sequential | – | 14.280 ms | 13.430 ms–15.531 ms | 0.076 | 533.18 Medge/s | – | yes |

### `baseline.buffer_new`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | seq | sequential | – | 26.490 ms | 19.233 ms–32.740 ms | 0.225 | 3.78 Macquire/s | – | yes |

### `baseline.gemm_reference`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 384 | seq | sequential | – | 89.661 ms | 72.684 ms–101.012 ms | 0.125 | 1.26 Gflop/s | – | yes |

### `baseline.reduce_sequential`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 4194304 | seq | sequential | – | 6.011 ms | 5.849 ms–6.160 ms | 0.022 | 697.78 Melement/s | – | yes |

### `graph.bfs`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | schedule=dynamic | 29.071 ms | 20.432 ms–46.785 ms | 0.346 | 261.91 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | schedule=dynamic | 16.672 ms | 14.298 ms–19.660 ms | 0.132 | 456.70 Medge/s | 1.74× | yes |
| medium | 18 | 4 | work_stealing | schedule=dynamic | 13.897 ms | 12.036 ms–14.302 ms | 0.073 | 547.88 Medge/s | 2.09× | yes |
| medium | 18 | 8 | work_stealing | schedule=dynamic | 7.443 ms | 7.082 ms–8.041 ms | 0.071 | 1.02 Gedge/s | 3.91× | yes |
| medium | 18 | 16 | work_stealing | schedule=dynamic | 4.925 ms | 4.367 ms–5.171 ms | 0.069 | 1.55 Gedge/s | 5.90× | yes |
| medium | 18 | 1 | work_stealing | schedule=static | 33.115 ms | 30.910 ms–38.059 ms | 0.092 | 229.92 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | schedule=static | 19.478 ms | 16.546 ms–20.734 ms | 0.102 | 390.90 Medge/s | 1.70× | yes |
| medium | 18 | 4 | work_stealing | schedule=static | 14.753 ms | 13.322 ms–17.205 ms | 0.115 | 516.08 Medge/s | 2.24× | yes |
| medium | 18 | 8 | work_stealing | schedule=static | 9.247 ms | 8.631 ms–10.022 ms | 0.054 | 823.38 Medge/s | 3.58× | yes |
| medium | 18 | 16 | work_stealing | schedule=static | 6.792 ms | 6.582 ms–7.448 ms | 0.065 | 1.12 Gedge/s | 4.88× | yes |

### `graph.bfs_adjacency_list`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | seq | sequential | – | 23.180 ms | 21.484 ms–26.627 ms | 0.105 | 328.47 Medge/s | – | yes |

### `graph.connected_components`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | – | 42.979 ms | 38.338 ms–48.809 ms | 0.125 | 177.15 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | – | 35.270 ms | 31.676 ms–40.729 ms | 0.108 | 215.88 Medge/s | 1.22× | yes |
| medium | 18 | 4 | work_stealing | – | 21.236 ms | 18.448 ms–25.328 ms | 0.140 | 358.53 Medge/s | 2.02× | yes |
| medium | 18 | 8 | work_stealing | – | 17.673 ms | 17.045 ms–20.789 ms | 0.121 | 430.83 Medge/s | 2.43× | yes |
| medium | 18 | 16 | work_stealing | – | 17.533 ms | 15.020 ms–21.146 ms | 0.155 | 434.26 Medge/s | 2.45× | yes |

### `graph.pagerank`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | – | 251.783 ms | 232.704 ms–270.426 ms | 0.065 | 333.11 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | – | 188.654 ms | 182.424 ms–199.507 ms | 0.068 | 444.57 Medge/s | 1.33× | yes |
| medium | 18 | 4 | work_stealing | – | 149.510 ms | 144.139 ms–160.727 ms | 0.052 | 560.97 Medge/s | 1.68× | yes |
| medium | 18 | 8 | work_stealing | – | 118.443 ms | 113.351 ms–127.022 ms | 0.059 | 708.11 Medge/s | 2.13× | yes |
| medium | 18 | 16 | work_stealing | – | 108.394 ms | 103.093 ms–112.829 ms | 0.036 | 773.76 Medge/s | 2.32× | yes |

### `memory.alloc_arena`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 50.840 ms | 45.724 ms–55.449 ms | 0.090 | 29.50 Mallocation/s | – | yes |

### `memory.alloc_new_delete`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 187.511 ms | 174.778 ms–252.022 ms | 0.202 | 8.00 Mallocation/s | – | yes |

### `memory.alloc_pool_locked`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 99.644 ms | 93.361 ms–107.350 ms | 0.060 | 15.05 Mallocation/s | – | yes |

### `memory.alloc_pool_unlocked`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 59.450 ms | 55.595 ms–64.880 ms | 0.097 | 25.23 Mallocation/s | – | yes |

### `memory.buffer_pool`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | seq | sequential | – | 6.682 ms | 4.408 ms–7.497 ms | 0.203 | 14.97 Macquire/s | – | yes |

### `memory.stream_triad`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 8388608 | 1 | work_stealing | – | 12.610 ms | 11.963 ms–14.001 ms | 0.063 | 15.97 Gbyte/s | – | yes |
| medium | 8388608 | 2 | work_stealing | – | 9.277 ms | 8.575 ms–10.290 ms | 0.076 | 21.70 Gbyte/s | 1.36× | yes |
| medium | 8388608 | 4 | work_stealing | – | 9.570 ms | 8.743 ms–10.086 ms | 0.072 | 21.04 Gbyte/s | 1.32× | yes |
| medium | 8388608 | 8 | work_stealing | – | 8.642 ms | 8.496 ms–8.943 ms | 0.023 | 23.30 Gbyte/s | 1.46× | yes |
| medium | 8388608 | 16 | work_stealing | – | 8.744 ms | 8.677 ms–8.955 ms | 0.014 | 23.02 Gbyte/s | 1.44× | yes |

### `numerical.cg`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1048576 | 1 | work_stealing | – | 979.982 ms | 913.488 ms–1.080 s | 0.088 | 1.07 Gflop/s | – | yes |
| medium | 1048576 | 2 | work_stealing | – | 686.015 ms | 644.855 ms–705.586 ms | 0.036 | 1.53 Gflop/s | 1.43× | yes |
| medium | 1048576 | 4 | work_stealing | – | 468.510 ms | 453.104 ms–517.307 ms | 0.078 | 2.24 Gflop/s | 2.09× | yes |
| medium | 1048576 | 8 | work_stealing | – | 384.109 ms | 364.895 ms–405.724 ms | 0.091 | 2.73 Gflop/s | 2.55× | yes |
| medium | 1048576 | 16 | work_stealing | – | 449.797 ms | 422.607 ms–478.156 ms | 0.052 | 2.33 Gflop/s | 2.18× | yes |

### `numerical.gemm`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 384 | 1 | work_stealing | – | 31.355 ms | 27.721 ms–37.489 ms | 0.149 | 3.61 Gflop/s | – | yes |
| medium | 384 | 2 | work_stealing | – | 24.129 ms | 18.300 ms–29.279 ms | 0.185 | 4.69 Gflop/s | 1.30× | yes |
| medium | 384 | 4 | work_stealing | – | 15.382 ms | 12.291 ms–18.217 ms | 0.168 | 7.36 Gflop/s | 2.04× | yes |
| medium | 384 | 8 | work_stealing | – | 8.825 ms | 7.453 ms–10.050 ms | 0.137 | 12.83 Gflop/s | 3.55× | yes |
| medium | 384 | 16 | work_stealing | – | 4.463 ms | 4.372 ms–5.250 ms | 0.091 | 25.38 Gflop/s | 7.03× | yes |

### `numerical.spmv`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1048576 | 1 | work_stealing | – | 11.362 ms | 9.907 ms–12.471 ms | 0.115 | 922.19 Mflop/s | – | yes |
| medium | 1048576 | 2 | work_stealing | – | 7.804 ms | 5.553 ms–8.171 ms | 0.161 | 1.34 Gflop/s | 1.46× | yes |
| medium | 1048576 | 4 | work_stealing | – | 4.237 ms | 3.918 ms–4.625 ms | 0.076 | 2.47 Gflop/s | 2.68× | yes |
| medium | 1048576 | 8 | work_stealing | – | 3.944 ms | 3.734 ms–4.126 ms | 0.047 | 2.66 Gflop/s | 2.88× | yes |
| medium | 1048576 | 16 | work_stealing | – | 3.751 ms | 3.689 ms–3.981 ms | 0.034 | 2.79 Gflop/s | 3.03× | yes |

### `research.irregular_loop`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 129.541 ms | 119.428 ms–143.816 ms | 0.132 | 399.70 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 74.135 ms | 66.971 ms–77.545 ms | 0.063 | 698.41 Mop/s | 1.75× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 34.571 ms | 31.768 ms–36.283 ms | 0.050 | 1.50 Gop/s | 3.75× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 18.119 ms | 17.551 ms–19.702 ms | 0.048 | 2.86 Gop/s | 7.15× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 9.845 ms | 9.629 ms–10.130 ms | 0.023 | 5.26 Gop/s | 13.16× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 137.971 ms | 132.059 ms–149.444 ms | 0.053 | 375.27 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 58.652 ms | 52.306 ms–63.849 ms | 0.088 | 882.79 Mop/s | 2.35× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 39.293 ms | 33.628 ms–44.746 ms | 0.154 | 1.32 Gop/s | 3.51× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 17.392 ms | 16.770 ms–18.454 ms | 0.045 | 2.98 Gop/s | 7.93× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 10.808 ms | 10.583 ms–11.008 ms | 0.017 | 4.79 Gop/s | 12.77× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 78.057 ms | 63.459 ms–119.581 ms | 0.297 | 663.32 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 45.248 ms | 43.436 ms–65.057 ms | 0.199 | 1.14 Gop/s | 1.73× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 30.168 ms | 27.491 ms–38.948 ms | 0.158 | 1.72 Gop/s | 2.59× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 17.687 ms | 16.637 ms–19.445 ms | 0.077 | 2.93 Gop/s | 4.41× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 10.592 ms | 9.869 ms–12.695 ms | 0.116 | 4.89 Gop/s | 7.37× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 173.973 ms | 145.769 ms–184.127 ms | 0.111 | 297.61 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 66.909 ms | 62.560 ms–74.964 ms | 0.085 | 773.84 Mop/s | 2.60× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 41.499 ms | 37.419 ms–43.033 ms | 0.067 | 1.25 Gop/s | 4.19× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 22.407 ms | 20.449 ms–24.464 ms | 0.084 | 2.31 Gop/s | 7.76× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 12.214 ms | 11.363 ms–13.489 ms | 0.086 | 4.24 Gop/s | 14.24× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 151.031 ms | 132.228 ms–179.820 ms | 0.127 | 342.82 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 65.637 ms | 61.294 ms–73.244 ms | 0.066 | 788.84 Mop/s | 2.30× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 35.917 ms | 33.702 ms–39.805 ms | 0.065 | 1.44 Gop/s | 4.21× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 19.953 ms | 18.854 ms–20.384 ms | 0.033 | 2.59 Gop/s | 7.57× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 10.631 ms | 10.329 ms–11.037 ms | 0.031 | 4.87 Gop/s | 14.21× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 130.341 ms | 117.015 ms–136.987 ms | 0.059 | 397.24 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 66.753 ms | 59.064 ms–70.089 ms | 0.091 | 775.64 Mop/s | 1.95× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 35.740 ms | 32.608 ms–36.808 ms | 0.057 | 1.45 Gop/s | 3.65× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 19.219 ms | 18.763 ms–20.254 ms | 0.035 | 2.69 Gop/s | 6.78× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 10.974 ms | 10.481 ms–11.978 ms | 0.066 | 4.72 Gop/s | 11.88× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 74.271 ms | 70.411 ms–80.622 ms | 0.066 | 697.13 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 43.776 ms | 40.526 ms–49.394 ms | 0.183 | 1.18 Gop/s | 1.70× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 30.426 ms | 28.417 ms–31.593 ms | 0.057 | 1.70 Gop/s | 2.44× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 17.464 ms | 16.886 ms–18.973 ms | 0.049 | 2.96 Gop/s | 4.25× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 11.316 ms | 10.203 ms–12.574 ms | 0.083 | 4.58 Gop/s | 6.56× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 156.043 ms | 147.114 ms–171.419 ms | 0.068 | 331.81 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 65.662 ms | 60.414 ms–72.718 ms | 0.079 | 788.54 Mop/s | 2.38× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 38.509 ms | 35.392 ms–40.415 ms | 0.069 | 1.34 Gop/s | 4.05× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 21.303 ms | 20.118 ms–21.755 ms | 0.038 | 2.43 Gop/s | 7.33× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 12.837 ms | 11.669 ms–15.614 ms | 0.122 | 4.03 Gop/s | 12.16× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 174.726 ms | 142.703 ms–181.485 ms | 0.091 | 293.60 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 61.226 ms | 54.524 ms–64.354 ms | 0.076 | 837.87 Mop/s | 2.85× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 33.790 ms | 31.319 ms–34.533 ms | 0.052 | 1.52 Gop/s | 5.17× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 19.084 ms | 18.040 ms–20.176 ms | 0.045 | 2.69 Gop/s | 9.16× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 10.653 ms | 10.080 ms–11.644 ms | 0.067 | 4.82 Gop/s | 16.40× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=guided | 138.019 ms | 120.891 ms–153.003 ms | 0.092 | 371.69 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=guided | 57.135 ms | 52.466 ms–59.614 ms | 0.063 | 897.88 Mop/s | 2.42× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=guided | 31.470 ms | 30.522 ms–33.404 ms | 0.044 | 1.63 Gop/s | 4.39× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=guided | 18.839 ms | 18.066 ms–19.522 ms | 0.036 | 2.72 Gop/s | 7.33× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=guided | 11.551 ms | 11.165 ms–12.727 ms | 0.060 | 4.44 Gop/s | 11.95× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=recursive | 155.751 ms | 90.535 ms–169.831 ms | 0.227 | 329.37 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=recursive | 57.495 ms | 45.482 ms–70.107 ms | 0.197 | 892.25 Mop/s | 2.71× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=recursive | 28.818 ms | 26.445 ms–33.353 ms | 0.133 | 1.78 Gop/s | 5.40× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=recursive | 16.947 ms | 16.338 ms–17.414 ms | 0.033 | 3.03 Gop/s | 9.19× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=recursive | 10.069 ms | 9.527 ms–10.620 ms | 0.045 | 5.09 Gop/s | 15.47× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=static | 110.482 ms | 102.924 ms–119.294 ms | 0.065 | 464.33 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=static | 61.814 ms | 52.492 ms–71.101 ms | 0.127 | 829.91 Mop/s | 1.79× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=static | 35.864 ms | 34.265 ms–40.715 ms | 0.097 | 1.43 Gop/s | 3.08× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=static | 19.898 ms | 19.272 ms–20.377 ms | 0.024 | 2.58 Gop/s | 5.55× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=static | 14.823 ms | 13.350 ms–16.676 ms | 0.094 | 3.46 Gop/s | 7.45× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 147.088 ms | 122.394 ms–181.567 ms | 0.167 | 348.77 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 64.062 ms | 56.269 ms–69.492 ms | 0.096 | 800.79 Mop/s | 2.30× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 36.400 ms | 34.610 ms–37.882 ms | 0.049 | 1.41 Gop/s | 4.04× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 20.645 ms | 20.054 ms–21.926 ms | 0.043 | 2.48 Gop/s | 7.12× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 12.826 ms | 12.395 ms–13.869 ms | 0.042 | 4.00 Gop/s | 11.47× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=guided | 128.218 ms | 119.419 ms–145.889 ms | 0.080 | 400.10 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=guided | 61.942 ms | 59.113 ms–69.782 ms | 0.077 | 828.19 Mop/s | 2.07× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=guided | 37.812 ms | 34.098 ms–39.131 ms | 0.056 | 1.36 Gop/s | 3.39× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=guided | 20.671 ms | 20.406 ms–21.356 ms | 0.034 | 2.48 Gop/s | 6.20× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=guided | 12.490 ms | 12.034 ms–13.882 ms | 0.073 | 4.11 Gop/s | 10.27× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 98.970 ms | 87.937 ms–145.834 ms | 0.217 | 518.34 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 44.444 ms | 41.781 ms–49.886 ms | 0.105 | 1.15 Gop/s | 2.23× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 31.193 ms | 30.390 ms–31.885 ms | 0.027 | 1.64 Gop/s | 3.17× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 19.163 ms | 18.654 ms–20.092 ms | 0.043 | 2.68 Gop/s | 5.16× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 11.773 ms | 11.162 ms–11.972 ms | 0.047 | 4.36 Gop/s | 8.41× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=static | 112.959 ms | 107.207 ms–121.844 ms | 0.060 | 454.15 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=static | 104.459 ms | 89.336 ms–112.439 ms | 0.088 | 491.10 Mop/s | 1.08× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=static | 57.554 ms | 49.728 ms–59.645 ms | 0.076 | 891.33 Mop/s | 1.96× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=static | 31.492 ms | 30.367 ms–33.658 ms | 0.043 | 1.63 Gop/s | 3.59× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=static | 20.835 ms | 18.056 ms–23.563 ms | 0.107 | 2.46 Gop/s | 5.42× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 141.342 ms | 121.003 ms–158.768 ms | 0.167 | 362.24 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 71.539 ms | 60.835 ms–84.739 ms | 0.168 | 715.70 Mop/s | 1.98× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 35.322 ms | 33.340 ms–38.268 ms | 0.063 | 1.45 Gop/s | 4.00× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 18.074 ms | 17.805 ms–18.888 ms | 0.026 | 2.83 Gop/s | 7.82× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 12.756 ms | 11.476 ms–16.223 ms | 0.170 | 4.01 Gop/s | 11.08× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=guided | 128.810 ms | 117.493 ms–155.966 ms | 0.148 | 397.48 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=guided | 63.635 ms | 55.637 ms–73.399 ms | 0.122 | 804.59 Mop/s | 2.02× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=guided | 34.198 ms | 32.949 ms–36.605 ms | 0.054 | 1.50 Gop/s | 3.77× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=guided | 17.828 ms | 16.468 ms–18.601 ms | 0.050 | 2.87 Gop/s | 7.23× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=guided | 11.853 ms | 11.005 ms–12.796 ms | 0.072 | 4.32 Gop/s | 10.87× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 130.432 ms | 75.962 ms–144.690 ms | 0.246 | 392.54 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 60.340 ms | 41.182 ms–69.715 ms | 0.215 | 848.53 Mop/s | 2.16× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 29.435 ms | 27.900 ms–38.306 ms | 0.147 | 1.74 Gop/s | 4.43× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 16.826 ms | 15.375 ms–17.741 ms | 0.068 | 3.04 Gop/s | 7.75× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 12.280 ms | 11.857 ms–13.104 ms | 0.043 | 4.17 Gop/s | 10.62× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=static | 97.683 ms | 93.364 ms–100.643 ms | 0.057 | 524.14 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=static | 64.882 ms | 58.985 ms–66.777 ms | 0.060 | 789.13 Mop/s | 1.51× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=static | 36.335 ms | 33.042 ms–38.608 ms | 0.068 | 1.41 Gop/s | 2.69× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=static | 20.683 ms | 20.225 ms–22.479 ms | 0.062 | 2.48 Gop/s | 4.72× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=static | 10.026 ms | 9.811 ms–11.285 ms | 0.067 | 5.11 Gop/s | 9.74× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 130.987 ms | 119.636 ms–151.431 ms | 0.130 | 390.88 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 61.123 ms | 56.301 ms–67.900 ms | 0.093 | 837.66 Mop/s | 2.14× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 38.855 ms | 38.177 ms–41.321 ms | 0.037 | 1.32 Gop/s | 3.37× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 18.999 ms | 17.979 ms–20.042 ms | 0.041 | 2.69 Gop/s | 6.89× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 9.565 ms | 9.122 ms–10.946 ms | 0.155 | 5.35 Gop/s | 13.69× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 176.861 ms | 171.166 ms–189.143 ms | 0.067 | 289.49 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 70.192 ms | 66.726 ms–79.920 ms | 0.089 | 729.43 Mop/s | 2.52× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 35.538 ms | 32.308 ms–38.000 ms | 0.070 | 1.44 Gop/s | 4.98× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 19.295 ms | 18.525 ms–20.337 ms | 0.043 | 2.65 Gop/s | 9.17× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 13.764 ms | 13.259 ms–14.469 ms | 0.038 | 3.72 Gop/s | 12.85× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 106.589 ms | 68.132 ms–138.826 ms | 0.312 | 480.35 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 45.598 ms | 40.444 ms–47.445 ms | 0.078 | 1.12 Gop/s | 2.34× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 30.161 ms | 25.436 ms–31.711 ms | 0.093 | 1.70 Gop/s | 3.53× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 16.506 ms | 16.340 ms–17.629 ms | 0.035 | 3.10 Gop/s | 6.46× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 11.888 ms | 11.134 ms–12.316 ms | 0.046 | 4.31 Gop/s | 8.97× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=static | 110.880 ms | 108.246 ms–124.000 ms | 0.061 | 461.76 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=static | 60.407 ms | 53.579 ms–65.034 ms | 0.096 | 847.58 Mop/s | 1.84× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=static | 37.672 ms | 35.564 ms–40.309 ms | 0.074 | 1.36 Gop/s | 2.94× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=static | 19.830 ms | 19.179 ms–20.501 ms | 0.035 | 2.58 Gop/s | 5.59× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=static | 11.001 ms | 10.460 ms–11.665 ms | 0.053 | 4.65 Gop/s | 10.08× | yes |

### `runtime.fork_join`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 10000 | 1 | work_stealing | schedule=dynamic | 20.217 ms | 18.610 ms–23.013 ms | 0.158 | 494.64 kfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=dynamic | 38.410 ms | 35.442 ms–39.844 ms | 0.056 | 260.35 kfork_join/s | 0.53× | yes |
| medium | 10000 | 4 | work_stealing | schedule=dynamic | 77.013 ms | 75.074 ms–79.645 ms | 0.027 | 129.85 kfork_join/s | 0.26× | yes |
| medium | 10000 | 8 | work_stealing | schedule=dynamic | 179.976 ms | 172.420 ms–187.273 ms | 0.041 | 55.56 kfork_join/s | 0.11× | yes |
| medium | 10000 | 16 | work_stealing | schedule=dynamic | 425.505 ms | 383.127 ms–474.265 ms | 0.105 | 23.50 kfork_join/s | 0.05× | yes |
| medium | 10000 | 1 | work_stealing | schedule=static | 25.699 ms | 20.514 ms–28.328 ms | 0.151 | 389.12 kfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=static | 35.665 ms | 33.484 ms–39.788 ms | 0.073 | 280.38 kfork_join/s | 0.72× | yes |
| medium | 10000 | 4 | work_stealing | schedule=static | 77.722 ms | 75.743 ms–84.684 ms | 0.058 | 128.66 kfork_join/s | 0.33× | yes |
| medium | 10000 | 8 | work_stealing | schedule=static | 153.093 ms | 142.119 ms–169.633 ms | 0.088 | 65.32 kfork_join/s | 0.17× | yes |
| medium | 10000 | 16 | work_stealing | schedule=static | 426.295 ms | 418.334 ms–434.485 ms | 0.021 | 23.46 kfork_join/s | 0.06× | yes |

### `runtime.reduce`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 4194304 | 1 | work_stealing | schedule=dynamic | 5.270 ms | 5.225 ms–5.349 ms | 0.010 | 795.86 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=dynamic | 3.292 ms | 3.248 ms–3.437 ms | 0.036 | 1.27 Gelement/s | 1.60× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=dynamic | 1.617 ms | 1.599 ms–1.647 ms | 0.012 | 2.59 Gelement/s | 3.26× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=dynamic | 802.7 µs | 786.5 µs–840.5 µs | 0.031 | 5.23 Gelement/s | 6.57× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=dynamic | 582.1 µs | 527.1 µs–737.6 µs | 0.174 | 7.21 Gelement/s | 9.05× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=guided | 5.773 ms | 5.257 ms–6.618 ms | 0.350 | 726.51 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=guided | 3.183 ms | 3.148 ms–3.259 ms | 0.017 | 1.32 Gelement/s | 1.81× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=guided | 1.574 ms | 1.539 ms–1.627 ms | 0.024 | 2.66 Gelement/s | 3.67× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=guided | 785.6 µs | 770.4 µs–844.4 µs | 0.064 | 5.34 Gelement/s | 7.35× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=guided | 726.2 µs | 626.1 µs–757.0 µs | 0.090 | 5.78 Gelement/s | 7.95× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=recursive | 5.839 ms | 3.596 ms–6.877 ms | 0.285 | 718.36 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=recursive | 2.236 ms | 2.198 ms–3.302 ms | 0.208 | 1.88 Gelement/s | 2.61× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=recursive | 1.284 ms | 1.265 ms–1.597 ms | 0.119 | 3.27 Gelement/s | 4.55× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=recursive | 1.002 ms | 938.8 µs–1.056 ms | 0.067 | 4.18 Gelement/s | 5.83× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=recursive | 602.8 µs | 558.9 µs–637.8 µs | 0.051 | 6.96 Gelement/s | 9.69× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=static | 5.382 ms | 5.294 ms–5.652 ms | 0.025 | 779.34 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=static | 3.620 ms | 3.269 ms–5.175 ms | 0.213 | 1.16 Gelement/s | 1.49× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=static | 1.671 ms | 1.618 ms–1.890 ms | 0.071 | 2.51 Gelement/s | 3.22× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=static | 798.5 µs | 769.3 µs–828.0 µs | 0.045 | 5.25 Gelement/s | 6.74× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=static | 904.3 µs | 838.8 µs–1.123 ms | 0.198 | 4.64 Gelement/s | 5.95× | yes |

### `runtime.task_graph`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 16384 | 1 | work_stealing | – | 12.905 ms | 9.638 ms–14.332 ms | 0.183 | 1.27 Mnode/s | – | yes |
| medium | 16384 | 2 | work_stealing | – | 9.536 ms | 8.831 ms–10.943 ms | 0.085 | 1.72 Mnode/s | 1.35× | yes |
| medium | 16384 | 4 | work_stealing | – | 6.629 ms | 6.193 ms–7.234 ms | 0.076 | 2.47 Mnode/s | 1.95× | yes |
| medium | 16384 | 8 | work_stealing | – | 5.775 ms | 5.522 ms–6.038 ms | 0.040 | 2.84 Mnode/s | 2.23× | yes |
| medium | 16384 | 16 | work_stealing | – | 5.957 ms | 5.407 ms–6.279 ms | 0.068 | 2.75 Mnode/s | 2.17× | yes |

### `runtime.task_overhead`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | 1 | work_stealing | – | 85.315 ms | 73.997 ms–92.143 ms | 0.099 | 1.17 Mtask/s | – | yes |
| medium | 100000 | 2 | work_stealing | – | 103.184 ms | 98.143 ms–108.203 ms | 0.055 | 969.14 ktask/s | 0.83× | yes |
| medium | 100000 | 4 | work_stealing | – | 112.104 ms | 107.600 ms–113.390 ms | 0.028 | 892.03 ktask/s | 0.76× | yes |
| medium | 100000 | 8 | work_stealing | – | 137.012 ms | 129.370 ms–141.027 ms | 0.041 | 729.86 ktask/s | 0.62× | yes |
| medium | 100000 | 16 | work_stealing | – | 153.012 ms | 149.377 ms–157.418 ms | 0.034 | 653.54 ktask/s | 0.56× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
