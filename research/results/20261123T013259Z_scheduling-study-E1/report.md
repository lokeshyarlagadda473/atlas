# AtlasBench report: scheduling-study-E1

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-23T01:35:48Z |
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

### `research.irregular_loop`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 120.410 ms | 111.583 ms–125.424 ms | 0.056 | 430.01 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 80.427 ms | 74.753 ms–91.134 ms | 0.082 | 643.78 Mop/s | 1.50× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 39.229 ms | 37.370 ms–41.944 ms | 0.051 | 1.32 Gop/s | 3.07× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 20.548 ms | 19.257 ms–21.346 ms | 0.041 | 2.52 Gop/s | 5.86× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 11.350 ms | 11.113 ms–12.003 ms | 0.036 | 4.56 Gop/s | 10.61× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 138.915 ms | 133.787 ms–167.729 ms | 0.113 | 372.72 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 69.366 ms | 61.825 ms–80.899 ms | 0.115 | 746.43 Mop/s | 2.00× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 43.125 ms | 40.489 ms–45.460 ms | 0.047 | 1.20 Gop/s | 3.22× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 20.709 ms | 19.012 ms–21.362 ms | 0.051 | 2.50 Gop/s | 6.71× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 12.118 ms | 11.098 ms–12.995 ms | 0.064 | 4.27 Gop/s | 11.46× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 124.088 ms | 116.977 ms–137.334 ms | 0.076 | 417.26 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 75.302 ms | 68.287 ms–85.912 ms | 0.094 | 687.59 Mop/s | 1.65× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 40.001 ms | 37.154 ms–43.315 ms | 0.074 | 1.29 Gop/s | 3.10× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 22.524 ms | 20.970 ms–23.634 ms | 0.057 | 2.30 Gop/s | 5.51× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 14.393 ms | 12.469 ms–15.064 ms | 0.078 | 3.60 Gop/s | 8.62× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 118.961 ms | 108.666 ms–131.551 ms | 0.110 | 435.24 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 77.194 ms | 70.077 ms–83.541 ms | 0.079 | 670.74 Mop/s | 1.54× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 40.026 ms | 36.673 ms–44.030 ms | 0.084 | 1.29 Gop/s | 2.97× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 23.470 ms | 22.576 ms–25.254 ms | 0.051 | 2.21 Gop/s | 5.07× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 15.646 ms | 14.361 ms–17.125 ms | 0.090 | 3.31 Gop/s | 7.60× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 119.302 ms | 114.543 ms–130.580 ms | 0.055 | 434.00 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 73.145 ms | 65.395 ms–79.146 ms | 0.075 | 707.87 Mop/s | 1.63× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 41.326 ms | 38.423 ms–42.687 ms | 0.052 | 1.25 Gop/s | 2.89× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 22.510 ms | 20.974 ms–28.385 ms | 0.133 | 2.30 Gop/s | 5.30× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 13.097 ms | 12.390 ms–13.763 ms | 0.044 | 3.95 Gop/s | 9.11× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 123.230 ms | 117.294 ms–125.415 ms | 0.038 | 420.17 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 71.308 ms | 64.680 ms–79.904 ms | 0.093 | 726.10 Mop/s | 1.73× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 41.369 ms | 38.890 ms–44.750 ms | 0.070 | 1.25 Gop/s | 2.98× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 21.048 ms | 20.546 ms–22.224 ms | 0.040 | 2.46 Gop/s | 5.85× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 12.098 ms | 11.663 ms–12.640 ms | 0.037 | 4.28 Gop/s | 10.19× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 125.108 ms | 117.121 ms–142.033 ms | 0.087 | 413.86 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 73.330 ms | 67.902 ms–78.677 ms | 0.065 | 706.08 Mop/s | 1.71× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 42.345 ms | 40.123 ms–45.767 ms | 0.053 | 1.22 Gop/s | 2.95× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 21.275 ms | 20.005 ms–22.546 ms | 0.056 | 2.43 Gop/s | 5.88× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 14.016 ms | 12.298 ms–15.356 ms | 0.095 | 3.69 Gop/s | 8.93× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 114.524 ms | 108.702 ms–144.007 ms | 0.132 | 452.11 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 74.830 ms | 69.486 ms–83.802 ms | 0.084 | 691.93 Mop/s | 1.53× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 39.581 ms | 37.315 ms–43.023 ms | 0.058 | 1.31 Gop/s | 2.89× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 22.693 ms | 20.635 ms–23.617 ms | 0.061 | 2.28 Gop/s | 5.05× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 15.377 ms | 14.480 ms–18.853 ms | 0.109 | 3.37 Gop/s | 7.45× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=dynamic | 117.808 ms | 111.055 ms–131.956 ms | 0.086 | 435.45 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=dynamic | 70.639 ms | 57.924 ms–78.312 ms | 0.108 | 726.23 Mop/s | 1.67× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=dynamic | 37.718 ms | 35.330 ms–39.428 ms | 0.048 | 1.36 Gop/s | 3.12× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=dynamic | 20.704 ms | 19.848 ms–21.405 ms | 0.033 | 2.48 Gop/s | 5.69× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=dynamic | 12.076 ms | 11.215 ms–13.353 ms | 0.078 | 4.25 Gop/s | 9.76× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=guided | 125.596 ms | 114.017 ms–177.403 ms | 0.195 | 408.45 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=guided | 74.973 ms | 67.577 ms–87.829 ms | 0.111 | 684.24 Mop/s | 1.68× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=guided | 41.266 ms | 39.727 ms–45.016 ms | 0.060 | 1.24 Gop/s | 3.04× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=guided | 20.339 ms | 19.042 ms–21.396 ms | 0.055 | 2.52 Gop/s | 6.18× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=guided | 13.175 ms | 11.598 ms–14.497 ms | 0.091 | 3.89 Gop/s | 9.53× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=recursive | 121.169 ms | 109.621 ms–140.659 ms | 0.123 | 423.37 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=recursive | 76.084 ms | 67.334 ms–82.694 ms | 0.094 | 674.25 Mop/s | 1.59× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=recursive | 39.626 ms | 35.825 ms–45.606 ms | 0.103 | 1.29 Gop/s | 3.06× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=recursive | 20.773 ms | 20.200 ms–21.547 ms | 0.025 | 2.47 Gop/s | 5.83× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=recursive | 13.271 ms | 12.276 ms–14.219 ms | 0.061 | 3.87 Gop/s | 9.13× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=static | 117.664 ms | 112.592 ms–134.571 ms | 0.078 | 435.99 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=static | 72.711 ms | 67.782 ms–87.772 ms | 0.129 | 705.53 Mop/s | 1.62× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=static | 39.861 ms | 38.089 ms–43.084 ms | 0.054 | 1.29 Gop/s | 2.95× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=static | 23.252 ms | 21.837 ms–24.056 ms | 0.044 | 2.21 Gop/s | 5.06× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=static | 13.797 ms | 12.933 ms–14.475 ms | 0.049 | 3.72 Gop/s | 8.53× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 134.473 ms | 119.257 ms–148.264 ms | 0.093 | 381.49 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 78.422 ms | 73.140 ms–96.558 ms | 0.116 | 654.15 Mop/s | 1.71× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 41.293 ms | 40.478 ms–43.543 ms | 0.044 | 1.24 Gop/s | 3.26× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 22.052 ms | 20.832 ms–23.956 ms | 0.063 | 2.33 Gop/s | 6.10× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 13.109 ms | 12.652 ms–13.446 ms | 0.031 | 3.91 Gop/s | 10.26× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=guided | 116.466 ms | 109.222 ms–119.038 ms | 0.046 | 440.47 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=guided | 73.737 ms | 69.958 ms–84.976 ms | 0.083 | 695.71 Mop/s | 1.58× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=guided | 41.682 ms | 37.122 ms–46.367 ms | 0.094 | 1.23 Gop/s | 2.79× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=guided | 21.486 ms | 20.427 ms–22.498 ms | 0.047 | 2.39 Gop/s | 5.42× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=guided | 12.431 ms | 11.458 ms–13.150 ms | 0.059 | 4.13 Gop/s | 9.37× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=recursive | 140.251 ms | 122.944 ms–168.389 ms | 0.131 | 365.77 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=recursive | 84.823 ms | 77.893 ms–95.282 ms | 0.101 | 604.78 Mop/s | 1.65× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=recursive | 47.405 ms | 43.377 ms–51.749 ms | 0.079 | 1.08 Gop/s | 2.96× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=recursive | 21.235 ms | 19.875 ms–23.220 ms | 0.066 | 2.42 Gop/s | 6.60× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=recursive | 14.950 ms | 14.497 ms–16.299 ms | 0.063 | 3.43 Gop/s | 9.38× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=static | 127.528 ms | 121.747 ms–136.476 ms | 0.060 | 402.26 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=static | 104.475 ms | 83.618 ms–120.685 ms | 0.143 | 491.02 Mop/s | 1.22× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=static | 63.982 ms | 59.413 ms–74.207 ms | 0.092 | 801.78 Mop/s | 1.99× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=static | 39.844 ms | 36.890 ms–43.820 ms | 0.073 | 1.29 Gop/s | 3.20× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=static | 21.010 ms | 20.467 ms–22.145 ms | 0.052 | 2.44 Gop/s | 6.07× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 169.371 ms | 152.637 ms–184.337 ms | 0.077 | 302.29 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 72.912 ms | 67.590 ms–76.594 ms | 0.054 | 702.22 Mop/s | 2.32× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 38.200 ms | 36.402 ms–41.902 ms | 0.067 | 1.34 Gop/s | 4.43× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 20.119 ms | 19.292 ms–21.310 ms | 0.045 | 2.54 Gop/s | 8.42× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 11.955 ms | 11.375 ms–12.410 ms | 0.043 | 4.28 Gop/s | 14.17× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=guided | 121.669 ms | 118.741 ms–126.346 ms | 0.026 | 420.81 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=guided | 70.930 ms | 63.504 ms–81.234 ms | 0.143 | 721.84 Mop/s | 1.72× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=guided | 38.172 ms | 35.206 ms–39.980 ms | 0.052 | 1.34 Gop/s | 3.19× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=guided | 21.583 ms | 19.318 ms–26.945 ms | 0.145 | 2.37 Gop/s | 5.64× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=guided | 11.586 ms | 11.030 ms–12.319 ms | 0.056 | 4.42 Gop/s | 10.50× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=recursive | 129.666 ms | 122.651 ms–148.922 ms | 0.092 | 394.86 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=recursive | 73.757 ms | 68.749 ms–84.684 ms | 0.088 | 694.17 Mop/s | 1.76× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=recursive | 40.452 ms | 38.602 ms–42.862 ms | 0.079 | 1.27 Gop/s | 3.21× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=recursive | 23.398 ms | 22.332 ms–24.830 ms | 0.061 | 2.19 Gop/s | 5.54× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=recursive | 12.213 ms | 11.530 ms–13.140 ms | 0.053 | 4.19 Gop/s | 10.62× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=static | 129.539 ms | 118.759 ms–153.006 ms | 0.097 | 395.25 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=static | 72.080 ms | 65.436 ms–75.767 ms | 0.058 | 710.32 Mop/s | 1.80× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=static | 39.573 ms | 38.236 ms–43.078 ms | 0.055 | 1.29 Gop/s | 3.27× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=static | 21.662 ms | 21.261 ms–22.378 ms | 0.020 | 2.36 Gop/s | 5.98× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=static | 12.308 ms | 11.324 ms–14.474 ms | 0.102 | 4.16 Gop/s | 10.52× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 139.477 ms | 119.855 ms–152.416 ms | 0.102 | 367.08 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 71.837 ms | 68.705 ms–77.610 ms | 0.067 | 712.73 Mop/s | 1.94× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 37.843 ms | 35.869 ms–39.770 ms | 0.048 | 1.35 Gop/s | 3.69× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 21.885 ms | 20.886 ms–22.610 ms | 0.034 | 2.34 Gop/s | 6.37× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 11.685 ms | 11.440 ms–12.358 ms | 0.037 | 4.38 Gop/s | 11.94× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=guided | 132.949 ms | 125.937 ms–143.680 ms | 0.050 | 385.11 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=guided | 74.766 ms | 70.351 ms–79.848 ms | 0.077 | 684.80 Mop/s | 1.78× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=guided | 39.998 ms | 35.412 ms–43.639 ms | 0.088 | 1.28 Gop/s | 3.32× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=guided | 20.807 ms | 19.829 ms–21.654 ms | 0.039 | 2.46 Gop/s | 6.39× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=guided | 11.868 ms | 11.535 ms–12.459 ms | 0.036 | 4.31 Gop/s | 11.20× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 125.817 ms | 117.062 ms–139.234 ms | 0.078 | 406.94 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 74.577 ms | 67.783 ms–77.841 ms | 0.067 | 686.54 Mop/s | 1.69× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 39.771 ms | 38.808 ms–41.663 ms | 0.032 | 1.29 Gop/s | 3.16× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 26.121 ms | 25.014 ms–32.483 ms | 0.110 | 1.96 Gop/s | 4.82× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 12.423 ms | 11.753 ms–13.030 ms | 0.043 | 4.12 Gop/s | 10.13× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=static | 131.765 ms | 124.173 ms–147.873 ms | 0.077 | 388.57 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=static | 70.374 ms | 64.199 ms–78.484 ms | 0.083 | 727.54 Mop/s | 1.87× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=static | 38.553 ms | 36.592 ms–41.663 ms | 0.064 | 1.33 Gop/s | 3.42× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=static | 22.444 ms | 20.942 ms–23.398 ms | 0.049 | 2.28 Gop/s | 5.87× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=static | 12.468 ms | 11.616 ms–14.556 ms | 0.099 | 4.11 Gop/s | 10.57× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 132.705 ms | 125.333 ms–148.667 ms | 0.074 | 390.17 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 78.416 ms | 72.428 ms–79.776 ms | 0.043 | 660.29 Mop/s | 1.69× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 38.155 ms | 35.739 ms–42.890 ms | 0.073 | 1.36 Gop/s | 3.48× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 21.892 ms | 21.466 ms–23.495 ms | 0.037 | 2.37 Gop/s | 6.06× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 13.551 ms | 13.043 ms–15.878 ms | 0.083 | 3.82 Gop/s | 9.79× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 131.478 ms | 116.717 ms–150.312 ms | 0.096 | 393.81 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 79.140 ms | 71.840 ms–83.983 ms | 0.067 | 654.24 Mop/s | 1.66× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 40.263 ms | 38.268 ms–41.791 ms | 0.033 | 1.29 Gop/s | 3.27× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 21.534 ms | 21.336 ms–22.407 ms | 0.020 | 2.40 Gop/s | 6.11× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 12.718 ms | 12.318 ms–13.646 ms | 0.047 | 4.07 Gop/s | 10.34× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 147.824 ms | 133.609 ms–165.768 ms | 0.087 | 350.26 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 74.277 ms | 68.671 ms–78.309 ms | 0.072 | 697.08 Mop/s | 1.99× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 41.963 ms | 39.689 ms–42.480 ms | 0.033 | 1.23 Gop/s | 3.52× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 20.884 ms | 20.502 ms–22.718 ms | 0.060 | 2.48 Gop/s | 7.08× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 13.422 ms | 11.919 ms–16.063 ms | 0.123 | 3.86 Gop/s | 11.01× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 137.832 ms | 123.732 ms–142.779 ms | 0.059 | 375.65 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 75.504 ms | 70.304 ms–81.332 ms | 0.063 | 685.75 Mop/s | 1.83× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 52.621 ms | 46.731 ms–55.288 ms | 0.067 | 983.95 Mop/s | 2.62× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 24.664 ms | 23.912 ms–27.817 ms | 0.069 | 2.10 Gop/s | 5.59× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 17.812 ms | 15.463 ms–20.131 ms | 0.104 | 2.91 Gop/s | 7.74× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 146.977 ms | 140.268 ms–155.466 ms | 0.053 | 352.28 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 77.573 ms | 71.386 ms–81.692 ms | 0.065 | 667.46 Mop/s | 1.89× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 44.529 ms | 41.938 ms–50.690 ms | 0.093 | 1.16 Gop/s | 3.30× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 25.820 ms | 23.465 ms–27.606 ms | 0.067 | 2.01 Gop/s | 5.69× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 13.499 ms | 12.575 ms–14.424 ms | 0.051 | 3.84 Gop/s | 10.89× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 124.060 ms | 118.290 ms–132.562 ms | 0.046 | 417.35 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 72.688 ms | 70.520 ms–83.032 ms | 0.101 | 712.31 Mop/s | 1.71× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 40.900 ms | 38.312 ms–42.458 ms | 0.049 | 1.27 Gop/s | 3.03× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 22.603 ms | 22.024 ms–23.840 ms | 0.037 | 2.29 Gop/s | 5.49× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 14.774 ms | 14.079 ms–15.648 ms | 0.039 | 3.50 Gop/s | 8.40× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 130.422 ms | 124.417 ms–150.596 ms | 0.112 | 397.00 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 74.168 ms | 71.339 ms–85.380 ms | 0.080 | 698.10 Mop/s | 1.76× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 43.455 ms | 41.249 ms–45.561 ms | 0.043 | 1.19 Gop/s | 3.00× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 22.481 ms | 21.438 ms–24.144 ms | 0.052 | 2.30 Gop/s | 5.80× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 13.119 ms | 12.426 ms–15.823 ms | 0.103 | 3.95 Gop/s | 9.94× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 137.570 ms | 123.462 ms–155.652 ms | 0.092 | 376.37 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 85.141 ms | 76.887 ms–93.763 ms | 0.073 | 608.14 Mop/s | 1.62× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 43.646 ms | 40.190 ms–46.056 ms | 0.064 | 1.19 Gop/s | 3.15× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 25.879 ms | 23.302 ms–26.933 ms | 0.074 | 2.00 Gop/s | 5.32× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 16.224 ms | 15.741 ms–19.083 ms | 0.092 | 3.19 Gop/s | 8.48× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 126.567 ms | 119.387 ms–135.335 ms | 0.069 | 405.32 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 76.518 ms | 72.634 ms–82.497 ms | 0.053 | 670.43 Mop/s | 1.65× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 40.421 ms | 38.086 ms–41.992 ms | 0.041 | 1.27 Gop/s | 3.13× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 20.843 ms | 20.472 ms–22.248 ms | 0.036 | 2.46 Gop/s | 6.07× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 11.960 ms | 11.380 ms–12.736 ms | 0.045 | 4.29 Gop/s | 10.58× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=guided | 129.585 ms | 123.061 ms–133.276 ms | 0.036 | 395.88 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=guided | 94.166 ms | 89.487 ms–103.820 ms | 0.068 | 544.78 Mop/s | 1.38× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=guided | 40.097 ms | 38.753 ms–41.527 ms | 0.039 | 1.28 Gop/s | 3.23× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=guided | 20.908 ms | 18.778 ms–21.694 ms | 0.063 | 2.45 Gop/s | 6.20× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=guided | 13.933 ms | 11.833 ms–14.856 ms | 0.091 | 3.68 Gop/s | 9.30× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=recursive | 134.429 ms | 127.724 ms–156.417 ms | 0.120 | 381.61 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=recursive | 78.402 ms | 69.705 ms–86.405 ms | 0.095 | 654.32 Mop/s | 1.71× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=recursive | 41.597 ms | 39.723 ms–45.411 ms | 0.066 | 1.23 Gop/s | 3.23× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=recursive | 20.789 ms | 20.001 ms–22.144 ms | 0.046 | 2.47 Gop/s | 6.47× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=recursive | 12.300 ms | 11.843 ms–12.764 ms | 0.041 | 4.17 Gop/s | 10.93× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=static | 127.883 ms | 124.185 ms–138.050 ms | 0.042 | 401.15 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=static | 88.873 ms | 79.912 ms–93.985 ms | 0.086 | 577.23 Mop/s | 1.44× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=static | 41.236 ms | 39.720 ms–42.549 ms | 0.032 | 1.24 Gop/s | 3.10× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=static | 22.627 ms | 20.334 ms–23.404 ms | 0.053 | 2.27 Gop/s | 5.65× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=static | 15.757 ms | 12.913 ms–16.833 ms | 0.100 | 3.26 Gop/s | 8.12× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 121.740 ms | 116.957 ms–139.594 ms | 0.081 | 421.39 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 79.016 ms | 74.146 ms–85.562 ms | 0.060 | 649.23 Mop/s | 1.54× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 40.413 ms | 39.437 ms–44.994 ms | 0.068 | 1.27 Gop/s | 3.01× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 23.630 ms | 21.914 ms–25.228 ms | 0.057 | 2.17 Gop/s | 5.15× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 13.659 ms | 12.609 ms–15.452 ms | 0.082 | 3.76 Gop/s | 8.91× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=guided | 123.602 ms | 118.019 ms–145.977 ms | 0.134 | 415.04 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=guided | 86.697 ms | 77.422 ms–99.981 ms | 0.107 | 591.71 Mop/s | 1.43× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=guided | 42.510 ms | 40.047 ms–44.011 ms | 0.042 | 1.21 Gop/s | 2.91× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=guided | 23.116 ms | 22.192 ms–24.017 ms | 0.036 | 2.22 Gop/s | 5.35× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=guided | 14.397 ms | 13.498 ms–15.582 ms | 0.072 | 3.56 Gop/s | 8.59× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 139.781 ms | 119.480 ms–149.101 ms | 0.097 | 367.00 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 94.918 ms | 88.442 ms–111.332 ms | 0.105 | 540.46 Mop/s | 1.47× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 43.406 ms | 39.440 ms–45.737 ms | 0.073 | 1.18 Gop/s | 3.22× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 21.773 ms | 20.818 ms–23.065 ms | 0.046 | 2.36 Gop/s | 6.42× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 13.117 ms | 12.103 ms–13.858 ms | 0.069 | 3.91 Gop/s | 10.66× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=static | 121.252 ms | 116.599 ms–135.015 ms | 0.060 | 423.08 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=static | 143.052 ms | 126.433 ms–155.936 ms | 0.086 | 358.61 Mop/s | 0.85× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=static | 65.476 ms | 58.468 ms–69.323 ms | 0.083 | 783.48 Mop/s | 1.85× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=static | 38.285 ms | 35.197 ms–42.975 ms | 0.087 | 1.34 Gop/s | 3.17× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=static | 22.166 ms | 19.536 ms–23.216 ms | 0.068 | 2.31 Gop/s | 5.47× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 127.141 ms | 121.802 ms–136.498 ms | 0.047 | 402.70 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 79.216 ms | 70.837 ms–90.700 ms | 0.120 | 646.33 Mop/s | 1.60× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 41.201 ms | 38.802 ms–43.086 ms | 0.057 | 1.24 Gop/s | 3.09× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 20.481 ms | 19.829 ms–21.586 ms | 0.049 | 2.50 Gop/s | 6.21× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 11.615 ms | 11.323 ms–12.476 ms | 0.038 | 4.41 Gop/s | 10.95× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=guided | 127.297 ms | 119.478 ms–136.780 ms | 0.054 | 402.21 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=guided | 76.315 ms | 70.028 ms–88.050 ms | 0.104 | 670.90 Mop/s | 1.67× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=guided | 39.702 ms | 37.228 ms–40.660 ms | 0.034 | 1.29 Gop/s | 3.21× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=guided | 19.916 ms | 18.552 ms–21.064 ms | 0.054 | 2.57 Gop/s | 6.39× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=guided | 13.178 ms | 12.502 ms–14.109 ms | 0.054 | 3.89 Gop/s | 9.66× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 137.646 ms | 131.247 ms–155.735 ms | 0.104 | 371.97 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 99.427 ms | 96.754 ms–106.285 ms | 0.043 | 514.95 Mop/s | 1.38× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 40.912 ms | 37.955 ms–44.896 ms | 0.076 | 1.25 Gop/s | 3.36× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 20.519 ms | 19.893 ms–21.815 ms | 0.040 | 2.50 Gop/s | 6.71× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 12.231 ms | 11.621 ms–13.059 ms | 0.065 | 4.19 Gop/s | 11.25× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=static | 104.728 ms | 101.008 ms–118.220 ms | 0.078 | 488.89 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=static | 87.972 ms | 72.856 ms–97.206 ms | 0.117 | 582.00 Mop/s | 1.19× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=static | 46.952 ms | 40.651 ms–48.497 ms | 0.092 | 1.09 Gop/s | 2.23× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=static | 22.883 ms | 21.302 ms–23.313 ms | 0.041 | 2.24 Gop/s | 4.58× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=static | 15.084 ms | 13.838 ms–17.553 ms | 0.109 | 3.39 Gop/s | 6.94× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 129.930 ms | 118.034 ms–136.916 ms | 0.091 | 394.06 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 83.346 ms | 78.984 ms–97.440 ms | 0.104 | 614.31 Mop/s | 1.56× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 40.447 ms | 38.516 ms–42.543 ms | 0.044 | 1.27 Gop/s | 3.21× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 21.194 ms | 20.094 ms–22.572 ms | 0.053 | 2.42 Gop/s | 6.13× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 13.223 ms | 12.673 ms–14.344 ms | 0.065 | 3.87 Gop/s | 9.83× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 138.555 ms | 132.700 ms–150.149 ms | 0.055 | 369.53 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 83.538 ms | 82.133 ms–93.133 ms | 0.079 | 612.90 Mop/s | 1.66× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 40.906 ms | 37.434 ms–41.830 ms | 0.047 | 1.25 Gop/s | 3.39× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 21.047 ms | 20.333 ms–21.582 ms | 0.028 | 2.43 Gop/s | 6.58× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 13.777 ms | 12.888 ms–14.612 ms | 0.060 | 3.72 Gop/s | 10.06× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 128.569 ms | 123.490 ms–138.443 ms | 0.046 | 398.23 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 79.942 ms | 76.636 ms–83.478 ms | 0.045 | 640.46 Mop/s | 1.61× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 43.923 ms | 42.321 ms–51.229 ms | 0.082 | 1.17 Gop/s | 2.93× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 20.965 ms | 20.085 ms–22.239 ms | 0.056 | 2.44 Gop/s | 6.13× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 12.532 ms | 12.142 ms–13.692 ms | 0.069 | 4.09 Gop/s | 10.26× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=static | 108.617 ms | 96.657 ms–124.142 ms | 0.106 | 471.38 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=static | 85.885 ms | 74.757 ms–89.264 ms | 0.079 | 596.15 Mop/s | 1.26× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=static | 43.035 ms | 41.631 ms–45.683 ms | 0.050 | 1.19 Gop/s | 2.52× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=static | 22.813 ms | 21.484 ms–23.071 ms | 0.034 | 2.24 Gop/s | 4.76× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=static | 13.562 ms | 12.397 ms–15.036 ms | 0.075 | 3.78 Gop/s | 8.01× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
