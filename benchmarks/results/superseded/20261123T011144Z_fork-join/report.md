# AtlasBench report: fork-join

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-23T01:12:45Z |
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

### `runtime.fork_join`

| Size | n | Threads | Scheduler | Params | Median | p10–p90 | CV | Throughput | Speedup | Verified |
|---|---|---|---|---|---|---|---|---|---|---|
| medium | 10000 | 1 | central_queue | schedule=dynamic | 19.694 ms | 18.915 ms–23.679 ms | 0.115 | 507.77 kfork_join/s | – | yes |
| medium | 10000 | 2 | central_queue | schedule=dynamic | 40.008 ms | 37.585 ms–42.581 ms | 0.062 | 249.95 kfork_join/s | 0.49× | yes |
| medium | 10000 | 4 | central_queue | schedule=dynamic | 131.074 ms | 129.697 ms–134.300 ms | 0.020 | 76.29 kfork_join/s | 0.15× | yes |
| medium | 10000 | 8 | central_queue | schedule=dynamic | 376.953 ms | 370.785 ms–384.325 ms | 0.015 | 26.53 kfork_join/s | 0.05× | yes |
| medium | 10000 | 16 | central_queue | schedule=dynamic | 1.243 s | 1.226 s–1.275 s | 0.017 | 8.05 kfork_join/s | 0.02× | yes |
| medium | 10000 | 1 | central_queue | schedule=static | 20.778 ms | 18.886 ms–24.865 ms | 0.190 | 481.28 kfork_join/s | – | yes |
| medium | 10000 | 2 | central_queue | schedule=static | 39.872 ms | 37.489 ms–43.370 ms | 0.060 | 250.80 kfork_join/s | 0.52× | yes |
| medium | 10000 | 4 | central_queue | schedule=static | 124.104 ms | 122.134 ms–129.266 ms | 0.026 | 80.58 kfork_join/s | 0.17× | yes |
| medium | 10000 | 8 | central_queue | schedule=static | 375.916 ms | 366.726 ms–412.831 ms | 0.050 | 26.60 kfork_join/s | 0.06× | yes |
| medium | 10000 | 16 | central_queue | schedule=static | 1.267 s | 1.257 s–1.291 s | 0.013 | 7.89 kfork_join/s | 0.02× | yes |
| medium | 10000 | 1 | work_stealing | schedule=dynamic | 28.230 ms | 26.754 ms–28.869 ms | 0.033 | 354.24 kfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=dynamic | 43.966 ms | 42.166 ms–44.824 ms | 0.025 | 227.45 kfork_join/s | 0.64× | yes |
| medium | 10000 | 4 | work_stealing | schedule=dynamic | 78.966 ms | 74.981 ms–83.644 ms | 0.049 | 126.64 kfork_join/s | 0.36× | yes |
| medium | 10000 | 8 | work_stealing | schedule=dynamic | 139.115 ms | 138.315 ms–144.376 ms | 0.019 | 71.88 kfork_join/s | 0.20× | yes |
| medium | 10000 | 16 | work_stealing | schedule=dynamic | 407.053 ms | 390.644 ms–419.839 ms | 0.043 | 24.57 kfork_join/s | 0.07× | yes |
| medium | 10000 | 1 | work_stealing | schedule=static | 26.314 ms | 24.006 ms–27.957 ms | 0.058 | 380.03 kfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=static | 43.763 ms | 42.567 ms–45.480 ms | 0.030 | 228.50 kfork_join/s | 0.60× | yes |
| medium | 10000 | 4 | work_stealing | schedule=static | 74.239 ms | 72.753 ms–78.094 ms | 0.032 | 134.70 kfork_join/s | 0.35× | yes |
| medium | 10000 | 8 | work_stealing | schedule=static | 135.784 ms | 133.464 ms–140.161 ms | 0.046 | 73.65 kfork_join/s | 0.19× | yes |
| medium | 10000 | 16 | work_stealing | schedule=static | 402.617 ms | 376.587 ms–425.712 ms | 0.062 | 24.84 kfork_join/s | 0.07× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
