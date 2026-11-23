# AtlasBench report: default-suite

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-23T01:41:25Z |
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
| medium | 18 | seq | sequential | – | 24.359 ms | 21.226 ms–26.942 ms | 0.104 | 312.57 Medge/s | – | yes |

### `baseline.buffer_new`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | seq | sequential | – | 18.643 ms | 17.227 ms–23.335 ms | 0.247 | 5.36 Macquire/s | – | yes |

### `baseline.gemm_reference`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 384 | seq | sequential | – | 77.793 ms | 75.648 ms–87.140 ms | 0.067 | 1.46 Gflop/s | – | yes |

### `baseline.reduce_sequential`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 4194304 | seq | sequential | – | 5.928 ms | 5.811 ms–5.983 ms | 0.016 | 707.51 Melement/s | – | yes |

### `graph.bfs`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | schedule=dynamic | 25.916 ms | 23.926 ms–28.703 ms | 0.081 | 293.79 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | schedule=dynamic | 20.206 ms | 17.978 ms–21.342 ms | 0.072 | 376.81 Medge/s | 1.28× | yes |
| medium | 18 | 4 | work_stealing | schedule=dynamic | 11.891 ms | 10.149 ms–12.795 ms | 0.090 | 640.32 Medge/s | 2.18× | yes |
| medium | 18 | 8 | work_stealing | schedule=dynamic | 6.926 ms | 6.613 ms–7.924 ms | 0.085 | 1.10 Gedge/s | 3.74× | yes |
| medium | 18 | 16 | work_stealing | schedule=dynamic | 6.966 ms | 6.468 ms–7.400 ms | 0.050 | 1.09 Gedge/s | 3.72× | yes |
| medium | 18 | 1 | work_stealing | schedule=static | 22.859 ms | 19.618 ms–27.002 ms | 0.150 | 333.09 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | schedule=static | 22.038 ms | 19.581 ms–26.186 ms | 0.145 | 345.49 Medge/s | 1.04× | yes |
| medium | 18 | 4 | work_stealing | schedule=static | 12.480 ms | 12.016 ms–13.382 ms | 0.061 | 610.10 Medge/s | 1.83× | yes |
| medium | 18 | 8 | work_stealing | schedule=static | 9.023 ms | 8.507 ms–9.944 ms | 0.074 | 843.85 Medge/s | 2.53× | yes |
| medium | 18 | 16 | work_stealing | schedule=static | 6.908 ms | 6.678 ms–7.227 ms | 0.062 | 1.10 Gedge/s | 3.31× | yes |

### `graph.bfs_adjacency_list`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | seq | sequential | – | 31.685 ms | 27.333 ms–32.978 ms | 0.109 | 240.30 Medge/s | – | yes |

### `graph.connected_components`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | – | 47.461 ms | 44.659 ms–50.225 ms | 0.054 | 160.43 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | – | 40.639 ms | 36.096 ms–43.720 ms | 0.107 | 187.35 Medge/s | 1.17× | yes |
| medium | 18 | 4 | work_stealing | – | 28.945 ms | 23.295 ms–37.553 ms | 0.190 | 263.05 Medge/s | 1.64× | yes |
| medium | 18 | 8 | work_stealing | – | 21.183 ms | 18.012 ms–25.032 ms | 0.185 | 359.43 Medge/s | 2.24× | yes |
| medium | 18 | 16 | work_stealing | – | 16.216 ms | 14.842 ms–16.738 ms | 0.066 | 469.53 Medge/s | 2.93× | yes |

### `graph.pagerank`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | – | 331.464 ms | 305.807 ms–351.505 ms | 0.080 | 253.03 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | – | 243.495 ms | 231.237 ms–279.405 ms | 0.130 | 344.44 Medge/s | 1.36× | yes |
| medium | 18 | 4 | work_stealing | – | 180.122 ms | 171.783 ms–191.293 ms | 0.046 | 465.63 Medge/s | 1.84× | yes |
| medium | 18 | 8 | work_stealing | – | 138.742 ms | 130.152 ms–145.499 ms | 0.046 | 604.51 Medge/s | 2.39× | yes |
| medium | 18 | 16 | work_stealing | – | 136.363 ms | 132.016 ms–146.592 ms | 0.051 | 615.06 Medge/s | 2.43× | yes |

### `memory.alloc_arena`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 40.369 ms | 39.298 ms–44.003 ms | 0.058 | 37.16 Mallocation/s | – | yes |

### `memory.alloc_new_delete`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 219.035 ms | 197.704 ms–230.093 ms | 0.091 | 6.85 Mallocation/s | – | yes |

### `memory.alloc_pool_locked`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 115.811 ms | 105.112 ms–135.070 ms | 0.103 | 12.95 Mallocation/s | – | yes |

### `memory.alloc_pool_unlocked`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 65.887 ms | 61.957 ms–67.467 ms | 0.048 | 22.77 Mallocation/s | – | yes |

### `memory.buffer_pool`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | seq | sequential | – | 4.661 ms | 4.292 ms–5.263 ms | 0.158 | 21.46 Macquire/s | – | yes |

### `memory.stream_triad`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 8388608 | 1 | work_stealing | – | 12.418 ms | 11.958 ms–12.901 ms | 0.039 | 16.21 Gbyte/s | – | yes |
| medium | 8388608 | 2 | work_stealing | – | 11.469 ms | 9.951 ms–12.653 ms | 0.099 | 17.55 Gbyte/s | 1.08× | yes |
| medium | 8388608 | 4 | work_stealing | – | 10.595 ms | 9.399 ms–12.094 ms | 0.100 | 19.00 Gbyte/s | 1.17× | yes |
| medium | 8388608 | 8 | work_stealing | – | 10.271 ms | 9.301 ms–11.722 ms | 0.092 | 19.60 Gbyte/s | 1.21× | yes |
| medium | 8388608 | 16 | work_stealing | – | 9.515 ms | 9.252 ms–10.268 ms | 0.048 | 21.16 Gbyte/s | 1.31× | yes |

### `numerical.cg`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1048576 | 1 | work_stealing | – | 963.945 ms | 939.509 ms–1.020 s | 0.033 | 1.09 Gflop/s | – | yes |
| medium | 1048576 | 2 | work_stealing | – | 748.660 ms | 719.595 ms–765.525 ms | 0.027 | 1.40 Gflop/s | 1.29× | yes |
| medium | 1048576 | 4 | work_stealing | – | 496.105 ms | 489.779 ms–513.091 ms | 0.027 | 2.11 Gflop/s | 1.94× | yes |
| medium | 1048576 | 8 | work_stealing | – | 442.074 ms | 417.822 ms–523.487 ms | 0.101 | 2.37 Gflop/s | 2.18× | yes |
| medium | 1048576 | 16 | work_stealing | – | 512.465 ms | 491.437 ms–579.571 ms | 0.116 | 2.05 Gflop/s | 1.88× | yes |

### `numerical.gemm`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 384 | 1 | work_stealing | – | 36.915 ms | 31.596 ms–49.590 ms | 0.204 | 3.07 Gflop/s | – | yes |
| medium | 384 | 2 | work_stealing | – | 21.336 ms | 18.631 ms–25.137 ms | 0.155 | 5.31 Gflop/s | 1.73× | yes |
| medium | 384 | 4 | work_stealing | – | 15.348 ms | 12.684 ms–16.988 ms | 0.127 | 7.38 Gflop/s | 2.41× | yes |
| medium | 384 | 8 | work_stealing | – | 9.271 ms | 8.525 ms–10.068 ms | 0.101 | 12.21 Gflop/s | 3.98× | yes |
| medium | 384 | 16 | work_stealing | – | 5.376 ms | 5.133 ms–5.596 ms | 0.037 | 21.06 Gflop/s | 6.87× | yes |

### `numerical.spmv`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1048576 | 1 | work_stealing | – | 8.213 ms | 7.536 ms–9.318 ms | 0.095 | 1.28 Gflop/s | – | yes |
| medium | 1048576 | 2 | work_stealing | – | 8.285 ms | 4.729 ms–8.673 ms | 0.225 | 1.26 Gflop/s | 0.99× | yes |
| medium | 1048576 | 4 | work_stealing | – | 4.366 ms | 4.264 ms–4.680 ms | 0.041 | 2.40 Gflop/s | 1.88× | yes |
| medium | 1048576 | 8 | work_stealing | – | 4.225 ms | 3.627 ms–4.543 ms | 0.109 | 2.48 Gflop/s | 1.94× | yes |
| medium | 1048576 | 16 | work_stealing | – | 4.287 ms | 4.123 ms–5.848 ms | 0.168 | 2.44 Gflop/s | 1.92× | yes |

### `research.irregular_loop`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 125.468 ms | 114.692 ms–134.359 ms | 0.092 | 412.67 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 72.670 ms | 65.946 ms–79.284 ms | 0.067 | 712.49 Mop/s | 1.73× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 38.886 ms | 37.805 ms–41.677 ms | 0.049 | 1.33 Gop/s | 3.23× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 26.757 ms | 22.808 ms–37.793 ms | 0.225 | 1.94 Gop/s | 4.69× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 13.150 ms | 12.697 ms–13.980 ms | 0.046 | 3.94 Gop/s | 9.54× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 120.195 ms | 116.535 ms–126.930 ms | 0.044 | 430.77 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 89.174 ms | 84.229 ms–101.623 ms | 0.080 | 580.63 Mop/s | 1.35× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 42.071 ms | 39.348 ms–45.237 ms | 0.057 | 1.23 Gop/s | 2.86× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 23.516 ms | 22.757 ms–24.897 ms | 0.043 | 2.20 Gop/s | 5.11× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 13.538 ms | 12.801 ms–14.483 ms | 0.056 | 3.82 Gop/s | 8.88× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 132.011 ms | 123.340 ms–146.872 ms | 0.071 | 392.22 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 91.889 ms | 71.554 ms–103.958 ms | 0.165 | 563.47 Mop/s | 1.44× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 43.504 ms | 40.872 ms–46.781 ms | 0.059 | 1.19 Gop/s | 3.03× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 23.714 ms | 22.986 ms–24.582 ms | 0.050 | 2.18 Gop/s | 5.57× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 13.051 ms | 12.342 ms–14.689 ms | 0.098 | 3.97 Gop/s | 10.11× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 119.788 ms | 114.946 ms–124.572 ms | 0.036 | 432.24 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 75.466 ms | 69.794 ms–78.846 ms | 0.069 | 686.09 Mop/s | 1.59× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 39.710 ms | 37.350 ms–43.743 ms | 0.066 | 1.30 Gop/s | 3.02× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 26.439 ms | 22.553 ms–30.498 ms | 0.151 | 1.96 Gop/s | 4.53× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 15.649 ms | 14.156 ms–17.519 ms | 0.102 | 3.31 Gop/s | 7.65× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 124.532 ms | 116.998 ms–131.536 ms | 0.060 | 415.77 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 75.111 ms | 71.266 ms–79.472 ms | 0.061 | 689.34 Mop/s | 1.66× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 39.475 ms | 38.371 ms–41.925 ms | 0.044 | 1.31 Gop/s | 3.15× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 28.007 ms | 26.733 ms–39.339 ms | 0.186 | 1.85 Gop/s | 4.45× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 14.937 ms | 14.398 ms–15.642 ms | 0.059 | 3.47 Gop/s | 8.34× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 113.818 ms | 111.157 ms–121.036 ms | 0.042 | 454.91 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 83.108 ms | 75.431 ms–88.076 ms | 0.072 | 623.01 Mop/s | 1.37× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 40.860 ms | 38.130 ms–43.495 ms | 0.054 | 1.27 Gop/s | 2.79× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 24.643 ms | 22.975 ms–25.967 ms | 0.069 | 2.10 Gop/s | 4.62× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 14.304 ms | 13.652 ms–15.314 ms | 0.056 | 3.62 Gop/s | 7.96× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 125.859 ms | 110.539 ms–132.907 ms | 0.077 | 411.39 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 74.153 ms | 70.731 ms–77.551 ms | 0.040 | 698.25 Mop/s | 1.70× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 44.011 ms | 41.485 ms–47.042 ms | 0.051 | 1.18 Gop/s | 2.86× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 25.486 ms | 23.352 ms–28.445 ms | 0.074 | 2.03 Gop/s | 4.94× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 14.098 ms | 12.906 ms–16.238 ms | 0.116 | 3.67 Gop/s | 8.93× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 121.485 ms | 117.884 ms–132.014 ms | 0.052 | 426.20 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 78.518 ms | 67.799 ms–83.663 ms | 0.094 | 659.43 Mop/s | 1.55× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 42.166 ms | 39.873 ms–46.933 ms | 0.067 | 1.23 Gop/s | 2.88× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 26.764 ms | 25.616 ms–28.645 ms | 0.051 | 1.93 Gop/s | 4.54× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 14.773 ms | 14.197 ms–17.703 ms | 0.097 | 3.50 Gop/s | 8.22× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 121.034 ms | 113.459 ms–143.541 ms | 0.111 | 423.85 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 70.783 ms | 67.927 ms–79.176 ms | 0.068 | 724.75 Mop/s | 1.71× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 37.655 ms | 36.684 ms–39.848 ms | 0.046 | 1.36 Gop/s | 3.21× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 21.652 ms | 19.541 ms–22.001 ms | 0.059 | 2.37 Gop/s | 5.59× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 14.085 ms | 13.192 ms–15.098 ms | 0.058 | 3.64 Gop/s | 8.59× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=guided | 118.596 ms | 115.714 ms–122.178 ms | 0.047 | 432.56 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=guided | 72.213 ms | 69.124 ms–75.088 ms | 0.037 | 710.39 Mop/s | 1.64× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=guided | 41.940 ms | 37.944 ms–43.654 ms | 0.057 | 1.22 Gop/s | 2.83× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=guided | 22.749 ms | 20.775 ms–23.714 ms | 0.055 | 2.26 Gop/s | 5.21× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=guided | 14.434 ms | 12.982 ms–15.453 ms | 0.077 | 3.55 Gop/s | 8.22× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=recursive | 138.754 ms | 119.294 ms–149.092 ms | 0.106 | 369.72 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=recursive | 70.319 ms | 67.477 ms–79.495 ms | 0.077 | 729.53 Mop/s | 1.97× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=recursive | 39.937 ms | 36.039 ms–40.804 ms | 0.056 | 1.28 Gop/s | 3.47× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=recursive | 24.403 ms | 22.382 ms–24.926 ms | 0.046 | 2.10 Gop/s | 5.69× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=recursive | 13.219 ms | 12.798 ms–14.274 ms | 0.063 | 3.88 Gop/s | 10.50× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=static | 120.399 ms | 114.781 ms–128.982 ms | 0.069 | 426.08 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=static | 78.338 ms | 72.958 ms–84.749 ms | 0.062 | 654.85 Mop/s | 1.54× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=static | 43.411 ms | 39.274 ms–47.437 ms | 0.086 | 1.18 Gop/s | 2.77× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=static | 26.179 ms | 24.935 ms–27.307 ms | 0.036 | 1.96 Gop/s | 4.60× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=static | 20.218 ms | 17.677 ms–22.871 ms | 0.110 | 2.54 Gop/s | 5.96× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 115.855 ms | 113.918 ms–121.847 ms | 0.031 | 442.79 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 85.202 ms | 78.552 ms–94.199 ms | 0.083 | 602.10 Mop/s | 1.36× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 37.400 ms | 33.902 ms–39.281 ms | 0.080 | 1.37 Gop/s | 3.10× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 25.325 ms | 24.023 ms–26.055 ms | 0.037 | 2.03 Gop/s | 4.57× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 16.971 ms | 16.512 ms–18.045 ms | 0.044 | 3.02 Gop/s | 6.83× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=guided | 120.359 ms | 116.881 ms–129.523 ms | 0.083 | 426.22 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=guided | 72.167 ms | 65.785 ms–80.077 ms | 0.094 | 710.85 Mop/s | 1.67× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=guided | 40.796 ms | 37.411 ms–42.163 ms | 0.055 | 1.26 Gop/s | 2.95× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=guided | 23.489 ms | 22.344 ms–25.246 ms | 0.066 | 2.18 Gop/s | 5.12× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=guided | 17.116 ms | 16.389 ms–17.547 ms | 0.033 | 3.00 Gop/s | 7.03× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 124.107 ms | 115.337 ms–136.639 ms | 0.080 | 413.35 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 73.600 ms | 69.937 ms–79.549 ms | 0.082 | 697.01 Mop/s | 1.69× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 42.828 ms | 41.464 ms–48.150 ms | 0.058 | 1.20 Gop/s | 2.90× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 26.000 ms | 25.445 ms–27.567 ms | 0.042 | 1.97 Gop/s | 4.77× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 14.478 ms | 13.719 ms–16.039 ms | 0.084 | 3.54 Gop/s | 8.57× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=static | 119.076 ms | 112.049 ms–130.667 ms | 0.066 | 430.82 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=static | 103.749 ms | 92.251 ms–106.487 ms | 0.067 | 494.46 Mop/s | 1.15× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=static | 64.924 ms | 60.114 ms–67.496 ms | 0.042 | 790.15 Mop/s | 1.83× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=static | 49.760 ms | 45.221 ms–52.296 ms | 0.076 | 1.03 Gop/s | 2.39× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=static | 26.175 ms | 23.709 ms–27.929 ms | 0.073 | 1.96 Gop/s | 4.55× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 117.090 ms | 110.976 ms–141.371 ms | 0.105 | 437.27 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 74.206 ms | 67.808 ms–78.484 ms | 0.060 | 689.97 Mop/s | 1.58× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 43.990 ms | 40.149 ms–47.753 ms | 0.078 | 1.16 Gop/s | 2.66× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 19.853 ms | 19.332 ms–20.970 ms | 0.033 | 2.58 Gop/s | 5.90× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 16.291 ms | 14.722 ms–18.970 ms | 0.099 | 3.14 Gop/s | 7.19× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=guided | 118.213 ms | 110.072 ms–123.741 ms | 0.075 | 433.12 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=guided | 70.083 ms | 66.903 ms–75.127 ms | 0.071 | 730.56 Mop/s | 1.69× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=guided | 42.337 ms | 40.972 ms–44.809 ms | 0.041 | 1.21 Gop/s | 2.79× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=guided | 27.594 ms | 25.947 ms–30.777 ms | 0.089 | 1.86 Gop/s | 4.28× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=guided | 16.751 ms | 15.465 ms–18.511 ms | 0.081 | 3.06 Gop/s | 7.06× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 113.644 ms | 104.430 ms–120.041 ms | 0.064 | 450.53 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 79.789 ms | 74.168 ms–87.176 ms | 0.062 | 641.69 Mop/s | 1.42× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 40.893 ms | 36.282 ms–43.848 ms | 0.104 | 1.25 Gop/s | 2.78× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 31.261 ms | 21.300 ms–39.291 ms | 0.279 | 1.64 Gop/s | 3.64× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 15.984 ms | 14.584 ms–17.233 ms | 0.076 | 3.20 Gop/s | 7.11× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=static | 117.510 ms | 114.088 ms–120.786 ms | 0.025 | 435.71 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=static | 87.849 ms | 72.948 ms–98.492 ms | 0.129 | 582.82 Mop/s | 1.34× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=static | 47.769 ms | 45.825 ms–52.176 ms | 0.064 | 1.07 Gop/s | 2.46× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=static | 23.029 ms | 21.551 ms–23.802 ms | 0.042 | 2.22 Gop/s | 5.10× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=static | 26.548 ms | 22.228 ms–29.025 ms | 0.111 | 1.93 Gop/s | 4.43× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 114.091 ms | 111.074 ms–117.448 ms | 0.027 | 448.76 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 80.600 ms | 76.731 ms–82.449 ms | 0.060 | 635.23 Mop/s | 1.42× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 46.212 ms | 40.906 ms–50.063 ms | 0.095 | 1.11 Gop/s | 2.47× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 23.019 ms | 21.948 ms–23.763 ms | 0.031 | 2.22 Gop/s | 4.96× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 19.059 ms | 18.377 ms–20.358 ms | 0.069 | 2.69 Gop/s | 5.99× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 118.332 ms | 113.846 ms–130.858 ms | 0.066 | 432.68 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 71.521 ms | 67.773 ms–76.714 ms | 0.050 | 715.87 Mop/s | 1.65× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 45.752 ms | 43.994 ms–47.180 ms | 0.047 | 1.12 Gop/s | 2.59× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 22.072 ms | 21.081 ms–23.690 ms | 0.060 | 2.32 Gop/s | 5.36× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 18.108 ms | 16.427 ms–19.414 ms | 0.065 | 2.83 Gop/s | 6.53× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 116.925 ms | 106.331 ms–138.391 ms | 0.112 | 437.89 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 74.625 ms | 70.653 ms–81.589 ms | 0.053 | 686.10 Mop/s | 1.57× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 45.221 ms | 39.875 ms–48.956 ms | 0.093 | 1.13 Gop/s | 2.59× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 25.326 ms | 24.007 ms–27.899 ms | 0.080 | 2.02 Gop/s | 4.62× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 17.416 ms | 16.970 ms–19.479 ms | 0.067 | 2.94 Gop/s | 6.71× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=static | 124.932 ms | 122.090 ms–132.369 ms | 0.034 | 409.82 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=static | 74.987 ms | 68.488 ms–79.806 ms | 0.075 | 682.79 Mop/s | 1.67× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=static | 51.536 ms | 49.034 ms–58.510 ms | 0.200 | 993.48 Mop/s | 2.42× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=static | 22.184 ms | 21.643 ms–23.054 ms | 0.026 | 2.31 Gop/s | 5.63× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=static | 22.502 ms | 21.071 ms–23.608 ms | 0.057 | 2.28 Gop/s | 5.55× | yes |

### `runtime.fork_join`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 10000 | 1 | work_stealing | schedule=dynamic | 8.597 ms | 6.180 ms–12.456 ms | 0.306 | 1.16 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=dynamic | 13.946 ms | 12.170 ms–19.337 ms | 0.222 | 717.07 kfork_join/s | 0.62× | yes |
| medium | 10000 | 4 | work_stealing | schedule=dynamic | 64.491 ms | 60.710 ms–72.853 ms | 0.089 | 155.06 kfork_join/s | 0.13× | yes |
| medium | 10000 | 8 | work_stealing | schedule=dynamic | 162.821 ms | 145.077 ms–195.031 ms | 0.113 | 61.42 kfork_join/s | 0.05× | yes |
| medium | 10000 | 16 | work_stealing | schedule=dynamic | 356.846 ms | 334.474 ms–387.197 ms | 0.062 | 28.02 kfork_join/s | 0.02× | yes |
| medium | 10000 | 1 | work_stealing | schedule=static | 7.518 ms | 6.584 ms–9.762 ms | 0.168 | 1.33 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=static | 20.167 ms | 18.881 ms–23.068 ms | 0.122 | 495.86 kfork_join/s | 0.37× | yes |
| medium | 10000 | 4 | work_stealing | schedule=static | 53.306 ms | 51.319 ms–56.335 ms | 0.039 | 187.60 kfork_join/s | 0.14× | yes |
| medium | 10000 | 8 | work_stealing | schedule=static | 161.841 ms | 137.326 ms–175.533 ms | 0.104 | 61.79 kfork_join/s | 0.05× | yes |
| medium | 10000 | 16 | work_stealing | schedule=static | 353.452 ms | 338.382 ms–382.356 ms | 0.077 | 28.29 kfork_join/s | 0.02× | yes |

### `runtime.reduce`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 4194304 | 1 | work_stealing | schedule=dynamic | 5.855 ms | 5.747 ms–6.283 ms | 0.039 | 716.33 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=dynamic | 2.754 ms | 2.677 ms–3.012 ms | 0.047 | 1.52 Gelement/s | 2.13× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=dynamic | 1.476 ms | 1.445 ms–1.604 ms | 0.076 | 2.84 Gelement/s | 3.97× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=dynamic | 792.0 µs | 772.4 µs–844.6 µs | 0.044 | 5.30 Gelement/s | 7.39× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=dynamic | 592.1 µs | 532.1 µs–692.5 µs | 0.135 | 7.08 Gelement/s | 9.89× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=guided | 5.634 ms | 5.416 ms–5.842 ms | 0.034 | 744.51 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=guided | 2.730 ms | 2.662 ms–2.808 ms | 0.023 | 1.54 Gelement/s | 2.06× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=guided | 1.526 ms | 1.387 ms–1.767 ms | 0.105 | 2.75 Gelement/s | 3.69× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=guided | 749.3 µs | 723.5 µs–786.6 µs | 0.054 | 5.60 Gelement/s | 7.52× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=guided | 614.4 µs | 464.4 µs–660.1 µs | 0.144 | 6.83 Gelement/s | 9.17× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=recursive | 5.571 ms | 5.464 ms–6.014 ms | 0.038 | 752.94 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=recursive | 2.749 ms | 2.682 ms–2.813 ms | 0.021 | 1.53 Gelement/s | 2.03× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=recursive | 1.418 ms | 1.406 ms–1.455 ms | 0.016 | 2.96 Gelement/s | 3.93× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=recursive | 809.2 µs | 776.4 µs–839.7 µs | 0.064 | 5.18 Gelement/s | 6.88× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=recursive | 480.7 µs | 459.4 µs–528.7 µs | 0.091 | 8.73 Gelement/s | 11.59× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=static | 5.722 ms | 5.624 ms–5.818 ms | 0.027 | 733.00 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=static | 2.688 ms | 2.631 ms–2.748 ms | 0.025 | 1.56 Gelement/s | 2.13× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=static | 1.367 ms | 1.348 ms–1.450 ms | 0.050 | 3.07 Gelement/s | 4.19× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=static | 815.8 µs | 750.4 µs–922.7 µs | 0.082 | 5.14 Gelement/s | 7.01× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=static | 826.5 µs | 752.0 µs–887.4 µs | 0.078 | 5.07 Gelement/s | 6.92× | yes |

### `runtime.task_graph`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 16384 | 1 | work_stealing | – | 12.510 ms | 11.526 ms–22.708 ms | 0.323 | 1.31 Mnode/s | – | yes |
| medium | 16384 | 2 | work_stealing | – | 7.779 ms | 7.281 ms–8.716 ms | 0.169 | 2.11 Mnode/s | 1.61× | yes |
| medium | 16384 | 4 | work_stealing | – | 5.903 ms | 5.534 ms–6.262 ms | 0.053 | 2.78 Mnode/s | 2.12× | yes |
| medium | 16384 | 8 | work_stealing | – | 5.194 ms | 4.824 ms–5.509 ms | 0.065 | 3.15 Mnode/s | 2.41× | yes |
| medium | 16384 | 16 | work_stealing | – | 5.360 ms | 4.866 ms–5.918 ms | 0.112 | 3.06 Mnode/s | 2.33× | yes |

### `runtime.task_overhead`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | 1 | work_stealing | – | 64.407 ms | 56.379 ms–69.705 ms | 0.170 | 1.55 Mtask/s | – | yes |
| medium | 100000 | 2 | work_stealing | – | 92.911 ms | 89.735 ms–100.307 ms | 0.066 | 1.08 Mtask/s | 0.69× | yes |
| medium | 100000 | 4 | work_stealing | – | 104.419 ms | 102.592 ms–107.554 ms | 0.027 | 957.68 ktask/s | 0.62× | yes |
| medium | 100000 | 8 | work_stealing | – | 115.884 ms | 109.161 ms–123.830 ms | 0.052 | 862.94 ktask/s | 0.56× | yes |
| medium | 100000 | 16 | work_stealing | – | 133.816 ms | 124.793 ms–152.563 ms | 0.094 | 747.29 ktask/s | 0.48× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
