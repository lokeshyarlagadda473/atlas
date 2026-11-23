# AtlasBench report: scheduling-study-E1

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-23T01:20:11Z |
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
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 149.258 ms | 134.724 ms–164.104 ms | 0.085 | 346.90 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 86.877 ms | 80.025 ms–91.426 ms | 0.071 | 595.98 Mop/s | 1.72× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 45.051 ms | 41.077 ms–48.922 ms | 0.075 | 1.15 Gop/s | 3.31× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 19.731 ms | 17.980 ms–20.136 ms | 0.052 | 2.62 Gop/s | 7.56× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 11.802 ms | 11.274 ms–12.331 ms | 0.062 | 4.39 Gop/s | 12.65× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 132.723 ms | 124.225 ms–142.822 ms | 0.059 | 390.11 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 92.578 ms | 85.334 ms–101.093 ms | 0.073 | 559.28 Mop/s | 1.43× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 40.219 ms | 36.264 ms–42.617 ms | 0.084 | 1.29 Gop/s | 3.30× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 19.734 ms | 18.283 ms–20.468 ms | 0.047 | 2.62 Gop/s | 6.73× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 13.665 ms | 13.448 ms–18.773 ms | 0.230 | 3.79 Gop/s | 9.71× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 137.651 ms | 133.944 ms–147.830 ms | 0.054 | 376.15 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 168.336 ms | 156.871 ms–190.352 ms | 0.093 | 307.58 Mop/s | 0.82× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 47.594 ms | 42.958 ms–52.229 ms | 0.099 | 1.09 Gop/s | 2.89× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 22.029 ms | 20.401 ms–25.181 ms | 0.094 | 2.35 Gop/s | 6.25× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 14.814 ms | 12.776 ms–15.641 ms | 0.086 | 3.50 Gop/s | 9.29× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 132.843 ms | 128.388 ms–140.975 ms | 0.047 | 389.76 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 75.101 ms | 70.388 ms–81.995 ms | 0.062 | 689.43 Mop/s | 1.77× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 46.353 ms | 40.199 ms–51.070 ms | 0.119 | 1.12 Gop/s | 2.87× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 22.816 ms | 21.179 ms–24.331 ms | 0.061 | 2.27 Gop/s | 5.82× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 14.722 ms | 13.445 ms–16.527 ms | 0.093 | 3.52 Gop/s | 9.02× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 141.207 ms | 127.270 ms–152.245 ms | 0.077 | 366.67 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 81.307 ms | 77.248 ms–90.236 ms | 0.093 | 636.81 Mop/s | 1.74× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 45.160 ms | 37.955 ms–46.658 ms | 0.094 | 1.15 Gop/s | 3.13× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 21.716 ms | 20.728 ms–22.546 ms | 0.036 | 2.38 Gop/s | 6.50× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 13.346 ms | 12.083 ms–13.976 ms | 0.060 | 3.88 Gop/s | 10.58× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 134.036 ms | 122.529 ms–142.907 ms | 0.078 | 386.29 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 95.321 ms | 88.669 ms–108.658 ms | 0.086 | 543.18 Mop/s | 1.41× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 40.457 ms | 37.744 ms–41.332 ms | 0.048 | 1.28 Gop/s | 3.31× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 19.991 ms | 19.169 ms–22.010 ms | 0.058 | 2.59 Gop/s | 6.70× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 12.772 ms | 12.040 ms–13.611 ms | 0.069 | 4.05 Gop/s | 10.49× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 141.601 ms | 134.798 ms–154.193 ms | 0.061 | 365.65 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 134.630 ms | 93.611 ms–170.462 ms | 0.222 | 384.59 Mop/s | 1.05× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 41.411 ms | 38.683 ms–50.705 ms | 0.136 | 1.25 Gop/s | 3.42× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 21.345 ms | 19.004 ms–23.040 ms | 0.096 | 2.43 Gop/s | 6.63× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 13.679 ms | 12.155 ms–15.197 ms | 0.097 | 3.79 Gop/s | 10.35× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 118.301 ms | 110.998 ms–131.218 ms | 0.102 | 437.67 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 71.572 ms | 67.460 ms–77.160 ms | 0.061 | 723.43 Mop/s | 1.65× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 47.689 ms | 38.767 ms–50.189 ms | 0.110 | 1.09 Gop/s | 2.48× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 22.508 ms | 20.068 ms–24.352 ms | 0.079 | 2.30 Gop/s | 5.26× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 14.518 ms | 13.863 ms–15.957 ms | 0.061 | 3.57 Gop/s | 8.15× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=dynamic | 129.790 ms | 114.486 ms–141.213 ms | 0.084 | 395.25 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=dynamic | 71.710 ms | 65.993 ms–78.062 ms | 0.079 | 715.38 Mop/s | 1.81× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=dynamic | 37.850 ms | 36.766 ms–39.811 ms | 0.048 | 1.36 Gop/s | 3.43× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=dynamic | 20.068 ms | 18.938 ms–20.904 ms | 0.043 | 2.56 Gop/s | 6.47× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=dynamic | 12.376 ms | 11.741 ms–12.989 ms | 0.045 | 4.15 Gop/s | 10.49× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=guided | 119.659 ms | 115.621 ms–128.878 ms | 0.053 | 428.72 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=guided | 74.773 ms | 68.983 ms–78.734 ms | 0.060 | 686.07 Mop/s | 1.60× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=guided | 40.153 ms | 38.183 ms–41.780 ms | 0.046 | 1.28 Gop/s | 2.98× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=guided | 20.123 ms | 19.438 ms–21.078 ms | 0.038 | 2.55 Gop/s | 5.95× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=guided | 12.825 ms | 12.379 ms–13.092 ms | 0.025 | 4.00 Gop/s | 9.33× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=recursive | 119.555 ms | 112.424 ms–123.534 ms | 0.051 | 429.09 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=recursive | 130.420 ms | 107.926 ms–156.429 ms | 0.199 | 393.34 Mop/s | 0.92× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=recursive | 53.052 ms | 39.543 ms–58.816 ms | 0.181 | 966.97 Mop/s | 2.25× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=recursive | 22.531 ms | 20.298 ms–23.409 ms | 0.064 | 2.28 Gop/s | 5.31× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=recursive | 12.418 ms | 11.686 ms–13.254 ms | 0.050 | 4.13 Gop/s | 9.63× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=static | 131.118 ms | 118.456 ms–151.124 ms | 0.114 | 391.25 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=static | 71.656 ms | 64.993 ms–88.617 ms | 0.137 | 715.91 Mop/s | 1.83× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=static | 42.283 ms | 40.658 ms–48.470 ms | 0.098 | 1.21 Gop/s | 3.10× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=static | 20.899 ms | 20.366 ms–21.480 ms | 0.024 | 2.45 Gop/s | 6.27× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=static | 14.377 ms | 12.875 ms–17.786 ms | 0.131 | 3.57 Gop/s | 9.12× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 133.650 ms | 122.015 ms–142.632 ms | 0.093 | 383.84 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 76.443 ms | 66.800 ms–83.112 ms | 0.092 | 671.08 Mop/s | 1.75× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 43.858 ms | 41.195 ms–47.338 ms | 0.064 | 1.17 Gop/s | 3.05× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 20.649 ms | 19.781 ms–22.025 ms | 0.043 | 2.48 Gop/s | 6.47× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 13.749 ms | 13.324 ms–14.569 ms | 0.044 | 3.73 Gop/s | 9.72× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=guided | 122.672 ms | 115.960 ms–144.958 ms | 0.095 | 418.19 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=guided | 76.665 ms | 72.514 ms–92.077 ms | 0.099 | 669.14 Mop/s | 1.60× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=guided | 41.585 ms | 39.696 ms–43.624 ms | 0.050 | 1.23 Gop/s | 2.95× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=guided | 20.727 ms | 20.039 ms–21.708 ms | 0.036 | 2.48 Gop/s | 5.92× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=guided | 13.339 ms | 12.939 ms–13.984 ms | 0.031 | 3.85 Gop/s | 9.20× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=recursive | 114.605 ms | 108.201 ms–123.783 ms | 0.067 | 447.62 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=recursive | 115.493 ms | 112.898 ms–126.343 ms | 0.056 | 444.18 Mop/s | 0.99× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=recursive | 41.654 ms | 39.218 ms–49.102 ms | 0.118 | 1.23 Gop/s | 2.75× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=recursive | 21.437 ms | 19.896 ms–23.677 ms | 0.079 | 2.39 Gop/s | 5.35× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=recursive | 11.946 ms | 11.678 ms–12.966 ms | 0.058 | 4.29 Gop/s | 9.59× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=static | 110.806 ms | 102.149 ms–115.739 ms | 0.057 | 462.97 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=static | 93.065 ms | 85.947 ms–98.261 ms | 0.070 | 551.23 Mop/s | 1.19× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=static | 72.553 ms | 66.768 ms–78.403 ms | 0.089 | 707.07 Mop/s | 1.53× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=static | 39.032 ms | 34.405 ms–44.480 ms | 0.107 | 1.31 Gop/s | 2.84× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=static | 22.210 ms | 21.007 ms–23.619 ms | 0.051 | 2.31 Gop/s | 4.99× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 103.705 ms | 99.728 ms–112.089 ms | 0.055 | 493.71 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 60.352 ms | 57.747 ms–69.242 ms | 0.077 | 848.35 Mop/s | 1.72× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 40.417 ms | 35.919 ms–41.367 ms | 0.057 | 1.27 Gop/s | 2.57× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 22.702 ms | 22.006 ms–23.622 ms | 0.036 | 2.26 Gop/s | 4.57× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 12.751 ms | 12.167 ms–13.990 ms | 0.059 | 4.02 Gop/s | 8.13× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=guided | 117.043 ms | 108.352 ms–130.471 ms | 0.081 | 437.45 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=guided | 68.688 ms | 58.404 ms–77.852 ms | 0.108 | 745.40 Mop/s | 1.70× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=guided | 41.418 ms | 38.027 ms–43.391 ms | 0.062 | 1.24 Gop/s | 2.83× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=guided | 20.261 ms | 18.851 ms–21.480 ms | 0.052 | 2.53 Gop/s | 5.78× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=guided | 13.495 ms | 13.050 ms–14.172 ms | 0.055 | 3.79 Gop/s | 8.67× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=recursive | 113.619 ms | 102.128 ms–132.077 ms | 0.113 | 450.63 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=recursive | 112.584 ms | 71.815 ms–114.786 ms | 0.184 | 454.77 Mop/s | 1.01× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=recursive | 58.090 ms | 52.527 ms–59.840 ms | 0.095 | 881.40 Mop/s | 1.96× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=recursive | 23.643 ms | 21.145 ms–24.193 ms | 0.054 | 2.17 Gop/s | 4.81× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=recursive | 12.822 ms | 11.901 ms–13.400 ms | 0.050 | 3.99 Gop/s | 8.86× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=static | 110.961 ms | 105.379 ms–127.626 ms | 0.091 | 461.42 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=static | 74.352 ms | 67.885 ms–79.734 ms | 0.070 | 688.61 Mop/s | 1.49× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=static | 49.638 ms | 42.946 ms–52.805 ms | 0.087 | 1.03 Gop/s | 2.24× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=static | 21.879 ms | 20.483 ms–24.232 ms | 0.064 | 2.34 Gop/s | 5.07× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=static | 15.146 ms | 14.027 ms–16.171 ms | 0.071 | 3.38 Gop/s | 7.33× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 111.463 ms | 103.741 ms–126.394 ms | 0.079 | 459.34 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 71.280 ms | 65.211 ms–76.314 ms | 0.073 | 718.29 Mop/s | 1.56× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 47.270 ms | 41.212 ms–52.226 ms | 0.102 | 1.08 Gop/s | 2.36× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 23.304 ms | 21.379 ms–25.348 ms | 0.067 | 2.20 Gop/s | 4.78× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 13.143 ms | 12.775 ms–13.948 ms | 0.040 | 3.90 Gop/s | 8.48× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=guided | 109.010 ms | 100.930 ms–120.970 ms | 0.091 | 469.68 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=guided | 64.715 ms | 60.883 ms–71.596 ms | 0.081 | 791.17 Mop/s | 1.68× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=guided | 43.214 ms | 39.538 ms–44.929 ms | 0.063 | 1.18 Gop/s | 2.52× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=guided | 22.220 ms | 20.708 ms–22.956 ms | 0.056 | 2.30 Gop/s | 4.91× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=guided | 12.623 ms | 11.669 ms–13.024 ms | 0.046 | 4.06 Gop/s | 8.64× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 115.755 ms | 106.327 ms–123.444 ms | 0.075 | 442.31 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 108.127 ms | 70.141 ms–120.096 ms | 0.183 | 473.52 Mop/s | 1.07× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 44.628 ms | 40.443 ms–58.262 ms | 0.148 | 1.15 Gop/s | 2.59× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 20.010 ms | 19.353 ms–20.697 ms | 0.041 | 2.56 Gop/s | 5.78× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 13.178 ms | 12.369 ms–14.249 ms | 0.062 | 3.89 Gop/s | 8.78× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=static | 126.761 ms | 114.833 ms–137.438 ms | 0.086 | 403.91 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=static | 72.915 ms | 68.328 ms–78.262 ms | 0.064 | 702.18 Mop/s | 1.74× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=static | 48.505 ms | 40.918 ms–52.684 ms | 0.095 | 1.06 Gop/s | 2.61× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=static | 22.357 ms | 21.683 ms–24.180 ms | 0.047 | 2.29 Gop/s | 5.67× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=static | 14.183 ms | 13.314 ms–15.102 ms | 0.049 | 3.61 Gop/s | 8.94× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 122.047 ms | 112.009 ms–133.883 ms | 0.085 | 424.24 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 75.257 ms | 71.131 ms–84.706 ms | 0.101 | 688.00 Mop/s | 1.62× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 40.481 ms | 37.217 ms–42.292 ms | 0.051 | 1.28 Gop/s | 3.01× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 19.155 ms | 18.078 ms–19.900 ms | 0.043 | 2.70 Gop/s | 6.37× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 11.916 ms | 11.365 ms–12.392 ms | 0.045 | 4.35 Gop/s | 10.24× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 139.626 ms | 128.245 ms–161.602 ms | 0.111 | 370.82 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 67.815 ms | 58.309 ms–78.157 ms | 0.126 | 763.50 Mop/s | 2.06× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 32.317 ms | 29.063 ms–33.695 ms | 0.063 | 1.60 Gop/s | 4.32× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 19.237 ms | 18.631 ms–19.826 ms | 0.034 | 2.69 Gop/s | 7.26× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 11.510 ms | 11.093 ms–11.973 ms | 0.040 | 4.50 Gop/s | 12.13× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 133.140 ms | 122.573 ms–170.068 ms | 0.136 | 388.89 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 111.362 ms | 70.383 ms–128.503 ms | 0.233 | 464.94 Mop/s | 1.20× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 36.846 ms | 34.481 ms–46.286 ms | 0.137 | 1.41 Gop/s | 3.61× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 19.657 ms | 18.883 ms–21.067 ms | 0.076 | 2.63 Gop/s | 6.77× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 11.533 ms | 10.917 ms–12.021 ms | 0.066 | 4.49 Gop/s | 11.54× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 128.043 ms | 120.059 ms–142.968 ms | 0.093 | 404.37 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 75.263 ms | 66.312 ms–87.605 ms | 0.118 | 687.94 Mop/s | 1.70× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 38.409 ms | 35.201 ms–41.929 ms | 0.066 | 1.35 Gop/s | 3.33× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 21.864 ms | 20.277 ms–23.456 ms | 0.069 | 2.37 Gop/s | 5.86× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 15.542 ms | 14.607 ms–17.125 ms | 0.087 | 3.33 Gop/s | 8.24× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 116.424 ms | 110.765 ms–122.073 ms | 0.043 | 444.73 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 80.499 ms | 75.958 ms–84.747 ms | 0.048 | 643.20 Mop/s | 1.45× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 37.459 ms | 35.197 ms–38.366 ms | 0.044 | 1.38 Gop/s | 3.11× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 20.855 ms | 18.993 ms–21.901 ms | 0.062 | 2.48 Gop/s | 5.58× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 12.106 ms | 11.709 ms–12.464 ms | 0.029 | 4.28 Gop/s | 9.62× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 173.981 ms | 155.350 ms–188.811 ms | 0.087 | 297.60 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 72.886 ms | 68.089 ms–79.725 ms | 0.074 | 710.38 Mop/s | 2.39× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 34.199 ms | 32.273 ms–37.749 ms | 0.070 | 1.51 Gop/s | 5.09× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 19.445 ms | 18.370 ms–21.349 ms | 0.069 | 2.66 Gop/s | 8.95× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 12.642 ms | 12.307 ms–13.498 ms | 0.039 | 4.10 Gop/s | 13.76× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 140.939 ms | 126.026 ms–171.868 ms | 0.136 | 367.37 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 63.404 ms | 54.613 ms–65.862 ms | 0.082 | 816.62 Mop/s | 2.22× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 37.083 ms | 35.987 ms–38.484 ms | 0.048 | 1.40 Gop/s | 3.80× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 22.761 ms | 20.562 ms–25.333 ms | 0.104 | 2.27 Gop/s | 6.19× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 12.004 ms | 11.400 ms–12.718 ms | 0.073 | 4.31 Gop/s | 11.74× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 133.418 ms | 127.534 ms–138.986 ms | 0.056 | 388.08 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 68.082 ms | 65.229 ms–72.579 ms | 0.061 | 760.51 Mop/s | 1.96× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 38.627 ms | 36.141 ms–39.934 ms | 0.046 | 1.34 Gop/s | 3.45× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 22.594 ms | 21.427 ms–24.571 ms | 0.075 | 2.29 Gop/s | 5.91× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 16.808 ms | 15.500 ms–17.747 ms | 0.082 | 3.08 Gop/s | 7.94× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 116.045 ms | 110.366 ms–119.900 ms | 0.042 | 442.07 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 76.958 ms | 68.107 ms–83.329 ms | 0.104 | 666.60 Mop/s | 1.51× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 38.217 ms | 35.552 ms–39.585 ms | 0.047 | 1.34 Gop/s | 3.04× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 18.586 ms | 17.733 ms–19.601 ms | 0.046 | 2.76 Gop/s | 6.24× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 12.053 ms | 11.200 ms–12.518 ms | 0.057 | 4.26 Gop/s | 9.63× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=guided | 127.176 ms | 110.634 ms–175.209 ms | 0.204 | 403.38 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=guided | 67.522 ms | 62.496 ms–71.876 ms | 0.057 | 759.75 Mop/s | 1.88× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=guided | 40.031 ms | 38.712 ms–41.264 ms | 0.031 | 1.28 Gop/s | 3.18× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=guided | 18.172 ms | 17.564 ms–18.561 ms | 0.029 | 2.82 Gop/s | 7.00× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=guided | 11.185 ms | 10.544 ms–12.056 ms | 0.053 | 4.59 Gop/s | 11.37× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=recursive | 116.632 ms | 114.115 ms–121.294 ms | 0.035 | 439.84 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=recursive | 115.197 ms | 67.639 ms–128.659 ms | 0.248 | 445.32 Mop/s | 1.01× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=recursive | 40.387 ms | 37.792 ms–54.600 ms | 0.175 | 1.27 Gop/s | 2.89× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=recursive | 19.658 ms | 17.897 ms–21.833 ms | 0.084 | 2.61 Gop/s | 5.93× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=recursive | 12.214 ms | 11.223 ms–12.467 ms | 0.055 | 4.20 Gop/s | 9.55× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=static | 112.623 ms | 106.687 ms–129.852 ms | 0.084 | 455.50 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=static | 70.913 ms | 66.359 ms–73.862 ms | 0.063 | 723.42 Mop/s | 1.59× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=static | 39.442 ms | 37.048 ms–42.225 ms | 0.057 | 1.30 Gop/s | 2.86× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=static | 20.281 ms | 19.341 ms–21.398 ms | 0.048 | 2.53 Gop/s | 5.55× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=static | 11.462 ms | 10.478 ms–12.857 ms | 0.091 | 4.48 Gop/s | 9.83× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 125.953 ms | 116.057 ms–136.859 ms | 0.077 | 407.29 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 73.972 ms | 67.433 ms–75.078 ms | 0.054 | 693.50 Mop/s | 1.70× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 41.484 ms | 39.998 ms–42.771 ms | 0.027 | 1.24 Gop/s | 3.04× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 19.831 ms | 19.168 ms–20.600 ms | 0.047 | 2.59 Gop/s | 6.35× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 11.160 ms | 10.164 ms–12.091 ms | 0.069 | 4.60 Gop/s | 11.29× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=guided | 112.184 ms | 107.962 ms–124.819 ms | 0.063 | 457.28 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=guided | 67.536 ms | 63.075 ms–79.149 ms | 0.100 | 759.60 Mop/s | 1.66× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=guided | 43.247 ms | 40.957 ms–44.415 ms | 0.047 | 1.19 Gop/s | 2.59× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=guided | 19.744 ms | 19.377 ms–20.976 ms | 0.034 | 2.60 Gop/s | 5.68× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=guided | 13.423 ms | 12.434 ms–13.747 ms | 0.059 | 3.82 Gop/s | 8.36× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 133.529 ms | 116.410 ms–154.834 ms | 0.137 | 384.18 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 109.462 ms | 100.159 ms–119.102 ms | 0.077 | 468.66 Mop/s | 1.22× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 44.724 ms | 41.639 ms–47.474 ms | 0.059 | 1.15 Gop/s | 2.99× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 20.180 ms | 18.547 ms–23.003 ms | 0.084 | 2.54 Gop/s | 6.62× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 11.736 ms | 10.962 ms–12.016 ms | 0.050 | 4.37 Gop/s | 11.38× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=static | 124.548 ms | 118.228 ms–131.504 ms | 0.046 | 411.89 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=static | 91.887 ms | 88.564 ms–95.347 ms | 0.040 | 558.30 Mop/s | 1.36× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=static | 58.070 ms | 51.957 ms–61.338 ms | 0.067 | 883.41 Mop/s | 2.14× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=static | 33.289 ms | 30.489 ms–38.036 ms | 0.082 | 1.54 Gop/s | 3.74× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=static | 18.397 ms | 17.063 ms–19.566 ms | 0.053 | 2.79 Gop/s | 6.77× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 124.517 ms | 112.121 ms–131.146 ms | 0.077 | 411.19 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 85.043 ms | 71.761 ms–95.284 ms | 0.114 | 602.05 Mop/s | 1.46× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 34.633 ms | 31.718 ms–35.380 ms | 0.045 | 1.48 Gop/s | 3.60× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 18.853 ms | 17.539 ms–19.921 ms | 0.058 | 2.72 Gop/s | 6.60× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 11.150 ms | 10.842 ms–11.710 ms | 0.031 | 4.59 Gop/s | 11.17× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=guided | 135.304 ms | 124.550 ms–157.024 ms | 0.108 | 378.41 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=guided | 67.534 ms | 63.867 ms–71.562 ms | 0.053 | 758.13 Mop/s | 2.00× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=guided | 34.692 ms | 32.584 ms–35.818 ms | 0.048 | 1.48 Gop/s | 3.90× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=guided | 18.313 ms | 17.578 ms–19.273 ms | 0.044 | 2.80 Gop/s | 7.39× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=guided | 9.324 ms | 8.779 ms–9.934 ms | 0.053 | 5.49 Gop/s | 14.51× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 135.215 ms | 129.206 ms–141.602 ms | 0.050 | 378.66 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 115.974 ms | 69.866 ms–138.130 ms | 0.276 | 441.48 Mop/s | 1.17× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 38.762 ms | 32.850 ms–42.641 ms | 0.126 | 1.32 Gop/s | 3.49× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 17.959 ms | 17.080 ms–22.364 ms | 0.113 | 2.85 Gop/s | 7.53× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 9.066 ms | 8.763 ms–9.879 ms | 0.062 | 5.65 Gop/s | 14.92× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=static | 118.090 ms | 115.833 ms–132.683 ms | 0.090 | 433.57 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=static | 68.439 ms | 65.468 ms–91.172 ms | 0.165 | 748.11 Mop/s | 1.73× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=static | 38.948 ms | 37.311 ms–39.364 ms | 0.026 | 1.31 Gop/s | 3.03× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=static | 21.006 ms | 20.216 ms–21.273 ms | 0.023 | 2.44 Gop/s | 5.62× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=static | 12.393 ms | 11.423 ms–14.427 ms | 0.111 | 4.13 Gop/s | 9.53× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 131.173 ms | 112.639 ms–146.414 ms | 0.104 | 390.32 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 69.403 ms | 63.665 ms–73.453 ms | 0.055 | 737.72 Mop/s | 1.89× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 37.110 ms | 35.857 ms–39.869 ms | 0.049 | 1.38 Gop/s | 3.53× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 19.562 ms | 17.967 ms–20.456 ms | 0.050 | 2.62 Gop/s | 6.71× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 11.732 ms | 11.386 ms–12.019 ms | 0.023 | 4.36 Gop/s | 11.18× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 136.933 ms | 121.349 ms–155.810 ms | 0.108 | 373.91 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 70.122 ms | 65.631 ms–83.408 ms | 0.112 | 730.15 Mop/s | 1.95× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 36.430 ms | 34.121 ms–38.058 ms | 0.050 | 1.41 Gop/s | 3.76× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 19.650 ms | 18.622 ms–20.708 ms | 0.042 | 2.61 Gop/s | 6.97× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 10.406 ms | 10.095 ms–11.541 ms | 0.060 | 4.92 Gop/s | 13.16× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 131.346 ms | 112.950 ms–155.654 ms | 0.139 | 389.81 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 106.546 ms | 98.877 ms–122.057 ms | 0.137 | 480.55 Mop/s | 1.23× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 37.806 ms | 34.829 ms–45.057 ms | 0.111 | 1.35 Gop/s | 3.47× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 19.251 ms | 18.640 ms–20.004 ms | 0.038 | 2.66 Gop/s | 6.82× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 9.332 ms | 9.193 ms–9.810 ms | 0.028 | 5.49 Gop/s | 14.07× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=static | 127.921 ms | 117.296 ms–134.905 ms | 0.064 | 400.25 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=static | 68.007 ms | 62.902 ms–79.196 ms | 0.091 | 752.86 Mop/s | 1.88× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=static | 34.666 ms | 33.211 ms–36.629 ms | 0.045 | 1.48 Gop/s | 3.69× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=static | 19.946 ms | 19.132 ms–20.899 ms | 0.041 | 2.57 Gop/s | 6.41× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=static | 10.991 ms | 10.131 ms–13.013 ms | 0.109 | 4.66 Gop/s | 11.64× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
