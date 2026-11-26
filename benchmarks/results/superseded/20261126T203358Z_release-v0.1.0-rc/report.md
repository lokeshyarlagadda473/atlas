# AtlasBench report: release-v0.1.0-rc

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-26T20:38:46Z |
| Atlas | 0.1.0 (commit a1ee6c43e7ea, Release) |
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
| medium | 18 | seq | sequential | – | 17.683 ms | 16.058 ms–19.387 ms | 0.073 | 430.57 Medge/s | – | yes |

### `baseline.buffer_new`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | seq | sequential | – | 15.611 ms | 13.604 ms–18.028 ms | 0.103 | 6.41 Macquire/s | – | yes |

### `baseline.gemm_reference`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 384 | seq | sequential | – | 66.108 ms | 61.972 ms–69.838 ms | 0.053 | 1.71 Gflop/s | – | yes |

### `baseline.reduce_sequential`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 4194304 | seq | sequential | – | 5.224 ms | 5.148 ms–5.389 ms | 0.018 | 802.92 Melement/s | – | yes |

### `graph.bfs`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | schedule=dynamic | 22.143 ms | 19.725 ms–25.872 ms | 0.116 | 343.86 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | schedule=dynamic | 10.684 ms | 9.548 ms–11.087 ms | 0.067 | 712.66 Medge/s | 2.07× | yes |
| medium | 18 | 4 | work_stealing | schedule=dynamic | 8.563 ms | 7.937 ms–9.550 ms | 0.077 | 889.17 Medge/s | 2.59× | yes |
| medium | 18 | 8 | work_stealing | schedule=dynamic | 5.335 ms | 5.047 ms–5.915 ms | 0.068 | 1.43 Gedge/s | 4.15× | yes |
| medium | 18 | 16 | work_stealing | schedule=dynamic | 6.534 ms | 5.878 ms–7.121 ms | 0.082 | 1.17 Gedge/s | 3.39× | yes |
| medium | 18 | 1 | work_stealing | schedule=static | 22.985 ms | 18.402 ms–28.110 ms | 0.176 | 331.26 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | schedule=static | 19.906 ms | 15.851 ms–22.746 ms | 0.132 | 382.50 Medge/s | 1.15× | yes |
| medium | 18 | 4 | work_stealing | schedule=static | 8.131 ms | 7.783 ms–8.418 ms | 0.037 | 936.40 Medge/s | 2.83× | yes |
| medium | 18 | 8 | work_stealing | schedule=static | 5.484 ms | 5.061 ms–5.901 ms | 0.064 | 1.39 Gedge/s | 4.19× | yes |
| medium | 18 | 16 | work_stealing | schedule=static | 5.426 ms | 4.909 ms–6.071 ms | 0.096 | 1.40 Gedge/s | 4.24× | yes |

### `graph.bfs_adjacency_list`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | seq | sequential | – | 22.785 ms | 21.668 ms–23.855 ms | 0.038 | 334.16 Medge/s | – | yes |

### `graph.connected_components`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | – | 33.473 ms | 32.424 ms–34.752 ms | 0.029 | 227.47 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | – | 23.433 ms | 22.233 ms–23.976 ms | 0.041 | 324.92 Medge/s | 1.43× | yes |
| medium | 18 | 4 | work_stealing | – | 17.887 ms | 17.332 ms–19.298 ms | 0.049 | 425.68 Medge/s | 1.87× | yes |
| medium | 18 | 8 | work_stealing | – | 14.237 ms | 11.424 ms–14.801 ms | 0.139 | 534.80 Medge/s | 2.35× | yes |
| medium | 18 | 16 | work_stealing | – | 10.709 ms | 10.190 ms–11.165 ms | 0.036 | 710.98 Medge/s | 3.13× | yes |

### `graph.pagerank`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | – | 174.532 ms | 172.129 ms–179.293 ms | 0.032 | 480.55 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | – | 137.802 ms | 132.049 ms–148.858 ms | 0.047 | 608.63 Medge/s | 1.27× | yes |
| medium | 18 | 4 | work_stealing | – | 111.026 ms | 106.207 ms–126.665 ms | 0.076 | 755.41 Medge/s | 1.57× | yes |
| medium | 18 | 8 | work_stealing | – | 102.126 ms | 95.974 ms–110.476 ms | 0.052 | 821.25 Medge/s | 1.71× | yes |
| medium | 18 | 16 | work_stealing | – | 152.387 ms | 120.707 ms–162.111 ms | 0.179 | 550.38 Medge/s | 1.15× | yes |

### `memory.alloc_arena`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 35.333 ms | 31.829 ms–37.494 ms | 0.064 | 42.45 Mallocation/s | – | yes |

### `memory.alloc_new_delete`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 189.416 ms | 171.464 ms–210.261 ms | 0.084 | 7.92 Mallocation/s | – | yes |

### `memory.alloc_pool_locked`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 84.606 ms | 81.191 ms–92.733 ms | 0.066 | 17.73 Mallocation/s | – | yes |

### `memory.alloc_pool_unlocked`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 49.375 ms | 48.156 ms–52.329 ms | 0.038 | 30.38 Mallocation/s | – | yes |

### `memory.buffer_pool`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | seq | sequential | – | 4.056 ms | 3.490 ms–4.799 ms | 0.126 | 24.65 Macquire/s | – | yes |

### `memory.stream_triad`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 8388608 | 1 | work_stealing | – | 10.834 ms | 10.287 ms–11.436 ms | 0.042 | 18.58 Gbyte/s | – | yes |
| medium | 8388608 | 2 | work_stealing | – | 9.284 ms | 8.219 ms–11.543 ms | 0.137 | 21.68 Gbyte/s | 1.17× | yes |
| medium | 8388608 | 4 | work_stealing | – | 7.993 ms | 7.781 ms–8.447 ms | 0.052 | 25.19 Gbyte/s | 1.36× | yes |
| medium | 8388608 | 8 | work_stealing | – | 7.616 ms | 7.392 ms–7.892 ms | 0.029 | 26.43 Gbyte/s | 1.42× | yes |
| medium | 8388608 | 16 | work_stealing | – | 8.479 ms | 8.340 ms–8.844 ms | 0.023 | 23.74 Gbyte/s | 1.28× | yes |

### `numerical.cg`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1048576 | 1 | work_stealing | – | 954.569 ms | 838.699 ms–980.503 ms | 0.073 | 1.10 Gflop/s | – | yes |
| medium | 1048576 | 2 | work_stealing | – | 844.749 ms | 809.439 ms–870.181 ms | 0.032 | 1.24 Gflop/s | 1.13× | yes |
| medium | 1048576 | 4 | work_stealing | – | 587.438 ms | 502.520 ms–674.265 ms | 0.114 | 1.78 Gflop/s | 1.62× | yes |
| medium | 1048576 | 8 | work_stealing | – | 386.615 ms | 373.790 ms–432.999 ms | 0.061 | 2.71 Gflop/s | 2.47× | yes |
| medium | 1048576 | 16 | work_stealing | – | 433.130 ms | 411.857 ms–481.292 ms | 0.081 | 2.42 Gflop/s | 2.20× | yes |

### `numerical.gemm`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 384 | 1 | work_stealing | – | 23.235 ms | 20.220 ms–29.343 ms | 0.153 | 4.87 Gflop/s | – | yes |
| medium | 384 | 2 | work_stealing | – | 18.375 ms | 12.822 ms–21.597 ms | 0.230 | 6.16 Gflop/s | 1.26× | yes |
| medium | 384 | 4 | work_stealing | – | 11.681 ms | 9.965 ms–12.092 ms | 0.086 | 9.69 Gflop/s | 1.99× | yes |
| medium | 384 | 8 | work_stealing | – | 6.343 ms | 5.890 ms–7.024 ms | 0.098 | 17.85 Gflop/s | 3.66× | yes |
| medium | 384 | 16 | work_stealing | – | 4.583 ms | 4.404 ms–4.681 ms | 0.046 | 24.71 Gflop/s | 5.07× | yes |

### `numerical.spmv`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1048576 | 1 | work_stealing | – | 8.951 ms | 6.516 ms–11.455 ms | 0.223 | 1.17 Gflop/s | – | yes |
| medium | 1048576 | 2 | work_stealing | – | 4.891 ms | 4.273 ms–7.626 ms | 0.243 | 2.14 Gflop/s | 1.83× | yes |
| medium | 1048576 | 4 | work_stealing | – | 3.887 ms | 3.522 ms–4.157 ms | 0.078 | 2.70 Gflop/s | 2.30× | yes |
| medium | 1048576 | 8 | work_stealing | – | 3.200 ms | 2.948 ms–3.552 ms | 0.074 | 3.27 Gflop/s | 2.80× | yes |
| medium | 1048576 | 16 | work_stealing | – | 4.014 ms | 3.631 ms–4.474 ms | 0.088 | 2.61 Gflop/s | 2.23× | yes |

### `research.irregular_loop`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 95.889 ms | 90.586 ms–104.654 ms | 0.066 | 539.97 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 59.442 ms | 56.623 ms–67.553 ms | 0.074 | 871.05 Mop/s | 1.61× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 31.203 ms | 28.630 ms–34.901 ms | 0.083 | 1.66 Gop/s | 3.07× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 15.414 ms | 14.990 ms–16.109 ms | 0.039 | 3.36 Gop/s | 6.22× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 9.149 ms | 8.703 ms–10.921 ms | 0.098 | 5.66 Gop/s | 10.48× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 120.789 ms | 104.190 ms–124.954 ms | 0.084 | 428.65 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 65.992 ms | 61.921 ms–76.994 ms | 0.093 | 784.59 Mop/s | 1.83× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 30.982 ms | 28.255 ms–32.851 ms | 0.057 | 1.67 Gop/s | 3.90× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 16.411 ms | 16.028 ms–16.832 ms | 0.024 | 3.15 Gop/s | 7.36× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 9.062 ms | 8.637 ms–10.044 ms | 0.064 | 5.71 Gop/s | 13.33× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 113.991 ms | 103.025 ms–131.966 ms | 0.116 | 454.22 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 59.616 ms | 56.364 ms–67.672 ms | 0.080 | 868.51 Mop/s | 1.91× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 32.632 ms | 31.095 ms–34.527 ms | 0.050 | 1.59 Gop/s | 3.49× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 16.092 ms | 15.004 ms–18.175 ms | 0.083 | 3.22 Gop/s | 7.08× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 10.937 ms | 9.578 ms–12.416 ms | 0.113 | 4.73 Gop/s | 10.42× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 100.423 ms | 93.896 ms–107.914 ms | 0.051 | 515.59 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 69.413 ms | 59.047 ms–79.245 ms | 0.117 | 745.92 Mop/s | 1.45× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 32.867 ms | 30.917 ms–36.047 ms | 0.060 | 1.58 Gop/s | 3.06× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 18.164 ms | 17.466 ms–20.109 ms | 0.068 | 2.85 Gop/s | 5.53× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 11.964 ms | 11.682 ms–12.361 ms | 0.034 | 4.33 Gop/s | 8.39× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 111.891 ms | 98.967 ms–124.318 ms | 0.089 | 462.75 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 67.730 ms | 61.652 ms–71.715 ms | 0.060 | 764.46 Mop/s | 1.65× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 31.062 ms | 28.016 ms–33.784 ms | 0.085 | 1.67 Gop/s | 3.60× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 17.081 ms | 16.462 ms–17.762 ms | 0.031 | 3.03 Gop/s | 6.55× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 11.037 ms | 10.450 ms–11.920 ms | 0.058 | 4.69 Gop/s | 10.14× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 102.571 ms | 92.639 ms–108.366 ms | 0.064 | 504.79 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 68.954 ms | 60.228 ms–82.075 ms | 0.118 | 750.90 Mop/s | 1.49× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 31.433 ms | 29.139 ms–34.249 ms | 0.068 | 1.65 Gop/s | 3.26× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 16.651 ms | 16.081 ms–17.883 ms | 0.055 | 3.11 Gop/s | 6.16× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 10.267 ms | 9.862 ms–10.612 ms | 0.031 | 5.04 Gop/s | 9.99× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 101.361 ms | 97.610 ms–119.639 ms | 0.084 | 510.82 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 69.485 ms | 61.892 ms–81.177 ms | 0.135 | 745.15 Mop/s | 1.46× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 33.167 ms | 30.671 ms–37.084 ms | 0.086 | 1.56 Gop/s | 3.06× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 17.236 ms | 16.531 ms–18.744 ms | 0.062 | 3.00 Gop/s | 5.88× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 10.409 ms | 9.300 ms–10.944 ms | 0.069 | 4.97 Gop/s | 9.74× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 106.599 ms | 97.259 ms–117.723 ms | 0.072 | 485.72 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 62.697 ms | 57.720 ms–64.887 ms | 0.073 | 825.83 Mop/s | 1.70× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 31.935 ms | 31.033 ms–34.456 ms | 0.056 | 1.62 Gop/s | 3.34× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 17.839 ms | 16.968 ms–19.401 ms | 0.061 | 2.90 Gop/s | 5.98× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 12.209 ms | 11.178 ms–12.995 ms | 0.063 | 4.24 Gop/s | 8.73× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 97.481 ms | 92.060 ms–108.682 ms | 0.067 | 526.25 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 66.520 ms | 60.115 ms–71.900 ms | 0.084 | 771.19 Mop/s | 1.47× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 31.603 ms | 30.716 ms–33.273 ms | 0.042 | 1.62 Gop/s | 3.08× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 16.103 ms | 15.483 ms–16.407 ms | 0.025 | 3.19 Gop/s | 6.05× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 8.998 ms | 8.688 ms–9.519 ms | 0.047 | 5.70 Gop/s | 10.83× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=guided | 103.371 ms | 93.758 ms–111.381 ms | 0.069 | 496.27 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=guided | 62.959 ms | 56.769 ms–66.455 ms | 0.066 | 814.81 Mop/s | 1.64× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=guided | 33.464 ms | 31.032 ms–35.627 ms | 0.052 | 1.53 Gop/s | 3.09× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=guided | 15.856 ms | 15.562 ms–16.297 ms | 0.021 | 3.24 Gop/s | 6.52× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=guided | 12.245 ms | 11.416 ms–14.412 ms | 0.110 | 4.19 Gop/s | 8.44× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=recursive | 130.958 ms | 108.538 ms–160.892 ms | 0.164 | 391.73 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=recursive | 64.810 ms | 60.013 ms–69.507 ms | 0.063 | 791.54 Mop/s | 2.02× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=recursive | 30.128 ms | 29.178 ms–32.215 ms | 0.039 | 1.70 Gop/s | 4.35× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=recursive | 16.288 ms | 15.667 ms–16.893 ms | 0.030 | 3.15 Gop/s | 8.04× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=recursive | 10.128 ms | 9.810 ms–10.574 ms | 0.037 | 5.07 Gop/s | 12.93× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=static | 101.754 ms | 92.868 ms–109.673 ms | 0.070 | 504.15 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=static | 79.359 ms | 67.173 ms–81.843 ms | 0.084 | 646.42 Mop/s | 1.28× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=static | 33.633 ms | 31.972 ms–35.364 ms | 0.050 | 1.53 Gop/s | 3.03× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=static | 17.605 ms | 17.105 ms–18.399 ms | 0.049 | 2.91 Gop/s | 5.78× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=static | 9.795 ms | 9.241 ms–10.866 ms | 0.068 | 5.24 Gop/s | 10.39× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 98.356 ms | 93.027 ms–109.415 ms | 0.063 | 521.57 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 71.050 ms | 65.480 ms–76.333 ms | 0.059 | 722.02 Mop/s | 1.38× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 33.005 ms | 31.281 ms–35.493 ms | 0.049 | 1.55 Gop/s | 2.98× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 18.517 ms | 17.443 ms–19.248 ms | 0.041 | 2.77 Gop/s | 5.31× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 9.962 ms | 9.378 ms–10.733 ms | 0.060 | 5.15 Gop/s | 9.87× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=guided | 96.443 ms | 90.920 ms–108.672 ms | 0.075 | 531.92 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=guided | 65.512 ms | 61.113 ms–77.782 ms | 0.101 | 783.06 Mop/s | 1.47× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=guided | 34.675 ms | 31.782 ms–36.620 ms | 0.067 | 1.48 Gop/s | 2.78× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=guided | 17.568 ms | 16.723 ms–18.595 ms | 0.048 | 2.92 Gop/s | 5.49× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=guided | 11.503 ms | 10.579 ms–12.955 ms | 0.082 | 4.46 Gop/s | 8.38× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 121.956 ms | 103.508 ms–128.972 ms | 0.083 | 420.64 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 78.611 ms | 68.381 ms–92.136 ms | 0.116 | 652.58 Mop/s | 1.55× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 33.926 ms | 31.862 ms–36.496 ms | 0.055 | 1.51 Gop/s | 3.59× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 17.459 ms | 16.676 ms–18.198 ms | 0.058 | 2.94 Gop/s | 6.99× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 11.238 ms | 10.222 ms–11.633 ms | 0.052 | 4.56 Gop/s | 10.85× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=static | 95.983 ms | 89.065 ms–98.364 ms | 0.041 | 534.47 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=static | 93.139 ms | 85.541 ms–110.246 ms | 0.103 | 550.79 Mop/s | 1.03× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=static | 53.708 ms | 46.147 ms–65.960 ms | 0.156 | 955.17 Mop/s | 1.79× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=static | 29.069 ms | 26.231 ms–31.362 ms | 0.078 | 1.76 Gop/s | 3.30× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=static | 18.816 ms | 17.705 ms–21.257 ms | 0.090 | 2.73 Gop/s | 5.10× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 93.627 ms | 86.429 ms–99.676 ms | 0.067 | 546.85 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 65.156 ms | 59.350 ms–73.293 ms | 0.101 | 785.81 Mop/s | 1.44× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 33.922 ms | 31.185 ms–37.074 ms | 0.072 | 1.51 Gop/s | 2.76× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 16.977 ms | 15.976 ms–20.611 ms | 0.127 | 3.02 Gop/s | 5.52× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 8.758 ms | 8.343 ms–9.441 ms | 0.057 | 5.85 Gop/s | 10.69× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=guided | 90.277 ms | 86.663 ms–94.275 ms | 0.036 | 567.14 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=guided | 75.631 ms | 64.209 ms–80.687 ms | 0.101 | 676.97 Mop/s | 1.19× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=guided | 38.803 ms | 35.221 ms–40.934 ms | 0.068 | 1.32 Gop/s | 2.33× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=guided | 15.628 ms | 15.231 ms–16.636 ms | 0.041 | 3.28 Gop/s | 5.78× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=guided | 8.968 ms | 8.519 ms–9.386 ms | 0.040 | 5.71 Gop/s | 10.07× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 95.987 ms | 89.314 ms–101.011 ms | 0.056 | 533.40 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 77.231 ms | 69.358 ms–87.246 ms | 0.090 | 662.95 Mop/s | 1.24× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 34.472 ms | 33.797 ms–36.079 ms | 0.033 | 1.49 Gop/s | 2.78× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 16.960 ms | 15.821 ms–17.905 ms | 0.050 | 3.02 Gop/s | 5.66× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 10.312 ms | 10.114 ms–11.154 ms | 0.045 | 4.97 Gop/s | 9.31× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=static | 98.781 ms | 90.210 ms–104.460 ms | 0.066 | 518.32 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=static | 72.038 ms | 66.293 ms–82.086 ms | 0.098 | 710.74 Mop/s | 1.37× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=static | 33.191 ms | 30.940 ms–35.161 ms | 0.050 | 1.54 Gop/s | 2.98× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=static | 17.327 ms | 16.347 ms–20.974 ms | 0.101 | 2.95 Gop/s | 5.70× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=static | 10.358 ms | 9.579 ms–12.434 ms | 0.137 | 4.94 Gop/s | 9.54× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 93.028 ms | 88.730 ms–110.252 ms | 0.093 | 550.37 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 66.933 ms | 58.551 ms–73.137 ms | 0.100 | 764.95 Mop/s | 1.39× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 31.332 ms | 28.903 ms–37.759 ms | 0.115 | 1.63 Gop/s | 2.97× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 16.950 ms | 15.895 ms–17.237 ms | 0.034 | 3.02 Gop/s | 5.49× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 8.795 ms | 8.119 ms–9.415 ms | 0.059 | 5.82 Gop/s | 10.58× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 90.484 ms | 85.512 ms–95.249 ms | 0.053 | 565.85 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 67.020 ms | 60.420 ms–74.023 ms | 0.076 | 763.95 Mop/s | 1.35× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 37.978 ms | 33.731 ms–41.650 ms | 0.083 | 1.35 Gop/s | 2.38× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 16.918 ms | 16.171 ms–17.611 ms | 0.039 | 3.03 Gop/s | 5.35× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 9.805 ms | 9.059 ms–10.072 ms | 0.042 | 5.22 Gop/s | 9.23× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 93.254 ms | 86.579 ms–100.714 ms | 0.065 | 549.04 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 72.479 ms | 64.207 ms–81.366 ms | 0.093 | 706.41 Mop/s | 1.29× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 35.397 ms | 34.206 ms–37.469 ms | 0.057 | 1.45 Gop/s | 2.63× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 17.501 ms | 16.832 ms–18.307 ms | 0.037 | 2.93 Gop/s | 5.33× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 10.152 ms | 9.596 ms–11.080 ms | 0.058 | 5.04 Gop/s | 9.19× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=static | 95.908 ms | 89.673 ms–105.135 ms | 0.066 | 533.84 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=static | 67.527 ms | 61.234 ms–74.452 ms | 0.079 | 758.21 Mop/s | 1.42× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=static | 30.783 ms | 29.269 ms–31.750 ms | 0.048 | 1.66 Gop/s | 3.12× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=static | 18.114 ms | 17.375 ms–18.589 ms | 0.039 | 2.83 Gop/s | 5.29× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=static | 10.808 ms | 9.903 ms–11.804 ms | 0.071 | 4.74 Gop/s | 8.87× | yes |

### `runtime.fork_join`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 10000 | 1 | work_stealing | schedule=dynamic | 7.375 ms | 5.064 ms–9.966 ms | 0.295 | 1.36 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=dynamic | 17.075 ms | 12.630 ms–22.435 ms | 0.241 | 585.65 kfork_join/s | 0.43× | yes |
| medium | 10000 | 4 | work_stealing | schedule=dynamic | 51.366 ms | 46.576 ms–54.689 ms | 0.068 | 194.68 kfork_join/s | 0.14× | yes |
| medium | 10000 | 8 | work_stealing | schedule=dynamic | 117.980 ms | 114.560 ms–133.484 ms | 0.064 | 84.76 kfork_join/s | 0.06× | yes |
| medium | 10000 | 16 | work_stealing | schedule=dynamic | 313.483 ms | 273.521 ms–355.890 ms | 0.099 | 31.90 kfork_join/s | 0.02× | yes |
| medium | 10000 | 1 | work_stealing | schedule=static | 9.994 ms | 5.083 ms–13.594 ms | 0.401 | 1.00 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=static | 18.667 ms | 14.572 ms–21.838 ms | 0.153 | 535.71 kfork_join/s | 0.54× | yes |
| medium | 10000 | 4 | work_stealing | schedule=static | 49.307 ms | 46.977 ms–54.210 ms | 0.057 | 202.81 kfork_join/s | 0.20× | yes |
| medium | 10000 | 8 | work_stealing | schedule=static | 117.018 ms | 114.056 ms–121.767 ms | 0.039 | 85.46 kfork_join/s | 0.09× | yes |
| medium | 10000 | 16 | work_stealing | schedule=static | 296.198 ms | 278.723 ms–326.360 ms | 0.073 | 33.76 kfork_join/s | 0.03× | yes |

### `runtime.reduce`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 4194304 | 1 | work_stealing | schedule=dynamic | 4.520 ms | 4.398 ms–4.693 ms | 0.034 | 928.03 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=dynamic | 2.322 ms | 2.256 ms–2.419 ms | 0.028 | 1.81 Gelement/s | 1.95× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=dynamic | 1.229 ms | 1.200 ms–1.316 ms | 0.039 | 3.41 Gelement/s | 3.68× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=dynamic | 669.6 µs | 642.1 µs–748.6 µs | 0.090 | 6.26 Gelement/s | 6.75× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=dynamic | 426.4 µs | 386.0 µs–475.6 µs | 0.086 | 9.84 Gelement/s | 10.60× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=guided | 4.574 ms | 4.492 ms–4.647 ms | 0.016 | 916.97 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=guided | 2.428 ms | 2.303 ms–2.459 ms | 0.034 | 1.73 Gelement/s | 1.88× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=guided | 1.214 ms | 1.190 ms–1.297 ms | 0.039 | 3.45 Gelement/s | 3.77× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=guided | 652.6 µs | 640.6 µs–681.2 µs | 0.031 | 6.43 Gelement/s | 7.01× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=guided | 429.0 µs | 381.3 µs–513.5 µs | 0.125 | 9.78 Gelement/s | 10.66× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=recursive | 4.520 ms | 4.485 ms–4.633 ms | 0.013 | 928.03 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=recursive | 2.452 ms | 2.351 ms–2.568 ms | 0.035 | 1.71 Gelement/s | 1.84× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=recursive | 1.236 ms | 1.213 ms–1.321 ms | 0.046 | 3.39 Gelement/s | 3.66× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=recursive | 711.3 µs | 670.4 µs–791.8 µs | 0.070 | 5.90 Gelement/s | 6.35× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=recursive | 463.1 µs | 405.1 µs–567.7 µs | 0.145 | 9.06 Gelement/s | 9.76× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=static | 4.471 ms | 4.323 ms–4.551 ms | 0.023 | 938.05 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=static | 2.228 ms | 2.163 ms–2.431 ms | 0.068 | 1.88 Gelement/s | 2.01× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=static | 1.206 ms | 1.158 ms–1.266 ms | 0.038 | 3.48 Gelement/s | 3.71× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=static | 678.1 µs | 633.7 µs–850.7 µs | 0.148 | 6.19 Gelement/s | 6.59× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=static | 774.3 µs | 617.3 µs–837.3 µs | 0.130 | 5.42 Gelement/s | 5.77× | yes |

### `runtime.task_graph`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 16384 | 1 | work_stealing | – | 10.771 ms | 7.301 ms–14.393 ms | 0.252 | 1.52 Mnode/s | – | yes |
| medium | 16384 | 2 | work_stealing | – | 7.172 ms | 6.506 ms–8.898 ms | 0.126 | 2.28 Mnode/s | 1.50× | yes |
| medium | 16384 | 4 | work_stealing | – | 6.067 ms | 5.528 ms–6.602 ms | 0.099 | 2.70 Mnode/s | 1.78× | yes |
| medium | 16384 | 8 | work_stealing | – | 4.639 ms | 4.264 ms–5.000 ms | 0.067 | 3.53 Mnode/s | 2.32× | yes |
| medium | 16384 | 16 | work_stealing | – | 4.624 ms | 4.483 ms–5.085 ms | 0.077 | 3.54 Mnode/s | 2.33× | yes |

### `runtime.task_overhead`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | 1 | work_stealing | – | 67.551 ms | 52.407 ms–77.877 ms | 0.145 | 1.48 Mtask/s | – | yes |
| medium | 100000 | 2 | work_stealing | – | 78.706 ms | 71.772 ms–87.832 ms | 0.087 | 1.27 Mtask/s | 0.86× | yes |
| medium | 100000 | 4 | work_stealing | – | 90.739 ms | 87.939 ms–98.094 ms | 0.045 | 1.10 Mtask/s | 0.74× | yes |
| medium | 100000 | 8 | work_stealing | – | 103.253 ms | 101.247 ms–105.625 ms | 0.019 | 968.50 ktask/s | 0.65× | yes |
| medium | 100000 | 16 | work_stealing | – | 122.426 ms | 119.728 ms–128.809 ms | 0.032 | 816.82 ktask/s | 0.55× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
