# AtlasBench report: release-v0.1.0-rc

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-26T20:43:24Z |
| Atlas | 0.1.0 (commit 9725c59236d0, Release) |
| Compiler | gcc 14.2.0 |
| Sanitizer | none |
| OS / arch | windows / x86_64 |
| CPU | 11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz |
| Logical cores | 16 |
| Memory | 15.7 GiB |
| CPU features | sse2, sse3, sse4.1, sse4.2, popcnt, avx, fma, avx2, bmi1, bmi2, avx512f |
| Warm-up / repetitions | 3 / 15 |

## Results

Median of the measured repetitions; CV = stddev / mean (values above ~0.05 indicate a noisy measurement). Speedup is relative to the smallest measured thread count of the same configuration.

### `baseline.bfs_sequential`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | seq | sequential | – | 10.925 ms | 10.683 ms–11.427 ms | 0.032 | 696.96 Medge/s | – | yes |

### `baseline.buffer_new`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | seq | sequential | – | 11.970 ms | 11.683 ms–12.314 ms | 0.027 | 8.35 Macquire/s | – | yes |

### `baseline.gemm_reference`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 384 | seq | sequential | – | 52.873 ms | 51.075 ms–57.265 ms | 0.052 | 2.14 Gflop/s | – | yes |

### `baseline.reduce_sequential`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 4194304 | seq | sequential | – | 5.317 ms | 5.222 ms–5.430 ms | 0.018 | 788.82 Melement/s | – | yes |

### `graph.bfs`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | schedule=dynamic | 14.715 ms | 14.222 ms–16.074 ms | 0.061 | 517.42 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | schedule=dynamic | 8.819 ms | 8.551 ms–9.288 ms | 0.044 | 863.32 Medge/s | 1.67× | yes |
| medium | 18 | 4 | work_stealing | schedule=dynamic | 6.621 ms | 6.279 ms–7.629 ms | 0.096 | 1.15 Gedge/s | 2.22× | yes |
| medium | 18 | 8 | work_stealing | schedule=dynamic | 5.155 ms | 4.792 ms–5.607 ms | 0.059 | 1.48 Gedge/s | 2.85× | yes |
| medium | 18 | 16 | work_stealing | schedule=dynamic | 3.840 ms | 3.430 ms–4.255 ms | 0.086 | 1.98 Gedge/s | 3.83× | yes |
| medium | 18 | 1 | work_stealing | schedule=static | 15.277 ms | 14.896 ms–16.254 ms | 0.044 | 498.39 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | schedule=static | 9.535 ms | 9.020 ms–9.991 ms | 0.039 | 798.56 Medge/s | 1.60× | yes |
| medium | 18 | 4 | work_stealing | schedule=static | 6.653 ms | 5.999 ms–7.424 ms | 0.092 | 1.14 Gedge/s | 2.30× | yes |
| medium | 18 | 8 | work_stealing | schedule=static | 4.840 ms | 4.547 ms–5.292 ms | 0.059 | 1.57 Gedge/s | 3.16× | yes |
| medium | 18 | 16 | work_stealing | schedule=static | 5.122 ms | 4.769 ms–5.798 ms | 0.095 | 1.49 Gedge/s | 2.98× | yes |

### `graph.bfs_adjacency_list`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | seq | sequential | – | 15.538 ms | 14.736 ms–17.144 ms | 0.072 | 490.03 Medge/s | – | yes |

### `graph.connected_components`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | – | 30.113 ms | 29.503 ms–31.296 ms | 0.044 | 252.85 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | – | 22.610 ms | 21.742 ms–27.812 ms | 0.116 | 336.76 Medge/s | 1.33× | yes |
| medium | 18 | 4 | work_stealing | – | 17.205 ms | 16.066 ms–17.732 ms | 0.092 | 442.55 Medge/s | 1.75× | yes |
| medium | 18 | 8 | work_stealing | – | 16.474 ms | 11.939 ms–18.051 ms | 0.193 | 462.17 Medge/s | 1.83× | yes |
| medium | 18 | 16 | work_stealing | – | 11.268 ms | 10.163 ms–11.777 ms | 0.068 | 675.72 Medge/s | 2.67× | yes |

### `graph.pagerank`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | – | 181.737 ms | 175.600 ms–200.300 ms | 0.061 | 461.49 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | – | 134.679 ms | 128.614 ms–139.729 ms | 0.034 | 622.75 Medge/s | 1.35× | yes |
| medium | 18 | 4 | work_stealing | – | 108.745 ms | 106.663 ms–114.404 ms | 0.057 | 771.26 Medge/s | 1.67× | yes |
| medium | 18 | 8 | work_stealing | – | 93.108 ms | 89.953 ms–98.773 ms | 0.044 | 900.78 Medge/s | 1.95× | yes |
| medium | 18 | 16 | work_stealing | – | 86.965 ms | 82.351 ms–89.056 ms | 0.035 | 964.42 Medge/s | 2.09× | yes |

### `memory.alloc_arena`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 27.032 ms | 26.454 ms–27.565 ms | 0.016 | 55.49 Mallocation/s | – | yes |

### `memory.alloc_new_delete`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 149.068 ms | 145.247 ms–155.472 ms | 0.028 | 10.06 Mallocation/s | – | yes |

### `memory.alloc_pool_locked`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 68.224 ms | 66.951 ms–68.906 ms | 0.012 | 21.99 Mallocation/s | – | yes |

### `memory.alloc_pool_unlocked`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 43.687 ms | 42.934 ms–46.022 ms | 0.028 | 34.34 Mallocation/s | – | yes |

### `memory.buffer_pool`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | seq | sequential | – | 3.098 ms | 3.092 ms–3.107 ms | 0.002 | 32.28 Macquire/s | – | yes |

### `memory.stream_triad`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 8388608 | 1 | work_stealing | – | 9.560 ms | 9.397 ms–9.878 ms | 0.020 | 21.06 Gbyte/s | – | yes |
| medium | 8388608 | 2 | work_stealing | – | 7.666 ms | 7.510 ms–8.016 ms | 0.032 | 26.26 Gbyte/s | 1.25× | yes |
| medium | 8388608 | 4 | work_stealing | – | 7.023 ms | 6.721 ms–7.397 ms | 0.043 | 28.67 Gbyte/s | 1.36× | yes |
| medium | 8388608 | 8 | work_stealing | – | 8.072 ms | 7.622 ms–8.596 ms | 0.046 | 24.94 Gbyte/s | 1.18× | yes |
| medium | 8388608 | 16 | work_stealing | – | 8.742 ms | 8.474 ms–8.935 ms | 0.023 | 23.03 Gbyte/s | 1.09× | yes |

### `numerical.cg`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1048576 | 1 | work_stealing | – | 652.005 ms | 639.349 ms–666.917 ms | 0.026 | 1.61 Gflop/s | – | yes |
| medium | 1048576 | 2 | work_stealing | – | 446.617 ms | 436.837 ms–455.147 ms | 0.020 | 2.35 Gflop/s | 1.46× | yes |
| medium | 1048576 | 4 | work_stealing | – | 338.946 ms | 330.928 ms–352.526 ms | 0.024 | 3.09 Gflop/s | 1.92× | yes |
| medium | 1048576 | 8 | work_stealing | – | 354.246 ms | 339.586 ms–371.679 ms | 0.035 | 2.96 Gflop/s | 1.84× | yes |
| medium | 1048576 | 16 | work_stealing | – | 384.572 ms | 364.560 ms–397.786 ms | 0.039 | 2.73 Gflop/s | 1.70× | yes |

### `numerical.gemm`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 384 | 1 | work_stealing | – | 19.611 ms | 18.697 ms–20.383 ms | 0.033 | 5.77 Gflop/s | – | yes |
| medium | 384 | 2 | work_stealing | – | 9.450 ms | 9.266 ms–9.709 ms | 0.019 | 11.98 Gflop/s | 2.08× | yes |
| medium | 384 | 4 | work_stealing | – | 5.175 ms | 4.902 ms–5.406 ms | 0.042 | 21.88 Gflop/s | 3.79× | yes |
| medium | 384 | 8 | work_stealing | – | 5.259 ms | 4.816 ms–6.285 ms | 0.140 | 21.53 Gflop/s | 3.73× | yes |
| medium | 384 | 16 | work_stealing | – | 3.475 ms | 3.278 ms–3.677 ms | 0.045 | 32.59 Gflop/s | 5.64× | yes |

### `numerical.spmv`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1048576 | 1 | work_stealing | – | 5.627 ms | 5.562 ms–5.808 ms | 0.019 | 1.86 Gflop/s | – | yes |
| medium | 1048576 | 2 | work_stealing | – | 3.191 ms | 3.120 ms–3.519 ms | 0.114 | 3.28 Gflop/s | 1.76× | yes |
| medium | 1048576 | 4 | work_stealing | – | 2.967 ms | 2.529 ms–3.354 ms | 0.138 | 3.53 Gflop/s | 1.90× | yes |
| medium | 1048576 | 8 | work_stealing | – | 3.430 ms | 3.318 ms–3.744 ms | 0.056 | 3.05 Gflop/s | 1.64× | yes |
| medium | 1048576 | 16 | work_stealing | – | 3.551 ms | 3.176 ms–3.674 ms | 0.059 | 2.95 Gflop/s | 1.58× | yes |

### `research.irregular_loop`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 106.469 ms | 100.306 ms–120.395 ms | 0.075 | 486.31 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 46.905 ms | 45.726 ms–47.700 ms | 0.019 | 1.10 Gop/s | 2.27× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 23.906 ms | 22.866 ms–24.715 ms | 0.034 | 2.17 Gop/s | 4.45× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 13.839 ms | 13.732 ms–13.917 ms | 0.007 | 3.74 Gop/s | 7.69× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 7.981 ms | 7.640 ms–8.462 ms | 0.043 | 6.49 Gop/s | 13.34× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 105.854 ms | 97.223 ms–115.445 ms | 0.077 | 489.14 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 43.331 ms | 43.190 ms–46.456 ms | 0.043 | 1.19 Gop/s | 2.44× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 24.003 ms | 23.157 ms–24.473 ms | 0.022 | 2.16 Gop/s | 4.41× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 13.822 ms | 13.568 ms–13.907 ms | 0.010 | 3.75 Gop/s | 7.66× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 8.080 ms | 7.759 ms–11.044 ms | 0.150 | 6.41 Gop/s | 13.10× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 89.675 ms | 87.086 ms–114.363 ms | 0.151 | 577.39 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 46.246 ms | 45.233 ms–46.728 ms | 0.015 | 1.12 Gop/s | 1.94× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 25.184 ms | 24.025 ms–26.633 ms | 0.042 | 2.06 Gop/s | 3.56× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 14.329 ms | 13.907 ms–15.995 ms | 0.059 | 3.61 Gop/s | 6.26× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 9.304 ms | 8.708 ms–11.328 ms | 0.119 | 5.57 Gop/s | 9.64× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 112.347 ms | 102.986 ms–116.134 ms | 0.052 | 460.86 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 51.745 ms | 48.198 ms–56.021 ms | 0.074 | 1.00 Gop/s | 2.17× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 25.172 ms | 25.114 ms–25.396 ms | 0.006 | 2.06 Gop/s | 4.46× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 15.201 ms | 15.010 ms–15.891 ms | 0.025 | 3.41 Gop/s | 7.39× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 9.574 ms | 9.372 ms–11.306 ms | 0.111 | 5.41 Gop/s | 11.73× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 101.552 ms | 95.196 ms–113.133 ms | 0.074 | 509.86 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 46.230 ms | 45.287 ms–47.940 ms | 0.022 | 1.12 Gop/s | 2.20× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 25.566 ms | 24.919 ms–25.823 ms | 0.015 | 2.03 Gop/s | 3.97× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 14.670 ms | 14.296 ms–15.141 ms | 0.023 | 3.53 Gop/s | 6.92× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 8.337 ms | 8.089 ms–8.750 ms | 0.034 | 6.21 Gop/s | 12.18× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 100.420 ms | 95.711 ms–113.743 ms | 0.080 | 515.60 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 45.750 ms | 44.616 ms–46.981 ms | 0.020 | 1.13 Gop/s | 2.19× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 25.676 ms | 25.252 ms–25.869 ms | 0.011 | 2.02 Gop/s | 3.91× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 14.749 ms | 14.422 ms–15.107 ms | 0.018 | 3.51 Gop/s | 6.81× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 9.070 ms | 8.555 ms–10.656 ms | 0.086 | 5.71 Gop/s | 11.07× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 86.611 ms | 84.747 ms–101.575 ms | 0.088 | 597.81 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 45.764 ms | 44.667 ms–47.407 ms | 0.024 | 1.13 Gop/s | 1.89× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 27.320 ms | 26.745 ms–28.535 ms | 0.028 | 1.90 Gop/s | 3.17× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 15.150 ms | 14.494 ms–16.133 ms | 0.042 | 3.42 Gop/s | 5.72× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 8.941 ms | 8.263 ms–9.893 ms | 0.079 | 5.79 Gop/s | 9.69× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 126.015 ms | 97.830 ms–134.428 ms | 0.156 | 410.88 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 62.252 ms | 47.216 ms–81.077 ms | 0.223 | 831.73 Mop/s | 2.02× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 26.082 ms | 25.652 ms–26.571 ms | 0.015 | 1.99 Gop/s | 4.83× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 15.242 ms | 14.850 ms–15.829 ms | 0.026 | 3.40 Gop/s | 8.27× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 13.804 ms | 9.505 ms–14.668 ms | 0.155 | 3.75 Gop/s | 9.13× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 106.099 ms | 97.167 ms–128.175 ms | 0.113 | 483.51 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 58.061 ms | 56.977 ms–76.089 ms | 0.167 | 883.55 Mop/s | 1.83× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 25.370 ms | 24.742 ms–29.480 ms | 0.076 | 2.02 Gop/s | 4.18× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 13.406 ms | 13.360 ms–13.776 ms | 0.014 | 3.83 Gop/s | 7.91× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 7.745 ms | 7.360 ms–8.043 ms | 0.033 | 6.62 Gop/s | 13.70× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=guided | 111.886 ms | 103.107 ms–119.842 ms | 0.055 | 458.50 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=guided | 48.984 ms | 47.831 ms–53.069 ms | 0.042 | 1.05 Gop/s | 2.28× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=guided | 24.107 ms | 23.722 ms–24.555 ms | 0.017 | 2.13 Gop/s | 4.64× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=guided | 13.587 ms | 13.006 ms–13.728 ms | 0.024 | 3.78 Gop/s | 8.23× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=guided | 9.018 ms | 8.228 ms–9.359 ms | 0.064 | 5.69 Gop/s | 12.41× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=recursive | 95.467 ms | 90.880 ms–98.842 ms | 0.035 | 537.36 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=recursive | 46.069 ms | 43.880 ms–56.048 ms | 0.102 | 1.11 Gop/s | 2.07× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=recursive | 26.538 ms | 26.406 ms–28.178 ms | 0.027 | 1.93 Gop/s | 3.60× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=recursive | 13.909 ms | 13.760 ms–14.180 ms | 0.013 | 3.69 Gop/s | 6.86× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=recursive | 8.425 ms | 8.160 ms–8.573 ms | 0.021 | 6.09 Gop/s | 11.33× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=static | 113.493 ms | 89.818 ms–128.074 ms | 0.129 | 452.01 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=static | 48.398 ms | 47.422 ms–61.879 ms | 0.134 | 1.06 Gop/s | 2.34× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=static | 24.270 ms | 23.424 ms–24.797 ms | 0.023 | 2.11 Gop/s | 4.68× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=static | 13.845 ms | 13.330 ms–14.181 ms | 0.025 | 3.71 Gop/s | 8.20× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=static | 13.687 ms | 8.767 ms–14.592 ms | 0.200 | 3.75 Gop/s | 8.29× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 117.520 ms | 111.698 ms–125.346 ms | 0.064 | 436.52 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 49.298 ms | 47.506 ms–50.266 ms | 0.026 | 1.04 Gop/s | 2.38× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 26.456 ms | 26.279 ms–27.628 ms | 0.024 | 1.94 Gop/s | 4.44× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 14.759 ms | 14.460 ms–14.965 ms | 0.016 | 3.48 Gop/s | 7.96× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 8.426 ms | 8.289 ms–8.797 ms | 0.024 | 6.09 Gop/s | 13.95× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=guided | 102.233 ms | 96.200 ms–108.014 ms | 0.066 | 501.79 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=guided | 57.893 ms | 53.714 ms–62.656 ms | 0.068 | 886.12 Mop/s | 1.77× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=guided | 26.090 ms | 24.657 ms–26.721 ms | 0.035 | 1.97 Gop/s | 3.92× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=guided | 15.352 ms | 14.917 ms–15.662 ms | 0.018 | 3.34 Gop/s | 6.66× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=guided | 8.604 ms | 8.514 ms–8.979 ms | 0.025 | 5.96 Gop/s | 11.88× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 104.326 ms | 100.457 ms–111.634 ms | 0.058 | 491.73 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 53.351 ms | 49.132 ms–57.030 ms | 0.073 | 961.56 Mop/s | 1.96× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 26.179 ms | 25.586 ms–27.274 ms | 0.041 | 1.96 Gop/s | 3.99× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 14.774 ms | 14.201 ms–15.168 ms | 0.029 | 3.47 Gop/s | 7.06× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 8.518 ms | 8.246 ms–9.049 ms | 0.040 | 6.02 Gop/s | 12.25× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=static | 86.966 ms | 84.070 ms–97.254 ms | 0.067 | 589.88 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=static | 94.528 ms | 74.730 ms–134.001 ms | 0.237 | 542.70 Mop/s | 0.92× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=static | 41.964 ms | 41.764 ms–42.889 ms | 0.012 | 1.22 Gop/s | 2.07× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=static | 25.024 ms | 24.355 ms–26.003 ms | 0.026 | 2.05 Gop/s | 3.48× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=static | 14.974 ms | 14.588 ms–15.418 ms | 0.025 | 3.43 Gop/s | 5.81× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 88.157 ms | 82.881 ms–95.001 ms | 0.058 | 580.78 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 50.321 ms | 49.015 ms–54.829 ms | 0.045 | 1.02 Gop/s | 1.75× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 24.455 ms | 23.353 ms–25.577 ms | 0.038 | 2.09 Gop/s | 3.60× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 15.558 ms | 15.199 ms–15.959 ms | 0.020 | 3.29 Gop/s | 5.67× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 7.820 ms | 7.598 ms–8.223 ms | 0.036 | 6.55 Gop/s | 11.27× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=guided | 85.264 ms | 83.011 ms–91.825 ms | 0.061 | 600.49 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=guided | 49.230 ms | 47.656 ms–50.301 ms | 0.023 | 1.04 Gop/s | 1.73× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=guided | 24.358 ms | 24.274 ms–24.661 ms | 0.009 | 2.10 Gop/s | 3.50× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=guided | 14.045 ms | 13.947 ms–14.180 ms | 0.007 | 3.65 Gop/s | 6.07× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=guided | 8.103 ms | 7.740 ms–10.893 ms | 0.150 | 6.32 Gop/s | 10.52× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 95.740 ms | 88.652 ms–116.725 ms | 0.115 | 534.78 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 48.107 ms | 47.065 ms–48.821 ms | 0.016 | 1.06 Gop/s | 1.99× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 24.666 ms | 24.146 ms–25.055 ms | 0.016 | 2.08 Gop/s | 3.88× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 13.753 ms | 13.474 ms–14.179 ms | 0.020 | 3.72 Gop/s | 6.96× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 8.505 ms | 8.448 ms–9.258 ms | 0.046 | 6.02 Gop/s | 11.26× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=static | 90.130 ms | 86.016 ms–93.614 ms | 0.037 | 568.07 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=static | 47.960 ms | 47.175 ms–49.402 ms | 0.021 | 1.07 Gop/s | 1.88× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=static | 25.059 ms | 24.614 ms–25.379 ms | 0.012 | 2.04 Gop/s | 3.60× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=static | 14.611 ms | 14.092 ms–18.483 ms | 0.118 | 3.50 Gop/s | 6.17× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=static | 13.935 ms | 9.525 ms–14.101 ms | 0.189 | 3.67 Gop/s | 6.47× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 88.370 ms | 82.838 ms–93.992 ms | 0.062 | 579.38 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 48.620 ms | 47.429 ms–49.743 ms | 0.020 | 1.05 Gop/s | 1.82× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 23.667 ms | 23.047 ms–24.844 ms | 0.036 | 2.16 Gop/s | 3.73× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 14.317 ms | 14.025 ms–14.562 ms | 0.015 | 3.58 Gop/s | 6.17× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 8.303 ms | 8.151 ms–9.108 ms | 0.046 | 6.17 Gop/s | 10.64× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 85.401 ms | 83.353 ms–89.008 ms | 0.029 | 599.52 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 59.742 ms | 51.701 ms–69.754 ms | 0.117 | 857.02 Mop/s | 1.43× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 25.456 ms | 24.672 ms–25.715 ms | 0.020 | 2.01 Gop/s | 3.35× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 15.076 ms | 14.731 ms–15.316 ms | 0.018 | 3.40 Gop/s | 5.66× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 7.920 ms | 7.844 ms–10.182 ms | 0.127 | 6.46 Gop/s | 10.78× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 84.430 ms | 83.670 ms–89.315 ms | 0.029 | 606.42 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 48.615 ms | 46.439 ms–50.426 ms | 0.037 | 1.05 Gop/s | 1.74× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 24.622 ms | 24.378 ms–24.988 ms | 0.018 | 2.08 Gop/s | 3.43× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 14.350 ms | 13.625 ms–14.644 ms | 0.029 | 3.57 Gop/s | 5.88× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 8.627 ms | 8.189 ms–9.069 ms | 0.041 | 5.93 Gop/s | 9.79× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=static | 88.702 ms | 84.857 ms–92.226 ms | 0.035 | 577.22 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=static | 54.398 ms | 47.618 ms–64.444 ms | 0.152 | 941.20 Mop/s | 1.63× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=static | 25.479 ms | 25.018 ms–26.335 ms | 0.030 | 2.01 Gop/s | 3.48× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=static | 13.763 ms | 13.483 ms–14.105 ms | 0.020 | 3.72 Gop/s | 6.44× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=static | 8.818 ms | 8.173 ms–10.676 ms | 0.169 | 5.81 Gop/s | 10.06× | yes |

### `runtime.fork_join`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 10000 | 1 | work_stealing | schedule=dynamic | 4.789 ms | 4.676 ms–4.892 ms | 0.018 | 2.09 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=dynamic | 20.330 ms | 16.870 ms–21.578 ms | 0.091 | 491.89 kfork_join/s | 0.24× | yes |
| medium | 10000 | 4 | work_stealing | schedule=dynamic | 65.125 ms | 59.499 ms–67.054 ms | 0.051 | 153.55 kfork_join/s | 0.07× | yes |
| medium | 10000 | 8 | work_stealing | schedule=dynamic | 159.514 ms | 149.652 ms–171.651 ms | 0.055 | 62.69 kfork_join/s | 0.03× | yes |
| medium | 10000 | 16 | work_stealing | schedule=dynamic | 370.447 ms | 329.456 ms–390.261 ms | 0.065 | 26.99 kfork_join/s | 0.01× | yes |
| medium | 10000 | 1 | work_stealing | schedule=static | 4.686 ms | 4.508 ms–4.823 ms | 0.025 | 2.13 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=static | 21.800 ms | 20.431 ms–23.686 ms | 0.063 | 458.72 kfork_join/s | 0.21× | yes |
| medium | 10000 | 4 | work_stealing | schedule=static | 61.255 ms | 58.277 ms–63.988 ms | 0.040 | 163.25 kfork_join/s | 0.08× | yes |
| medium | 10000 | 8 | work_stealing | schedule=static | 160.004 ms | 147.827 ms–168.526 ms | 0.049 | 62.50 kfork_join/s | 0.03× | yes |
| medium | 10000 | 16 | work_stealing | schedule=static | 349.954 ms | 298.158 ms–405.125 ms | 0.117 | 28.58 kfork_join/s | 0.01× | yes |

### `runtime.reduce`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 4194304 | 1 | work_stealing | schedule=dynamic | 4.322 ms | 4.241 ms–4.612 ms | 0.037 | 970.43 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=dynamic | 2.250 ms | 2.178 ms–2.397 ms | 0.042 | 1.86 Gelement/s | 1.92× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=dynamic | 1.165 ms | 1.129 ms–1.261 ms | 0.050 | 3.60 Gelement/s | 3.71× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=dynamic | 647.7 µs | 624.2 µs–691.7 µs | 0.074 | 6.48 Gelement/s | 6.67× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=dynamic | 446.8 µs | 425.0 µs–487.7 µs | 0.082 | 9.39 Gelement/s | 9.67× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=guided | 4.361 ms | 4.190 ms–4.497 ms | 0.030 | 961.69 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=guided | 2.236 ms | 2.203 ms–2.420 ms | 0.047 | 1.88 Gelement/s | 1.95× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=guided | 1.212 ms | 1.156 ms–1.310 ms | 0.051 | 3.46 Gelement/s | 3.60× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=guided | 653.8 µs | 634.9 µs–701.4 µs | 0.053 | 6.42 Gelement/s | 6.67× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=guided | 549.4 µs | 515.3 µs–652.7 µs | 0.095 | 7.63 Gelement/s | 7.94× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=recursive | 4.431 ms | 4.307 ms–4.564 ms | 0.025 | 946.62 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=recursive | 2.314 ms | 2.226 ms–2.386 ms | 0.028 | 1.81 Gelement/s | 1.91× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=recursive | 1.253 ms | 1.196 ms–1.313 ms | 0.046 | 3.35 Gelement/s | 3.54× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=recursive | 663.0 µs | 642.4 µs–697.9 µs | 0.034 | 6.33 Gelement/s | 6.68× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=recursive | 470.4 µs | 455.8 µs–522.1 µs | 0.057 | 8.92 Gelement/s | 9.42× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=static | 4.369 ms | 4.210 ms–4.563 ms | 0.037 | 960.10 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=static | 2.224 ms | 2.148 ms–2.395 ms | 0.053 | 1.89 Gelement/s | 1.96× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=static | 1.141 ms | 1.107 ms–1.211 ms | 0.035 | 3.67 Gelement/s | 3.83× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=static | 696.4 µs | 667.7 µs–817.3 µs | 0.109 | 6.02 Gelement/s | 6.27× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=static | 771.2 µs | 737.7 µs–801.4 µs | 0.040 | 5.44 Gelement/s | 5.66× | yes |

### `runtime.task_graph`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 16384 | 1 | work_stealing | – | 7.717 ms | 7.418 ms–8.134 ms | 0.047 | 2.12 Mnode/s | – | yes |
| medium | 16384 | 2 | work_stealing | – | 6.939 ms | 6.495 ms–7.380 ms | 0.052 | 2.36 Mnode/s | 1.11× | yes |
| medium | 16384 | 4 | work_stealing | – | 5.137 ms | 4.828 ms–5.501 ms | 0.055 | 3.19 Mnode/s | 1.50× | yes |
| medium | 16384 | 8 | work_stealing | – | 4.942 ms | 4.833 ms–5.243 ms | 0.034 | 3.32 Mnode/s | 1.56× | yes |
| medium | 16384 | 16 | work_stealing | – | 5.448 ms | 5.269 ms–5.879 ms | 0.063 | 3.01 Mnode/s | 1.42× | yes |

### `runtime.task_overhead`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | 1 | work_stealing | – | 65.710 ms | 58.395 ms–68.331 ms | 0.062 | 1.52 Mtask/s | – | yes |
| medium | 100000 | 2 | work_stealing | – | 91.192 ms | 88.429 ms–93.543 ms | 0.026 | 1.10 Mtask/s | 0.72× | yes |
| medium | 100000 | 4 | work_stealing | – | 102.959 ms | 95.053 ms–126.603 ms | 0.117 | 971.26 ktask/s | 0.64× | yes |
| medium | 100000 | 8 | work_stealing | – | 128.179 ms | 123.296 ms–131.741 ms | 0.030 | 780.16 ktask/s | 0.51× | yes |
| medium | 100000 | 16 | work_stealing | – | 142.186 ms | 137.704 ms–145.367 ms | 0.024 | 703.30 ktask/s | 0.46× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
