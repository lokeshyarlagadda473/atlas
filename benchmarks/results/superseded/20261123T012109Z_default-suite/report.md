# AtlasBench report: default-suite

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-23T01:25:50Z |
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
| medium | 18 | seq | sequential | – | 24.017 ms | 21.647 ms–29.505 ms | 0.127 | 317.02 Medge/s | – | yes |

### `baseline.buffer_new`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | seq | sequential | – | 31.973 ms | 25.821 ms–37.216 ms | 0.154 | 3.13 Macquire/s | – | yes |

### `baseline.gemm_reference`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 384 | seq | sequential | – | 104.775 ms | 89.504 ms–110.647 ms | 0.084 | 1.08 Gflop/s | – | yes |

### `baseline.reduce_sequential`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 4194304 | seq | sequential | – | 5.267 ms | 5.204 ms–5.900 ms | 0.077 | 796.38 Melement/s | – | yes |

### `graph.bfs`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | schedule=dynamic | 27.481 ms | 24.399 ms–33.457 ms | 0.164 | 277.06 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | schedule=dynamic | 21.991 ms | 21.205 ms–24.115 ms | 0.064 | 346.22 Medge/s | 1.25× | yes |
| medium | 18 | 4 | work_stealing | schedule=dynamic | 10.885 ms | 9.373 ms–12.335 ms | 0.130 | 699.47 Medge/s | 2.52× | yes |
| medium | 18 | 8 | work_stealing | schedule=dynamic | 7.934 ms | 7.059 ms–8.857 ms | 0.106 | 959.67 Medge/s | 3.46× | yes |
| medium | 18 | 16 | work_stealing | schedule=dynamic | 7.729 ms | 7.106 ms–8.491 ms | 0.074 | 985.06 Medge/s | 3.56× | yes |
| medium | 18 | 1 | work_stealing | schedule=static | 26.966 ms | 24.957 ms–28.148 ms | 0.060 | 282.36 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | schedule=static | 20.036 ms | 17.746 ms–20.663 ms | 0.069 | 380.01 Medge/s | 1.35× | yes |
| medium | 18 | 4 | work_stealing | schedule=static | 13.226 ms | 11.275 ms–14.441 ms | 0.102 | 575.67 Medge/s | 2.04× | yes |
| medium | 18 | 8 | work_stealing | schedule=static | 8.222 ms | 7.585 ms–9.590 ms | 0.118 | 926.06 Medge/s | 3.28× | yes |
| medium | 18 | 16 | work_stealing | schedule=static | 11.834 ms | 10.831 ms–13.432 ms | 0.101 | 643.37 Medge/s | 2.28× | yes |

### `graph.bfs_adjacency_list`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | seq | sequential | – | 43.151 ms | 39.165 ms–52.463 ms | 0.160 | 176.45 Medge/s | – | yes |

### `graph.connected_components`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | – | 73.178 ms | 65.225 ms–79.992 ms | 0.164 | 104.05 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | – | 48.242 ms | 40.908 ms–55.164 ms | 0.117 | 157.83 Medge/s | 1.52× | yes |
| medium | 18 | 4 | work_stealing | – | 27.037 ms | 18.440 ms–35.743 ms | 0.262 | 281.61 Medge/s | 2.71× | yes |
| medium | 18 | 8 | work_stealing | – | 17.098 ms | 11.895 ms–19.749 ms | 0.187 | 445.31 Medge/s | 4.28× | yes |
| medium | 18 | 16 | work_stealing | – | 30.575 ms | 23.663 ms–32.381 ms | 0.144 | 249.03 Medge/s | 2.39× | yes |

### `graph.pagerank`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 18 | 1 | work_stealing | – | 350.207 ms | 300.259 ms–392.445 ms | 0.133 | 239.49 Medge/s | – | yes |
| medium | 18 | 2 | work_stealing | – | 206.908 ms | 198.973 ms–225.645 ms | 0.095 | 405.35 Medge/s | 1.69× | yes |
| medium | 18 | 4 | work_stealing | – | 154.710 ms | 143.635 ms–178.623 ms | 0.094 | 542.11 Medge/s | 2.26× | yes |
| medium | 18 | 8 | work_stealing | – | 135.823 ms | 129.504 ms–152.165 ms | 0.094 | 617.50 Medge/s | 2.58× | yes |
| medium | 18 | 16 | work_stealing | – | 133.238 ms | 123.021 ms–139.351 ms | 0.051 | 629.48 Medge/s | 2.63× | yes |

### `memory.alloc_arena`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 56.699 ms | 47.575 ms–62.167 ms | 0.127 | 26.46 Mallocation/s | – | yes |

### `memory.alloc_new_delete`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 271.202 ms | 262.834 ms–289.858 ms | 0.045 | 5.53 Mallocation/s | – | yes |

### `memory.alloc_pool_locked`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 150.591 ms | 144.656 ms–158.269 ms | 0.040 | 9.96 Mallocation/s | – | yes |

### `memory.alloc_pool_unlocked`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1000000 | seq | sequential | – | 84.513 ms | 77.794 ms–87.708 ms | 0.055 | 17.75 Mallocation/s | – | yes |

### `memory.buffer_pool`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | seq | sequential | – | 6.598 ms | 3.998 ms–7.876 ms | 0.253 | 15.16 Macquire/s | – | yes |

### `memory.stream_triad`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 8388608 | 1 | work_stealing | – | 14.549 ms | 13.131 ms–16.929 ms | 0.111 | 13.84 Gbyte/s | – | yes |
| medium | 8388608 | 2 | work_stealing | – | 11.291 ms | 9.916 ms–12.516 ms | 0.086 | 17.83 Gbyte/s | 1.29× | yes |
| medium | 8388608 | 4 | work_stealing | – | 9.622 ms | 8.941 ms–10.905 ms | 0.091 | 20.92 Gbyte/s | 1.51× | yes |
| medium | 8388608 | 8 | work_stealing | – | 10.900 ms | 9.935 ms–11.380 ms | 0.062 | 18.47 Gbyte/s | 1.33× | yes |
| medium | 8388608 | 16 | work_stealing | – | 12.216 ms | 10.534 ms–13.171 ms | 0.111 | 16.48 Gbyte/s | 1.19× | yes |

### `numerical.cg`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1048576 | 1 | work_stealing | – | 1.266 s | 987.910 ms–1.420 s | 0.135 | 828.00 Mflop/s | – | yes |
| medium | 1048576 | 2 | work_stealing | – | 732.346 ms | 710.721 ms–908.541 ms | 0.113 | 1.43 Gflop/s | 1.73× | yes |
| medium | 1048576 | 4 | work_stealing | – | 514.272 ms | 506.920 ms–532.508 ms | 0.019 | 2.04 Gflop/s | 2.46× | yes |
| medium | 1048576 | 8 | work_stealing | – | 457.153 ms | 441.722 ms–484.421 ms | 0.071 | 2.29 Gflop/s | 2.77× | yes |
| medium | 1048576 | 16 | work_stealing | – | 475.074 ms | 467.914 ms–506.059 ms | 0.040 | 2.21 Gflop/s | 2.66× | yes |

### `numerical.gemm`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 384 | 1 | work_stealing | – | 41.161 ms | 34.857 ms–46.522 ms | 0.146 | 2.75 Gflop/s | – | yes |
| medium | 384 | 2 | work_stealing | – | 21.084 ms | 18.758 ms–23.289 ms | 0.084 | 5.37 Gflop/s | 1.95× | yes |
| medium | 384 | 4 | work_stealing | – | 13.356 ms | 9.962 ms–17.526 ms | 0.222 | 8.48 Gflop/s | 3.08× | yes |
| medium | 384 | 8 | work_stealing | – | 7.692 ms | 6.220 ms–9.174 ms | 0.144 | 14.72 Gflop/s | 5.35× | yes |
| medium | 384 | 16 | work_stealing | – | 4.915 ms | 4.660 ms–5.368 ms | 0.112 | 23.04 Gflop/s | 8.38× | yes |

### `numerical.spmv`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 1048576 | 1 | work_stealing | – | 13.524 ms | 11.301 ms–14.431 ms | 0.118 | 774.73 Mflop/s | – | yes |
| medium | 1048576 | 2 | work_stealing | – | 8.664 ms | 7.604 ms–9.478 ms | 0.093 | 1.21 Gflop/s | 1.56× | yes |
| medium | 1048576 | 4 | work_stealing | – | 5.109 ms | 4.894 ms–5.517 ms | 0.074 | 2.05 Gflop/s | 2.65× | yes |
| medium | 1048576 | 8 | work_stealing | – | 4.493 ms | 4.112 ms–5.161 ms | 0.118 | 2.33 Gflop/s | 3.01× | yes |
| medium | 1048576 | 16 | work_stealing | – | 4.992 ms | 4.429 ms–5.685 ms | 0.120 | 2.10 Gflop/s | 2.71× | yes |

### `research.irregular_loop`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 112.741 ms | 108.834 ms–125.012 ms | 0.057 | 459.26 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 70.014 ms | 68.177 ms–77.943 ms | 0.061 | 739.52 Mop/s | 1.61× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 49.449 ms | 47.161 ms–55.983 ms | 0.085 | 1.05 Gop/s | 2.28× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 19.464 ms | 18.868 ms–20.533 ms | 0.035 | 2.66 Gop/s | 5.79× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 15.359 ms | 14.563 ms–15.772 ms | 0.038 | 3.37 Gop/s | 7.34× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 120.526 ms | 111.738 ms–133.428 ms | 0.080 | 429.59 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 64.479 ms | 62.052 ms–70.996 ms | 0.069 | 803.01 Mop/s | 1.87× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 46.661 ms | 44.839 ms–50.763 ms | 0.050 | 1.11 Gop/s | 2.58× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 20.456 ms | 19.661 ms–21.929 ms | 0.056 | 2.53 Gop/s | 5.89× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 15.367 ms | 15.072 ms–15.992 ms | 0.027 | 3.37 Gop/s | 7.84× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 115.896 ms | 107.526 ms–124.632 ms | 0.078 | 446.75 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 154.252 ms | 128.482 ms–183.078 ms | 0.179 | 335.66 Mop/s | 0.75× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 52.444 ms | 46.944 ms–61.496 ms | 0.108 | 987.29 Mop/s | 2.21× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 21.782 ms | 21.062 ms–24.406 ms | 0.091 | 2.38 Gop/s | 5.32× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 14.411 ms | 13.806 ms–16.272 ms | 0.091 | 3.59 Gop/s | 8.04× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 108.317 ms | 104.180 ms–112.834 ms | 0.035 | 478.01 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 70.145 ms | 58.996 ms–72.656 ms | 0.087 | 738.14 Mop/s | 1.54× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 44.067 ms | 42.153 ms–46.661 ms | 0.047 | 1.17 Gop/s | 2.46× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 22.433 ms | 20.656 ms–24.480 ms | 0.066 | 2.31 Gop/s | 4.83× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 17.766 ms | 16.351 ms–18.398 ms | 0.072 | 2.91 Gop/s | 6.10× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 114.486 ms | 107.328 ms–121.101 ms | 0.074 | 452.26 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 70.113 ms | 65.102 ms–73.595 ms | 0.061 | 738.48 Mop/s | 1.63× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 48.134 ms | 45.056 ms–50.669 ms | 0.061 | 1.08 Gop/s | 2.38× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 21.002 ms | 19.617 ms–21.162 ms | 0.049 | 2.47 Gop/s | 5.45× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 15.385 ms | 14.670 ms–16.754 ms | 0.059 | 3.37 Gop/s | 7.44× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 112.433 ms | 105.687 ms–120.088 ms | 0.054 | 460.51 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 73.778 ms | 70.601 ms–83.010 ms | 0.074 | 701.80 Mop/s | 1.52× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 48.424 ms | 44.855 ms–60.050 ms | 0.127 | 1.07 Gop/s | 2.32× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 20.604 ms | 19.695 ms–22.424 ms | 0.057 | 2.51 Gop/s | 5.46× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 16.839 ms | 14.711 ms–18.152 ms | 0.094 | 3.07 Gop/s | 6.68× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 122.462 ms | 111.224 ms–134.403 ms | 0.075 | 422.80 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 111.984 ms | 72.325 ms–129.764 ms | 0.249 | 462.36 Mop/s | 1.09× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 48.850 ms | 45.904 ms–58.459 ms | 0.103 | 1.06 Gop/s | 2.51× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 21.952 ms | 20.453 ms–23.288 ms | 0.054 | 2.36 Gop/s | 5.58× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 16.988 ms | 15.237 ms–18.037 ms | 0.082 | 3.05 Gop/s | 7.21× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 111.904 ms | 105.944 ms–121.325 ms | 0.068 | 462.69 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 78.535 ms | 72.435 ms–85.231 ms | 0.074 | 659.28 Mop/s | 1.42× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 44.492 ms | 41.453 ms–47.298 ms | 0.072 | 1.16 Gop/s | 2.52× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 21.638 ms | 20.823 ms–22.357 ms | 0.041 | 2.39 Gop/s | 5.17× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 20.681 ms | 17.204 ms–24.102 ms | 0.134 | 2.50 Gop/s | 5.41× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 101.525 ms | 98.939 ms–103.771 ms | 0.023 | 505.29 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 64.749 ms | 61.394 ms–74.671 ms | 0.088 | 792.28 Mop/s | 1.57× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 40.315 ms | 39.742 ms–43.497 ms | 0.039 | 1.27 Gop/s | 2.52× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 20.106 ms | 18.497 ms–20.555 ms | 0.044 | 2.55 Gop/s | 5.05× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 16.813 ms | 15.775 ms–17.247 ms | 0.043 | 3.05 Gop/s | 6.04× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=guided | 99.366 ms | 96.283 ms–110.309 ms | 0.069 | 516.27 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=guided | 72.065 ms | 66.124 ms–80.856 ms | 0.087 | 711.86 Mop/s | 1.38× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=guided | 42.211 ms | 36.564 ms–44.093 ms | 0.080 | 1.22 Gop/s | 2.35× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=guided | 19.864 ms | 18.868 ms–20.967 ms | 0.044 | 2.58 Gop/s | 5.00× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=guided | 17.393 ms | 15.260 ms–20.286 ms | 0.106 | 2.95 Gop/s | 5.71× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=recursive | 112.806 ms | 108.326 ms–125.806 ms | 0.074 | 454.76 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=recursive | 124.752 ms | 70.046 ms–137.724 ms | 0.245 | 411.21 Mop/s | 0.90× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=recursive | 41.549 ms | 39.513 ms–56.871 ms | 0.187 | 1.23 Gop/s | 2.71× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=recursive | 20.983 ms | 18.529 ms–24.032 ms | 0.101 | 2.44 Gop/s | 5.38× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=recursive | 19.067 ms | 17.408 ms–21.766 ms | 0.111 | 2.69 Gop/s | 5.92× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=static | 107.032 ms | 103.441 ms–122.379 ms | 0.071 | 479.29 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=static | 67.375 ms | 62.905 ms–75.876 ms | 0.074 | 761.41 Mop/s | 1.59× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=static | 44.580 ms | 42.535 ms–49.054 ms | 0.064 | 1.15 Gop/s | 2.40× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=static | 20.535 ms | 19.335 ms–22.184 ms | 0.065 | 2.50 Gop/s | 5.21× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=static | 19.102 ms | 17.127 ms–21.478 ms | 0.097 | 2.69 Gop/s | 5.60× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 103.379 ms | 99.551 ms–107.536 ms | 0.033 | 496.23 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 67.359 ms | 63.895 ms–76.702 ms | 0.088 | 761.59 Mop/s | 1.53× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 45.607 ms | 43.078 ms–46.499 ms | 0.032 | 1.12 Gop/s | 2.27× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 22.363 ms | 21.009 ms–23.729 ms | 0.048 | 2.29 Gop/s | 4.62× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 20.770 ms | 18.123 ms–31.924 ms | 0.280 | 2.47 Gop/s | 4.98× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=guided | 110.715 ms | 102.244 ms–123.629 ms | 0.082 | 463.35 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=guided | 69.693 ms | 62.423 ms–82.422 ms | 0.119 | 736.08 Mop/s | 1.59× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=guided | 49.544 ms | 43.368 ms–52.601 ms | 0.079 | 1.04 Gop/s | 2.23× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=guided | 22.815 ms | 21.574 ms–23.381 ms | 0.035 | 2.25 Gop/s | 4.85× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=guided | 18.271 ms | 17.078 ms–19.224 ms | 0.085 | 2.81 Gop/s | 6.06× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 104.132 ms | 100.945 ms–112.544 ms | 0.046 | 492.64 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 119.471 ms | 77.062 ms–128.457 ms | 0.210 | 429.39 Mop/s | 0.87× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 47.967 ms | 45.500 ms–56.243 ms | 0.094 | 1.07 Gop/s | 2.17× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 21.373 ms | 19.292 ms–21.948 ms | 0.059 | 2.40 Gop/s | 4.87× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 19.384 ms | 17.096 ms–22.317 ms | 0.117 | 2.65 Gop/s | 5.37× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=static | 110.172 ms | 102.846 ms–117.020 ms | 0.058 | 465.63 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=static | 87.875 ms | 83.244 ms–92.139 ms | 0.048 | 583.78 Mop/s | 1.25× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=static | 67.565 ms | 63.430 ms–74.788 ms | 0.119 | 759.27 Mop/s | 1.63× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=static | 39.104 ms | 34.698 ms–40.196 ms | 0.061 | 1.31 Gop/s | 2.82× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=static | 21.538 ms | 20.997 ms–23.502 ms | 0.072 | 2.38 Gop/s | 5.12× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 127.068 ms | 109.715 ms–152.719 ms | 0.137 | 402.93 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 63.621 ms | 60.907 ms–66.979 ms | 0.076 | 804.77 Mop/s | 2.00× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 46.810 ms | 45.226 ms–54.635 ms | 0.081 | 1.09 Gop/s | 2.71× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 23.856 ms | 22.686 ms–24.983 ms | 0.042 | 2.15 Gop/s | 5.33× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 12.590 ms | 12.143 ms–12.968 ms | 0.038 | 4.07 Gop/s | 10.09× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=guided | 114.692 ms | 109.282 ms–125.321 ms | 0.056 | 446.41 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=guided | 65.639 ms | 58.509 ms–70.055 ms | 0.078 | 780.03 Mop/s | 1.75× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=guided | 37.415 ms | 36.797 ms–39.490 ms | 0.030 | 1.37 Gop/s | 3.07× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=guided | 22.167 ms | 21.210 ms–22.831 ms | 0.035 | 2.31 Gop/s | 5.17× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=guided | 13.731 ms | 12.776 ms–14.280 ms | 0.062 | 3.73 Gop/s | 8.35× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 126.330 ms | 113.453 ms–135.040 ms | 0.067 | 405.29 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 108.610 ms | 64.461 ms–115.334 ms | 0.241 | 471.41 Mop/s | 1.16× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 41.081 ms | 35.740 ms–48.496 ms | 0.145 | 1.25 Gop/s | 3.08× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 22.329 ms | 21.027 ms–24.824 ms | 0.069 | 2.29 Gop/s | 5.66× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 13.183 ms | 11.866 ms–13.942 ms | 0.059 | 3.88 Gop/s | 9.58× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=static | 98.567 ms | 92.977 ms–107.042 ms | 0.055 | 519.45 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=static | 62.735 ms | 61.101 ms–69.490 ms | 0.065 | 816.13 Mop/s | 1.57× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=static | 48.482 ms | 45.932 ms–52.495 ms | 0.056 | 1.06 Gop/s | 2.03× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=static | 29.518 ms | 23.867 ms–36.162 ms | 0.175 | 1.73 Gop/s | 3.34× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=static | 18.065 ms | 16.104 ms–18.836 ms | 0.063 | 2.83 Gop/s | 5.46× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 99.692 ms | 97.793 ms–102.840 ms | 0.026 | 513.58 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 64.983 ms | 57.008 ms–69.300 ms | 0.083 | 787.89 Mop/s | 1.53× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 44.037 ms | 42.553 ms–49.052 ms | 0.062 | 1.16 Gop/s | 2.26× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 24.650 ms | 23.498 ms–26.800 ms | 0.052 | 2.08 Gop/s | 4.04× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 15.110 ms | 14.049 ms–16.399 ms | 0.063 | 3.39 Gop/s | 6.60× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 108.686 ms | 103.417 ms–116.104 ms | 0.046 | 471.08 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 65.218 ms | 62.743 ms–71.088 ms | 0.052 | 785.06 Mop/s | 1.67× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 43.932 ms | 38.747 ms–46.049 ms | 0.085 | 1.17 Gop/s | 2.47× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 23.154 ms | 21.031 ms–34.086 ms | 0.254 | 2.21 Gop/s | 4.69× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 13.056 ms | 12.279 ms–13.308 ms | 0.040 | 3.92 Gop/s | 8.32× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 111.758 ms | 107.318 ms–118.455 ms | 0.054 | 458.13 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 101.902 ms | 60.841 ms–113.586 ms | 0.241 | 502.45 Mop/s | 1.10× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 41.672 ms | 38.107 ms–53.396 ms | 0.171 | 1.23 Gop/s | 2.68× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 24.344 ms | 22.945 ms–25.398 ms | 0.052 | 2.10 Gop/s | 4.59× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 13.754 ms | 13.066 ms–15.897 ms | 0.093 | 3.72 Gop/s | 8.13× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=static | 110.663 ms | 102.553 ms–139.048 ms | 0.126 | 462.67 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=static | 65.859 ms | 58.944 ms–70.844 ms | 0.079 | 777.42 Mop/s | 1.68× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=static | 47.360 ms | 44.860 ms–50.652 ms | 0.052 | 1.08 Gop/s | 2.34× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=static | 26.409 ms | 23.932 ms–31.448 ms | 0.123 | 1.94 Gop/s | 4.19× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=static | 17.129 ms | 15.534 ms–18.799 ms | 0.088 | 2.99 Gop/s | 6.46× | yes |

### `runtime.fork_join`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 10000 | 1 | work_stealing | schedule=dynamic | 7.617 ms | 5.398 ms–10.250 ms | 0.250 | 1.31 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=dynamic | 16.564 ms | 15.724 ms–18.505 ms | 0.088 | 603.72 kfork_join/s | 0.46× | yes |
| medium | 10000 | 4 | work_stealing | schedule=dynamic | 58.186 ms | 55.002 ms–63.958 ms | 0.061 | 171.86 kfork_join/s | 0.13× | yes |
| medium | 10000 | 8 | work_stealing | schedule=dynamic | 138.671 ms | 136.019 ms–148.989 ms | 0.046 | 72.11 kfork_join/s | 0.05× | yes |
| medium | 10000 | 16 | work_stealing | schedule=dynamic | 320.283 ms | 315.495 ms–353.245 ms | 0.055 | 31.22 kfork_join/s | 0.02× | yes |
| medium | 10000 | 1 | work_stealing | schedule=static | 9.364 ms | 5.994 ms–13.199 ms | 0.285 | 1.07 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=static | 18.675 ms | 17.333 ms–20.499 ms | 0.082 | 535.49 kfork_join/s | 0.50× | yes |
| medium | 10000 | 4 | work_stealing | schedule=static | 57.452 ms | 55.218 ms–59.578 ms | 0.032 | 174.06 kfork_join/s | 0.16× | yes |
| medium | 10000 | 8 | work_stealing | schedule=static | 143.529 ms | 127.337 ms–149.705 ms | 0.063 | 69.67 kfork_join/s | 0.07× | yes |
| medium | 10000 | 16 | work_stealing | schedule=static | 336.041 ms | 309.316 ms–363.017 ms | 0.129 | 29.76 kfork_join/s | 0.03× | yes |

### `runtime.reduce`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 4194304 | 1 | work_stealing | schedule=dynamic | 5.122 ms | 4.999 ms–5.266 ms | 0.019 | 818.84 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=dynamic | 2.519 ms | 2.449 ms–2.663 ms | 0.037 | 1.67 Gelement/s | 2.03× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=dynamic | 1.340 ms | 1.293 ms–1.368 ms | 0.025 | 3.13 Gelement/s | 3.82× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=dynamic | 679.5 µs | 671.9 µs–716.9 µs | 0.036 | 6.17 Gelement/s | 7.54× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=dynamic | 450.5 µs | 401.4 µs–546.9 µs | 0.126 | 9.31 Gelement/s | 11.37× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=guided | 5.101 ms | 5.047 ms–5.186 ms | 0.024 | 822.19 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=guided | 2.516 ms | 2.472 ms–2.568 ms | 0.017 | 1.67 Gelement/s | 2.03× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=guided | 1.350 ms | 1.274 ms–1.433 ms | 0.060 | 3.11 Gelement/s | 3.78× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=guided | 690.6 µs | 675.4 µs–886.6 µs | 0.169 | 6.07 Gelement/s | 7.39× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=guided | 552.6 µs | 435.4 µs–620.2 µs | 0.145 | 7.59 Gelement/s | 9.23× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=recursive | 5.160 ms | 5.030 ms–5.327 ms | 0.067 | 812.80 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=recursive | 5.064 ms | 2.629 ms–5.335 ms | 0.284 | 828.24 Melement/s | 1.02× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=recursive | 1.387 ms | 1.332 ms–1.528 ms | 0.102 | 3.02 Gelement/s | 3.72× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=recursive | 726.0 µs | 693.3 µs–851.2 µs | 0.090 | 5.78 Gelement/s | 7.11× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=recursive | 490.1 µs | 459.9 µs–554.2 µs | 0.084 | 8.56 Gelement/s | 10.53× | yes |
| medium | 4194304 | 1 | work_stealing | schedule=static | 5.169 ms | 5.104 ms–5.290 ms | 0.018 | 811.39 Melement/s | – | yes |
| medium | 4194304 | 2 | work_stealing | schedule=static | 2.498 ms | 2.437 ms–2.598 ms | 0.028 | 1.68 Gelement/s | 2.07× | yes |
| medium | 4194304 | 4 | work_stealing | schedule=static | 1.329 ms | 1.274 ms–1.378 ms | 0.045 | 3.16 Gelement/s | 3.89× | yes |
| medium | 4194304 | 8 | work_stealing | schedule=static | 710.2 µs | 691.0 µs–831.3 µs | 0.079 | 5.91 Gelement/s | 7.28× | yes |
| medium | 4194304 | 16 | work_stealing | schedule=static | 700.1 µs | 673.8 µs–742.6 µs | 0.049 | 5.99 Gelement/s | 7.38× | yes |

### `runtime.task_graph`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 16384 | 1 | work_stealing | – | 12.063 ms | 9.338 ms–13.802 ms | 0.150 | 1.36 Mnode/s | – | yes |
| medium | 16384 | 2 | work_stealing | – | 8.930 ms | 8.238 ms–9.584 ms | 0.066 | 1.83 Mnode/s | 1.35× | yes |
| medium | 16384 | 4 | work_stealing | – | 6.307 ms | 5.492 ms–6.965 ms | 0.096 | 2.60 Mnode/s | 1.91× | yes |
| medium | 16384 | 8 | work_stealing | – | 5.246 ms | 5.002 ms–5.544 ms | 0.045 | 3.12 Mnode/s | 2.30× | yes |
| medium | 16384 | 16 | work_stealing | – | 6.053 ms | 5.373 ms–6.941 ms | 0.109 | 2.71 Mnode/s | 1.99× | yes |

### `runtime.task_overhead`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 100000 | 1 | work_stealing | – | 71.991 ms | 64.981 ms–74.609 ms | 0.058 | 1.39 Mtask/s | – | yes |
| medium | 100000 | 2 | work_stealing | – | 89.929 ms | 88.713 ms–91.879 ms | 0.018 | 1.11 Mtask/s | 0.80× | yes |
| medium | 100000 | 4 | work_stealing | – | 108.123 ms | 103.624 ms–119.300 ms | 0.069 | 924.88 ktask/s | 0.67× | yes |
| medium | 100000 | 8 | work_stealing | – | 120.956 ms | 117.438 ms–124.088 ms | 0.035 | 826.75 ktask/s | 0.60× | yes |
| medium | 100000 | 16 | work_stealing | – | 135.022 ms | 129.997 ms–137.769 ms | 0.031 | 740.62 ktask/s | 0.53× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
