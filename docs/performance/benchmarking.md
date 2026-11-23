# Benchmark methodology

## Protocol

For each benchmark instance (benchmark × size × thread count × scheduler × parameter variant):

1. Build the input in `setup()` (untimed), with fixed seeds through `atlas::Rng`.
2. Create a fresh `ThreadPool` per (thread count, scheduler). It is shared by the variants of that configuration.
3. Run `warmup` unmeasured repetitions (default 2), then `repetitions` measured ones (default 10). Each repetition is timed with `std::chrono::steady_clock` around `run()` only.
4. Parallel benchmarks execute `run()` **inside a pool worker** (`Spec::run_inside_pool`). The external thread waits on a future and does not help, so exactly *p* threads execute the workload. Without this, the waiting thread helps execute tasks and adds a (p+1)-th thread for schedules that create many tasks. That flaw was found in the first E1 run; see `research/results/superseded/`.
5. Call `verify()` once after measurement. A failed check marks the instance `verified=false`, and `atlas-bench` exits with status 2.
6. Store every raw sample.

## Statistics

Computed from raw samples by `atlasbench::summarize` and the Python scripts:

- **median** (primary statistic; robust to outliers caused by OS noise)
- p10, p90, p95 (linear interpolation, NumPy's default "type 7")
- mean, sample standard deviation, coefficient of variation (CV = sd / mean)
- research analyses add 95% bootstrap confidence intervals of the median (2000 resamples, fixed seed)

A CV above about 0.05 means the measurement is noisy; collect more repetitions or reduce background load before drawing conclusions.

## Metadata recorded with every run

Atlas version and git commit, build type, compiler, sanitizer, C++ standard, OS, architecture, CPU model, logical cores, cache-line size, physical memory, CPU features (SSE/AVX/FMA/AVX-512 as reported by CPUID and the OS), timestamp (UTC), label, warm-up and repetition counts. Host names and user names are **not** recorded.

## Throughput units

| Benchmark | Unit | Definition |
|---|---|---|
| `numerical.gemm` | flop | 2n³ |
| `numerical.spmv` | flop | 2·nnz |
| `numerical.cg` | flop | 50 × (2·nnz + 10n), approximate |
| `graph.*` | edge | directed edges in the CSR graph (× iterations for PageRank) |
| `memory.stream_triad` | byte | 24n (STREAM convention; write-allocate traffic not counted) |
| `runtime.*` | element / task / fork_join / node | as named |

## Regression detection

`scripts/benchmark/compare.py` flags a regression when the median slows by more than the threshold (default 10%) **and** the new p10 exceeds the old p90. Only results from the same machine and build configuration may be compared; the script warns on metadata mismatches.

## What the numbers do not tell you

- Results are specific to one machine, compiler and OS state. Laptop CPUs with turbo boost and thermal limits show large run-to-run variation: in E1, the medians of identical single-thread work differed by up to 1.20–1.62× across configurations.
- Baselines are in-tree references. No external library has been compared.
- Each benchmark's `limitations` field (`atlas-bench --list`) lists workload-specific caveats.
