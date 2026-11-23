# AtlasBench report: scheduling-study-E1

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-23T01:15:04Z |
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
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 118.477 ms | 111.872 ms–125.766 ms | 0.062 | 437.02 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 67.745 ms | 65.275 ms–72.692 ms | 0.044 | 764.29 Mop/s | 1.75× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 35.929 ms | 35.204 ms–38.478 ms | 0.040 | 1.44 Gop/s | 3.30× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 20.164 ms | 19.507 ms–20.923 ms | 0.029 | 2.57 Gop/s | 5.88× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=dynamic | 13.692 ms | 13.331 ms–14.474 ms | 0.039 | 3.78 Gop/s | 8.65× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 131.585 ms | 124.574 ms–140.743 ms | 0.051 | 393.49 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 69.957 ms | 61.611 ms–74.583 ms | 0.091 | 740.12 Mop/s | 1.88× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 36.746 ms | 33.529 ms–37.869 ms | 0.055 | 1.41 Gop/s | 3.58× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 20.064 ms | 19.172 ms–20.649 ms | 0.043 | 2.58 Gop/s | 6.56× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=guided | 13.866 ms | 13.290 ms–15.676 ms | 0.099 | 3.73 Gop/s | 9.49× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 164.924 ms | 73.657 ms–178.069 ms | 0.333 | 313.94 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 77.033 ms | 48.932 ms–84.083 ms | 0.216 | 672.14 Mop/s | 2.14× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 29.920 ms | 28.886 ms–37.587 ms | 0.127 | 1.73 Gop/s | 5.51× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 19.267 ms | 17.888 ms–20.267 ms | 0.051 | 2.69 Gop/s | 8.56× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=recursive | 13.417 ms | 12.113 ms–14.383 ms | 0.092 | 3.86 Gop/s | 12.29× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 109.058 ms | 99.376 ms–118.052 ms | 0.071 | 474.77 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 73.324 ms | 63.966 ms–84.257 ms | 0.136 | 706.14 Mop/s | 1.49× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 54.861 ms | 50.036 ms–60.477 ms | 0.091 | 943.78 Mop/s | 1.99× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 21.918 ms | 20.311 ms–23.828 ms | 0.061 | 2.36 Gop/s | 4.98× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=64, schedule=static | 13.867 ms | 13.493 ms–14.553 ms | 0.065 | 3.73 Gop/s | 7.86× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 112.953 ms | 101.033 ms–117.346 ms | 0.062 | 458.39 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 72.531 ms | 67.369 ms–77.522 ms | 0.066 | 713.86 Mop/s | 1.56× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 43.180 ms | 39.814 ms–44.229 ms | 0.052 | 1.20 Gop/s | 2.62× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 21.191 ms | 20.502 ms–21.721 ms | 0.028 | 2.44 Gop/s | 5.33× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=dynamic | 11.405 ms | 10.737 ms–12.097 ms | 0.051 | 4.54 Gop/s | 9.90× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 127.153 ms | 120.900 ms–137.318 ms | 0.056 | 407.20 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 69.596 ms | 65.014 ms–80.434 ms | 0.099 | 743.96 Mop/s | 1.83× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 37.228 ms | 34.621 ms–39.892 ms | 0.067 | 1.39 Gop/s | 3.42× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 21.178 ms | 20.009 ms–21.832 ms | 0.044 | 2.44 Gop/s | 6.00× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=guided | 14.587 ms | 14.243 ms–15.364 ms | 0.035 | 3.55 Gop/s | 8.72× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 102.768 ms | 68.344 ms–123.845 ms | 0.248 | 503.83 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 53.580 ms | 51.043 ms–59.091 ms | 0.115 | 966.36 Mop/s | 1.92× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 30.876 ms | 29.409 ms–35.373 ms | 0.081 | 1.68 Gop/s | 3.33× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 19.767 ms | 19.197 ms–20.395 ms | 0.029 | 2.62 Gop/s | 5.20× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=recursive | 14.436 ms | 12.959 ms–15.762 ms | 0.081 | 3.59 Gop/s | 7.12× | yes |
| medium | 200000 | 1 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 110.861 ms | 106.552 ms–116.398 ms | 0.047 | 467.04 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 68.555 ms | 60.771 ms–73.464 ms | 0.080 | 755.26 Mop/s | 1.62× | yes |
| medium | 200000 | 4 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 41.638 ms | 38.239 ms–43.566 ms | 0.071 | 1.24 Gop/s | 2.66× | yes |
| medium | 200000 | 8 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 23.202 ms | 21.989 ms–25.931 ms | 0.072 | 2.23 Gop/s | 4.78× | yes |
| medium | 200000 | 16 | central_queue | distribution=heavy_tail, grain=auto, schedule=static | 15.300 ms | 12.683 ms–18.995 ms | 0.174 | 3.38 Gop/s | 7.25× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=dynamic | 108.345 ms | 105.427 ms–123.839 ms | 0.071 | 473.49 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=dynamic | 64.664 ms | 61.385 ms–68.162 ms | 0.068 | 793.33 Mop/s | 1.68× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=dynamic | 33.223 ms | 32.360 ms–34.804 ms | 0.041 | 1.54 Gop/s | 3.26× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=dynamic | 18.269 ms | 17.758 ms–18.961 ms | 0.036 | 2.81 Gop/s | 5.93× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=dynamic | 11.795 ms | 10.936 ms–12.517 ms | 0.060 | 4.35 Gop/s | 9.19× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=guided | 116.897 ms | 105.789 ms–128.126 ms | 0.088 | 438.85 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=guided | 63.051 ms | 54.244 ms–70.628 ms | 0.113 | 813.63 Mop/s | 1.85× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=guided | 33.820 ms | 30.594 ms–35.197 ms | 0.060 | 1.52 Gop/s | 3.46× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=guided | 18.182 ms | 17.649 ms–19.079 ms | 0.033 | 2.82 Gop/s | 6.43× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=guided | 11.777 ms | 11.464 ms–13.229 ms | 0.064 | 4.36 Gop/s | 9.93× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=recursive | 115.880 ms | 105.843 ms–125.784 ms | 0.178 | 442.70 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=recursive | 68.667 ms | 47.351 ms–74.997 ms | 0.186 | 747.08 Mop/s | 1.69× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=recursive | 37.208 ms | 35.528 ms–40.980 ms | 0.065 | 1.38 Gop/s | 3.11× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=recursive | 18.652 ms | 17.411 ms–20.821 ms | 0.074 | 2.75 Gop/s | 6.21× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=recursive | 11.091 ms | 10.474 ms–11.475 ms | 0.051 | 4.63 Gop/s | 10.45× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=64, schedule=static | 111.982 ms | 108.049 ms–116.093 ms | 0.035 | 458.11 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=64, schedule=static | 64.351 ms | 58.492 ms–70.828 ms | 0.079 | 797.19 Mop/s | 1.74× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=64, schedule=static | 38.250 ms | 31.558 ms–40.563 ms | 0.114 | 1.34 Gop/s | 2.93× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=64, schedule=static | 20.003 ms | 18.630 ms–21.034 ms | 0.106 | 2.56 Gop/s | 5.60× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=64, schedule=static | 15.561 ms | 14.326 ms–16.511 ms | 0.064 | 3.30 Gop/s | 7.20× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 114.330 ms | 103.733 ms–119.315 ms | 0.060 | 448.70 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 67.026 ms | 64.261 ms–70.923 ms | 0.039 | 765.37 Mop/s | 1.71× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 35.189 ms | 32.962 ms–39.118 ms | 0.068 | 1.46 Gop/s | 3.25× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 20.746 ms | 19.996 ms–22.281 ms | 0.052 | 2.47 Gop/s | 5.51× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=dynamic | 13.882 ms | 13.428 ms–14.449 ms | 0.031 | 3.70 Gop/s | 8.24× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=guided | 111.200 ms | 103.804 ms–120.888 ms | 0.070 | 461.33 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=guided | 69.595 ms | 62.971 ms–74.499 ms | 0.089 | 737.12 Mop/s | 1.60× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=guided | 35.268 ms | 32.477 ms–38.771 ms | 0.082 | 1.45 Gop/s | 3.15× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=guided | 20.491 ms | 19.155 ms–21.621 ms | 0.052 | 2.50 Gop/s | 5.43× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=guided | 12.116 ms | 11.610 ms–14.911 ms | 0.132 | 4.23 Gop/s | 9.18× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=recursive | 78.333 ms | 71.608 ms–116.763 ms | 0.228 | 654.89 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=recursive | 50.628 ms | 47.468 ms–54.921 ms | 0.075 | 1.01 Gop/s | 1.55× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=recursive | 31.775 ms | 29.627 ms–33.621 ms | 0.052 | 1.61 Gop/s | 2.47× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=recursive | 17.689 ms | 17.257 ms–19.994 ms | 0.069 | 2.90 Gop/s | 4.43× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=recursive | 11.907 ms | 11.240 ms–12.585 ms | 0.061 | 4.31 Gop/s | 6.58× | yes |
| medium | 200000 | 1 | central_queue | distribution=linear, grain=auto, schedule=static | 114.144 ms | 111.114 ms–122.443 ms | 0.052 | 449.43 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=linear, grain=auto, schedule=static | 92.310 ms | 89.612 ms–100.719 ms | 0.048 | 555.73 Mop/s | 1.24× | yes |
| medium | 200000 | 4 | central_queue | distribution=linear, grain=auto, schedule=static | 55.265 ms | 52.014 ms–62.967 ms | 0.118 | 928.26 Mop/s | 2.07× | yes |
| medium | 200000 | 8 | central_queue | distribution=linear, grain=auto, schedule=static | 32.971 ms | 30.985 ms–35.285 ms | 0.070 | 1.56 Gop/s | 3.46× | yes |
| medium | 200000 | 16 | central_queue | distribution=linear, grain=auto, schedule=static | 21.238 ms | 19.538 ms–22.714 ms | 0.065 | 2.42 Gop/s | 5.37× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 102.902 ms | 97.683 ms–110.955 ms | 0.056 | 497.56 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 73.996 ms | 66.520 ms–81.133 ms | 0.086 | 691.93 Mop/s | 1.39× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 38.542 ms | 35.868 ms–39.549 ms | 0.045 | 1.33 Gop/s | 2.67× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 17.893 ms | 17.624 ms–19.099 ms | 0.037 | 2.86 Gop/s | 5.75× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=dynamic | 9.768 ms | 9.517 ms–10.192 ms | 0.037 | 5.24 Gop/s | 10.53× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=guided | 106.437 ms | 102.218 ms–113.059 ms | 0.040 | 481.04 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=guided | 67.346 ms | 64.098 ms–72.671 ms | 0.056 | 760.25 Mop/s | 1.58× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=guided | 37.487 ms | 34.148 ms–39.708 ms | 0.077 | 1.37 Gop/s | 2.84× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=guided | 18.769 ms | 17.873 ms–19.228 ms | 0.032 | 2.73 Gop/s | 5.67× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=guided | 11.450 ms | 10.260 ms–13.456 ms | 0.121 | 4.47 Gop/s | 9.30× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=recursive | 102.671 ms | 71.126 ms–131.486 ms | 0.297 | 498.68 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=recursive | 64.140 ms | 52.274 ms–75.533 ms | 0.182 | 798.25 Mop/s | 1.60× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=recursive | 29.053 ms | 27.097 ms–34.373 ms | 0.112 | 1.76 Gop/s | 3.53× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=recursive | 17.796 ms | 16.299 ms–19.345 ms | 0.079 | 2.88 Gop/s | 5.77× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=recursive | 11.234 ms | 10.479 ms–11.925 ms | 0.052 | 4.56 Gop/s | 9.14× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=64, schedule=static | 123.195 ms | 107.478 ms–131.325 ms | 0.082 | 415.60 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=64, schedule=static | 69.600 ms | 64.028 ms–71.708 ms | 0.063 | 735.63 Mop/s | 1.77× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=64, schedule=static | 40.545 ms | 38.834 ms–41.826 ms | 0.030 | 1.26 Gop/s | 3.04× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=64, schedule=static | 20.328 ms | 19.317 ms–24.386 ms | 0.092 | 2.52 Gop/s | 6.06× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=64, schedule=static | 11.798 ms | 11.336 ms–12.164 ms | 0.048 | 4.34 Gop/s | 10.44× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 115.004 ms | 105.224 ms–118.376 ms | 0.060 | 445.20 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 74.576 ms | 71.747 ms–83.993 ms | 0.071 | 686.54 Mop/s | 1.54× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 37.972 ms | 32.760 ms–38.696 ms | 0.064 | 1.35 Gop/s | 3.03× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 19.974 ms | 18.959 ms–20.755 ms | 0.040 | 2.56 Gop/s | 5.76× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=dynamic | 10.214 ms | 9.913 ms–11.472 ms | 0.063 | 5.01 Gop/s | 11.26× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=guided | 103.066 ms | 99.640 ms–112.879 ms | 0.049 | 496.77 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=guided | 68.524 ms | 64.124 ms–74.902 ms | 0.084 | 747.18 Mop/s | 1.50× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=guided | 38.752 ms | 35.331 ms–42.029 ms | 0.077 | 1.32 Gop/s | 2.66× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=guided | 18.985 ms | 17.856 ms–20.187 ms | 0.063 | 2.70 Gop/s | 5.43× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=guided | 10.152 ms | 9.970 ms–10.573 ms | 0.024 | 5.04 Gop/s | 10.15× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 81.475 ms | 63.387 ms–99.667 ms | 0.204 | 628.41 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 50.013 ms | 47.170 ms–53.622 ms | 0.076 | 1.02 Gop/s | 1.63× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 29.589 ms | 28.210 ms–32.380 ms | 0.066 | 1.73 Gop/s | 2.75× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 17.969 ms | 16.881 ms–19.283 ms | 0.060 | 2.85 Gop/s | 4.53× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=recursive | 12.604 ms | 12.184 ms–13.223 ms | 0.040 | 4.06 Gop/s | 6.46× | yes |
| medium | 200000 | 1 | central_queue | distribution=uniform, grain=auto, schedule=static | 109.265 ms | 103.354 ms–116.888 ms | 0.065 | 468.59 Mop/s | – | yes |
| medium | 200000 | 2 | central_queue | distribution=uniform, grain=auto, schedule=static | 73.398 ms | 61.410 ms–78.638 ms | 0.116 | 697.57 Mop/s | 1.49× | yes |
| medium | 200000 | 4 | central_queue | distribution=uniform, grain=auto, schedule=static | 40.282 ms | 38.084 ms–40.995 ms | 0.032 | 1.27 Gop/s | 2.71× | yes |
| medium | 200000 | 8 | central_queue | distribution=uniform, grain=auto, schedule=static | 20.150 ms | 19.561 ms–20.688 ms | 0.023 | 2.54 Gop/s | 5.42× | yes |
| medium | 200000 | 16 | central_queue | distribution=uniform, grain=auto, schedule=static | 10.615 ms | 9.931 ms–11.744 ms | 0.100 | 4.82 Gop/s | 10.29× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 104.977 ms | 102.558 ms–113.772 ms | 0.045 | 493.22 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 65.534 ms | 53.565 ms–73.443 ms | 0.124 | 790.08 Mop/s | 1.60× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 33.457 ms | 31.369 ms–34.998 ms | 0.048 | 1.55 Gop/s | 3.14× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 18.042 ms | 16.943 ms–18.691 ms | 0.047 | 2.87 Gop/s | 5.82× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=dynamic | 9.694 ms | 9.291 ms–10.285 ms | 0.051 | 5.34 Gop/s | 10.83× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 109.858 ms | 102.273 ms–124.335 ms | 0.076 | 471.31 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 63.483 ms | 59.062 ms–70.679 ms | 0.097 | 815.61 Mop/s | 1.73× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 35.121 ms | 30.129 ms–36.896 ms | 0.084 | 1.47 Gop/s | 3.13× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 18.240 ms | 16.904 ms–19.044 ms | 0.047 | 2.84 Gop/s | 6.02× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=guided | 10.475 ms | 10.245 ms–10.730 ms | 0.028 | 4.94 Gop/s | 10.49× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 117.663 ms | 63.112 ms–140.484 ms | 0.250 | 440.04 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 52.424 ms | 42.643 ms–74.826 ms | 0.259 | 987.66 Mop/s | 2.24× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 31.838 ms | 30.245 ms–40.538 ms | 0.135 | 1.63 Gop/s | 3.70× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 17.348 ms | 15.411 ms–18.503 ms | 0.073 | 2.98 Gop/s | 6.78× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=recursive | 10.616 ms | 9.904 ms–12.672 ms | 0.115 | 4.88 Gop/s | 11.08× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 107.113 ms | 99.563 ms–115.433 ms | 0.067 | 483.38 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 66.620 ms | 60.650 ms–74.857 ms | 0.094 | 777.20 Mop/s | 1.61× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 36.637 ms | 34.506 ms–40.561 ms | 0.116 | 1.41 Gop/s | 2.92× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 20.548 ms | 18.559 ms–21.523 ms | 0.067 | 2.52 Gop/s | 5.21× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=64, schedule=static | 13.253 ms | 11.941 ms–14.315 ms | 0.087 | 3.91 Gop/s | 8.08× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 109.187 ms | 104.488 ms–119.991 ms | 0.058 | 474.20 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 63.246 ms | 60.110 ms–75.712 ms | 0.112 | 818.66 Mop/s | 1.73× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 34.723 ms | 33.164 ms–35.401 ms | 0.036 | 1.49 Gop/s | 3.14× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 18.948 ms | 18.158 ms–20.049 ms | 0.049 | 2.73 Gop/s | 5.76× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=dynamic | 10.092 ms | 9.895 ms–10.668 ms | 0.045 | 5.13 Gop/s | 10.82× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 106.561 ms | 102.552 ms–115.068 ms | 0.061 | 485.89 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 68.814 ms | 62.407 ms–77.636 ms | 0.103 | 752.42 Mop/s | 1.55× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 35.241 ms | 30.356 ms–37.093 ms | 0.085 | 1.47 Gop/s | 3.02× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 19.198 ms | 18.732 ms–19.676 ms | 0.023 | 2.70 Gop/s | 5.55× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=guided | 10.602 ms | 10.301 ms–10.931 ms | 0.027 | 4.88 Gop/s | 10.05× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 108.637 ms | 66.074 ms–115.965 ms | 0.199 | 476.60 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 46.058 ms | 42.751 ms–48.234 ms | 0.062 | 1.12 Gop/s | 2.36× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 28.972 ms | 26.371 ms–31.814 ms | 0.092 | 1.79 Gop/s | 3.75× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 17.830 ms | 17.155 ms–18.632 ms | 0.053 | 2.90 Gop/s | 6.09× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=recursive | 11.700 ms | 10.302 ms–12.706 ms | 0.106 | 4.43 Gop/s | 9.28× | yes |
| medium | 200000 | 1 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 112.603 ms | 99.915 ms–121.924 ms | 0.078 | 459.82 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 66.438 ms | 60.691 ms–71.063 ms | 0.083 | 779.33 Mop/s | 1.69× | yes |
| medium | 200000 | 4 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 35.805 ms | 34.646 ms–38.554 ms | 0.049 | 1.45 Gop/s | 3.14× | yes |
| medium | 200000 | 8 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 20.759 ms | 19.378 ms–22.212 ms | 0.052 | 2.49 Gop/s | 5.42× | yes |
| medium | 200000 | 16 | work_stealing | distribution=heavy_tail, grain=auto, schedule=static | 13.041 ms | 11.772 ms–15.162 ms | 0.124 | 3.97 Gop/s | 8.63× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 104.011 ms | 98.014 ms–110.213 ms | 0.070 | 493.21 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 60.717 ms | 55.681 ms–66.264 ms | 0.077 | 844.90 Mop/s | 1.71× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 40.169 ms | 39.182 ms–41.716 ms | 0.031 | 1.28 Gop/s | 2.59× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 17.755 ms | 16.842 ms–18.852 ms | 0.047 | 2.89 Gop/s | 5.86× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=dynamic | 9.418 ms | 9.341 ms–9.813 ms | 0.035 | 5.45 Gop/s | 11.04× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=guided | 108.544 ms | 99.439 ms–123.747 ms | 0.107 | 472.62 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=guided | 63.290 ms | 59.074 ms–71.820 ms | 0.093 | 810.56 Mop/s | 1.72× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=guided | 33.914 ms | 32.162 ms–36.075 ms | 0.058 | 1.51 Gop/s | 3.20× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=guided | 17.768 ms | 17.174 ms–18.600 ms | 0.035 | 2.89 Gop/s | 6.11× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=guided | 10.223 ms | 9.510 ms–10.574 ms | 0.046 | 5.02 Gop/s | 10.62× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=recursive | 106.140 ms | 94.358 ms–117.415 ms | 0.163 | 483.32 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=recursive | 63.619 ms | 42.944 ms–72.687 ms | 0.201 | 806.36 Mop/s | 1.67× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=recursive | 29.761 ms | 26.332 ms–36.171 ms | 0.127 | 1.72 Gop/s | 3.57× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=recursive | 16.189 ms | 15.656 ms–18.410 ms | 0.075 | 3.17 Gop/s | 6.56× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=recursive | 9.829 ms | 9.594 ms–10.091 ms | 0.022 | 5.22 Gop/s | 10.80× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=64, schedule=static | 96.594 ms | 89.260 ms–102.663 ms | 0.058 | 531.09 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=64, schedule=static | 65.410 ms | 60.479 ms–72.934 ms | 0.086 | 784.29 Mop/s | 1.48× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=64, schedule=static | 37.007 ms | 34.902 ms–38.558 ms | 0.047 | 1.39 Gop/s | 2.61× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=64, schedule=static | 19.298 ms | 18.429 ms–21.039 ms | 0.060 | 2.66 Gop/s | 5.01× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=64, schedule=static | 11.033 ms | 10.134 ms–12.436 ms | 0.097 | 4.65 Gop/s | 8.75× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 96.850 ms | 93.268 ms–103.589 ms | 0.058 | 529.68 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 63.413 ms | 56.258 ms–71.230 ms | 0.114 | 808.98 Mop/s | 1.53× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 39.069 ms | 36.157 ms–42.100 ms | 0.066 | 1.31 Gop/s | 2.48× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 21.147 ms | 19.459 ms–22.145 ms | 0.059 | 2.43 Gop/s | 4.58× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=dynamic | 10.467 ms | 9.894 ms–10.663 ms | 0.032 | 4.90 Gop/s | 9.25× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=guided | 107.637 ms | 97.332 ms–118.227 ms | 0.078 | 476.60 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=guided | 67.042 ms | 59.497 ms–72.385 ms | 0.086 | 765.19 Mop/s | 1.61× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=guided | 38.102 ms | 34.607 ms–41.842 ms | 0.079 | 1.35 Gop/s | 2.82× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=guided | 19.680 ms | 18.800 ms–20.604 ms | 0.066 | 2.61 Gop/s | 5.47× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=guided | 11.341 ms | 11.153 ms–11.979 ms | 0.046 | 4.52 Gop/s | 9.49× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 90.039 ms | 84.732 ms–92.004 ms | 0.103 | 569.75 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 48.890 ms | 44.251 ms–50.016 ms | 0.057 | 1.05 Gop/s | 1.84× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 30.222 ms | 29.034 ms–32.127 ms | 0.055 | 1.70 Gop/s | 2.98× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 17.921 ms | 17.352 ms–18.980 ms | 0.038 | 2.86 Gop/s | 5.02× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=recursive | 10.383 ms | 9.697 ms–10.835 ms | 0.047 | 4.94 Gop/s | 8.67× | yes |
| medium | 200000 | 1 | work_stealing | distribution=linear, grain=auto, schedule=static | 95.481 ms | 94.276 ms–101.808 ms | 0.037 | 537.28 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=linear, grain=auto, schedule=static | 103.410 ms | 96.815 ms–114.533 ms | 0.073 | 496.08 Mop/s | 0.92× | yes |
| medium | 200000 | 4 | work_stealing | distribution=linear, grain=auto, schedule=static | 57.974 ms | 56.420 ms–64.037 ms | 0.057 | 884.88 Mop/s | 1.65× | yes |
| medium | 200000 | 8 | work_stealing | distribution=linear, grain=auto, schedule=static | 33.269 ms | 28.890 ms–35.358 ms | 0.106 | 1.54 Gop/s | 2.87× | yes |
| medium | 200000 | 16 | work_stealing | distribution=linear, grain=auto, schedule=static | 20.211 ms | 19.733 ms–21.136 ms | 0.037 | 2.54 Gop/s | 4.72× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 111.461 ms | 104.556 ms–117.501 ms | 0.050 | 459.35 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 65.445 ms | 58.463 ms–73.017 ms | 0.092 | 782.33 Mop/s | 1.70× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 33.591 ms | 32.025 ms–36.163 ms | 0.062 | 1.52 Gop/s | 3.32× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 18.683 ms | 17.611 ms–18.933 ms | 0.035 | 2.74 Gop/s | 5.97× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=dynamic | 9.256 ms | 9.168 ms–9.483 ms | 0.026 | 5.53 Gop/s | 12.04× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=guided | 97.351 ms | 94.702 ms–100.724 ms | 0.027 | 525.93 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=guided | 71.560 ms | 64.578 ms–82.518 ms | 0.110 | 715.49 Mop/s | 1.36× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=guided | 33.199 ms | 30.303 ms–35.355 ms | 0.060 | 1.54 Gop/s | 2.93× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=guided | 17.796 ms | 17.150 ms–18.572 ms | 0.037 | 2.88 Gop/s | 5.47× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=guided | 10.511 ms | 10.069 ms–11.073 ms | 0.046 | 4.87 Gop/s | 9.26× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 94.853 ms | 55.343 ms–104.811 ms | 0.279 | 539.78 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 62.181 ms | 44.028 ms–72.154 ms | 0.213 | 823.40 Mop/s | 1.53× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 31.310 ms | 29.481 ms–36.013 ms | 0.081 | 1.64 Gop/s | 3.03× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 16.085 ms | 15.382 ms–17.337 ms | 0.060 | 3.18 Gop/s | 5.90× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=recursive | 10.402 ms | 9.725 ms–10.726 ms | 0.042 | 4.92 Gop/s | 9.12× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=64, schedule=static | 83.970 ms | 82.288 ms–85.893 ms | 0.018 | 609.74 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=64, schedule=static | 62.867 ms | 56.831 ms–66.506 ms | 0.082 | 814.42 Mop/s | 1.34× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=64, schedule=static | 35.610 ms | 33.082 ms–38.247 ms | 0.067 | 1.44 Gop/s | 2.36× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=64, schedule=static | 20.508 ms | 19.271 ms–22.295 ms | 0.160 | 2.50 Gop/s | 4.09× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=64, schedule=static | 10.594 ms | 9.539 ms–11.627 ms | 0.077 | 4.83 Gop/s | 7.93× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 88.769 ms | 86.065 ms–96.733 ms | 0.087 | 576.78 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 62.133 ms | 59.052 ms–66.060 ms | 0.067 | 824.04 Mop/s | 1.43× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 33.973 ms | 32.839 ms–36.403 ms | 0.050 | 1.51 Gop/s | 2.61× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 19.085 ms | 17.624 ms–19.856 ms | 0.050 | 2.68 Gop/s | 4.65× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=dynamic | 9.902 ms | 9.663 ms–10.112 ms | 0.024 | 5.17 Gop/s | 8.96× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 101.076 ms | 95.899 ms–108.002 ms | 0.058 | 506.55 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 70.286 ms | 66.226 ms–77.880 ms | 0.076 | 728.45 Mop/s | 1.44× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 33.597 ms | 32.346 ms–34.667 ms | 0.030 | 1.52 Gop/s | 3.01× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 18.832 ms | 17.816 ms–20.044 ms | 0.047 | 2.72 Gop/s | 5.37× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=guided | 10.990 ms | 10.457 ms–11.725 ms | 0.054 | 4.66 Gop/s | 9.20× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 92.542 ms | 52.143 ms–102.620 ms | 0.231 | 553.26 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 46.360 ms | 42.843 ms–50.732 ms | 0.136 | 1.10 Gop/s | 2.00× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 32.138 ms | 28.957 ms–33.876 ms | 0.072 | 1.59 Gop/s | 2.88× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 16.759 ms | 16.079 ms–18.045 ms | 0.052 | 3.06 Gop/s | 5.52× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=recursive | 10.367 ms | 9.986 ms–11.021 ms | 0.047 | 4.94 Gop/s | 8.93× | yes |
| medium | 200000 | 1 | work_stealing | distribution=uniform, grain=auto, schedule=static | 88.118 ms | 84.540 ms–90.923 ms | 0.033 | 581.04 Mop/s | – | yes |
| medium | 200000 | 2 | work_stealing | distribution=uniform, grain=auto, schedule=static | 65.563 ms | 56.606 ms–69.692 ms | 0.105 | 780.92 Mop/s | 1.34× | yes |
| medium | 200000 | 4 | work_stealing | distribution=uniform, grain=auto, schedule=static | 34.463 ms | 30.929 ms–36.074 ms | 0.065 | 1.49 Gop/s | 2.56× | yes |
| medium | 200000 | 8 | work_stealing | distribution=uniform, grain=auto, schedule=static | 20.695 ms | 19.943 ms–21.459 ms | 0.038 | 2.47 Gop/s | 4.26× | yes |
| medium | 200000 | 16 | work_stealing | distribution=uniform, grain=auto, schedule=static | 9.961 ms | 9.547 ms–10.885 ms | 0.076 | 5.14 Gop/s | 8.85× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
