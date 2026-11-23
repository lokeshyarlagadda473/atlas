# AtlasBench report: fork-join

Generated from `results.json`. All values are measured; see the raw samples in that file.

## Environment

| Property | Value |
|---|---|
| Timestamp (UTC) | 2026-11-23T01:36:46Z |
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
| medium | 10000 | 1 | central_queue | schedule=dynamic | 7.622 ms | 6.817 ms–9.370 ms | 0.186 | 1.31 Mfork_join/s | – | yes |
| medium | 10000 | 2 | central_queue | schedule=dynamic | 21.011 ms | 19.397 ms–25.771 ms | 0.142 | 475.94 kfork_join/s | 0.36× | yes |
| medium | 10000 | 4 | central_queue | schedule=dynamic | 106.833 ms | 97.449 ms–114.940 ms | 0.072 | 93.60 kfork_join/s | 0.07× | yes |
| medium | 10000 | 8 | central_queue | schedule=dynamic | 346.237 ms | 335.825 ms–363.095 ms | 0.035 | 28.88 kfork_join/s | 0.02× | yes |
| medium | 10000 | 16 | central_queue | schedule=dynamic | 1.308 s | 1.287 s–1.348 s | 0.024 | 7.64 kfork_join/s | 0.01× | yes |
| medium | 10000 | 1 | central_queue | schedule=static | 6.386 ms | 5.477 ms–8.769 ms | 0.485 | 1.57 Mfork_join/s | – | yes |
| medium | 10000 | 2 | central_queue | schedule=static | 33.780 ms | 27.524 ms–45.341 ms | 0.203 | 296.04 kfork_join/s | 0.19× | yes |
| medium | 10000 | 4 | central_queue | schedule=static | 104.737 ms | 99.987 ms–121.993 ms | 0.079 | 95.48 kfork_join/s | 0.06× | yes |
| medium | 10000 | 8 | central_queue | schedule=static | 362.442 ms | 353.669 ms–367.593 ms | 0.020 | 27.59 kfork_join/s | 0.02× | yes |
| medium | 10000 | 16 | central_queue | schedule=static | 1.308 s | 1.266 s–1.361 s | 0.027 | 7.65 kfork_join/s | 0.00× | yes |
| medium | 10000 | 1 | work_stealing | schedule=dynamic | 4.497 ms | 4.408 ms–5.064 ms | 0.058 | 2.22 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=dynamic | 27.327 ms | 24.929 ms–29.029 ms | 0.098 | 365.94 kfork_join/s | 0.16× | yes |
| medium | 10000 | 4 | work_stealing | schedule=dynamic | 65.328 ms | 61.953 ms–73.546 ms | 0.124 | 153.07 kfork_join/s | 0.07× | yes |
| medium | 10000 | 8 | work_stealing | schedule=dynamic | 133.179 ms | 129.025 ms–142.326 ms | 0.054 | 75.09 kfork_join/s | 0.03× | yes |
| medium | 10000 | 16 | work_stealing | schedule=dynamic | 376.376 ms | 359.254 ms–394.898 ms | 0.047 | 26.57 kfork_join/s | 0.01× | yes |
| medium | 10000 | 1 | work_stealing | schedule=static | 4.018 ms | 3.988 ms–4.244 ms | 0.032 | 2.49 Mfork_join/s | – | yes |
| medium | 10000 | 2 | work_stealing | schedule=static | 27.972 ms | 27.480 ms–32.060 ms | 0.085 | 357.51 kfork_join/s | 0.14× | yes |
| medium | 10000 | 4 | work_stealing | schedule=static | 71.105 ms | 65.555 ms–80.721 ms | 0.089 | 140.64 kfork_join/s | 0.06× | yes |
| medium | 10000 | 8 | work_stealing | schedule=static | 138.874 ms | 125.807 ms–163.617 ms | 0.111 | 72.01 kfork_join/s | 0.03× | yes |
| medium | 10000 | 16 | work_stealing | schedule=static | 346.811 ms | 328.132 ms–363.863 ms | 0.056 | 28.83 kfork_join/s | 0.01× | yes |

## Interpretation limits

- Single machine, single run of the suite; no cross-machine or cross-compiler comparison is implied.
- Background load on the host is not controlled; consult CV and p10–p90 before drawing conclusions.
- Baselines are in-tree sequential references, not external libraries. No comparison with Eigen, oneTBB, Kokkos, OpenMP or a vendor BLAS was performed.
