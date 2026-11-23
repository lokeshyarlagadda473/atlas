# AtlasBench report: fork-join

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-23T01:21:09Z |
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
| medium | 10000 | 1 | central_queue | schedule=dynamic | 8.314 ms | 6.368 ms–9.781 ms | 0.166 | 1.20 Mfork_join/s | – | yes |
| medium | 10000 | 2 | central_queue | schedule=dynamic | 25.388 ms | 19.534 ms–29.304 ms | 0.176 | 393.89 kfork_join/s | 0.33× | yes |
| medium | 10000 | 4 | central_queue | schedule=dynamic | 95.705 ms | 91.951 ms–97.930 ms | 0.030 | 104.49 kfork_join/s | 0.09× | yes |
| medium | 10000 | 8 | central_queue | schedule=dynamic | 364.976 ms | 348.958 ms–390.163 ms | 0.047 | 27.40 kfork_join/s | 0.02× | yes |
| medium | 10000 | 16 | central_queue | schedule=dynamic | 1.207 s | 1.169 s–1.249 s | 0.044 | 8.28 kfork_join/s | 0.01× | yes |
| medium | 10000 | 1 | central_queue | schedule=static | 9.597 ms | 6.757 ms–12.385 ms | 0.343 | 1.04 Mfork_join/s | – | yes |
| medium | 10000 | 2 | central_queue | schedule=static | 27.732 ms | 26.431 ms–29.267 ms | 0.049 | 360.60 kfork_join/s | 0.35× | yes |
| medium | 10000 | 4 | central_queue | schedule=static | 96.323 ms | 94.385 ms–101.927 ms | 0.032 | 103.82 kfork_join/s | 0.10× | yes |
| medium | 10000 | 8 | central_queue | schedule=static | 364.792 ms | 350.522 ms–379.046 ms | 0.038 | 27.41 kfork_join/s | 0.03× | yes |
| medium | 10000 | 16 | central_queue | schedule=static | 1.208 s | 1.171 s–1.296 s | 0.043 | 8.28 kfork_join/s | 0.01× | yes |
| medium | 10000 | 1 | work_stealing | schedule=dynamic | 4.685 ms | 4.579 ms–5.661 ms | 0.158 | 2.13 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=dynamic | 27.797 ms | 24.281 ms–31.103 ms | 0.123 | 359.76 kfork_join/s | 0.17× | yes |
| medium | 10000 | 4 | work_stealing | schedule=dynamic | 71.232 ms | 60.974 ms–85.273 ms | 0.137 | 140.39 kfork_join/s | 0.07× | yes |
| medium | 10000 | 8 | work_stealing | schedule=dynamic | 147.078 ms | 138.292 ms–164.101 ms | 0.086 | 67.99 kfork_join/s | 0.03× | yes |
| medium | 10000 | 16 | work_stealing | schedule=dynamic | 368.948 ms | 359.151 ms–413.862 ms | 0.085 | 27.10 kfork_join/s | 0.01× | yes |
| medium | 10000 | 1 | work_stealing | schedule=static | 4.264 ms | 4.238 ms–4.659 ms | 0.042 | 2.35 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=static | 26.999 ms | 24.519 ms–29.513 ms | 0.088 | 370.38 kfork_join/s | 0.16× | yes |
| medium | 10000 | 4 | work_stealing | schedule=static | 65.224 ms | 58.954 ms–82.580 ms | 0.136 | 153.32 kfork_join/s | 0.07× | yes |
| medium | 10000 | 8 | work_stealing | schedule=static | 147.848 ms | 132.431 ms–171.198 ms | 0.104 | 67.64 kfork_join/s | 0.03× | yes |
| medium | 10000 | 16 | work_stealing | schedule=static | 355.088 ms | 327.009 ms–385.508 ms | 0.070 | 28.16 kfork_join/s | 0.01× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
