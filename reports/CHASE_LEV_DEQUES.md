# Lock-free Chase–Lev deques: results (December 2026)

This report records the change made under [ADR-0005](../docs/architecture/decisions/0005-chase-lev-deques.md). Each worker's mutex-protected deque was replaced by a lock-free Chase–Lev deque for tasks the worker spawns itself. Tasks posted from outside the pool still go to a small locked inbox per worker. The motivation is in [TASK_OVERHEAD_LINUX_PERF.md](TASK_OVERHEAD_LINUX_PERF.md): queue mutexes took about a quarter of samples, and sleep/wake cycles about a sixth.

## Correctness

- Local tests (Windows, GCC 14.2): 379/379 pass.
- Stress suite: 5 consecutive passes.
- CI on branch `perf/chase-lev`: all 14 build and test jobs pass (Linux GCC/Clang, macOS Clang, Windows MSVC, coverage, consumers, vcpkg port). ThreadSanitizer, ASan+UBSan, stress-tsan and stress-asan are also clean.

## Linux (GitHub runner, 4 vCPU; `perf-profile` workflow)

Runs 48446825017 (`main`) and 48456504667 (this change). These are single runs of 15 repetitions each, using the median.

**Correction, 2026-12-27:** the runners had different CPUs: Intel Xeon 6975P-C for `main` and AMD EPYC 7763 for this change. The 13.09 ms result was also noisy (coefficient of variation 0.483). This table does not isolate the effect of the change; use the laptop comparison, which alternated both versions.

| Benchmark | Threads | main | Chase–Lev | Change |
|---|---|---|---|---|
| fork_join | 1 | 1.79 ms | 1.60 ms | 0.89× |
| fork_join | 2 | 21.69 ms | 6.85 ms | 0.32× |
| fork_join | 4 | 45.39 ms | 13.09 ms | **0.29×** |
| task_overhead | 1 | 79.4 ms | 34.2 ms | 0.43× |
| task_overhead | 2 | 63.9 ms | 31.6 ms | 0.49× |
| task_overhead | 4 | 73.1 ms | 36.4 ms | 0.50× |

Context switches during the profiled run of each workload:
- fork_join: 220,213 before, 2,668 after.
- task_overhead: 273,935 before, 40,900 after.

## Laptop (Windows, 16 hardware threads, AC power)

Three rounds, interleaving the old and new binaries. Times are the median of the per-round medians.

| Benchmark | Threads | main | Chase–Lev | Per-round ratios |
|---|---|---|---|---|
| fork_join | 4 | 62.0 ms | 33.8 ms | 0.45–0.63 |
| fork_join | 8 | 142.2 ms | 70.5 ms | 0.42–0.55 |
| fork_join | 16 | 332.5 ms | 153.1 ms | 0.44–0.57 |
| task_overhead | 4 | 105.9 ms | 101.0 ms | 0.90–1.09 |
| task_overhead | 16 | 133.9 ms | 149.5 ms | 0.93–1.28 |

oneTBB `fork_join` at 8 threads took 43.5 ms on the same machine, so Atlas is now **1.62× oneTBB** (it was about 3.3×). That meets ADR-0005's goal of within 2×.

The other comparison workloads changed by between 0.73× and 1.27× (axpy, gemm, spmv, CG, reductions and irregular loops). Each round's ratio varied from about 0.6 to 1.7 in both directions, which is the laptop's usual noise. No workload was consistently slower across all three rounds.

## Caveats

- `task_overhead` at 16 threads on the laptop may be slightly slower: its median ratio is 1.12, but individual rounds ranged from 0.93 to 1.28. The Linux runs show a lower time on the same benchmark, but on different CPUs. The laptop's 16 threads include hyperthreads and background load, so this result is not conclusive.
- Atlas is still far behind OpenMP on `task_overhead`. Task spawning has a fixed cost per task, so very small tasks remain a poor fit.
