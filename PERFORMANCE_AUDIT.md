# Performance Audit — Atlas v0.1.0

*Reviewer stance: Atlas's senior performance engineering team. Every number here was measured on the development machine: Intel Core i7-11800H (8 cores / 16 threads, laptop), Windows 11, GCC 14.2.0, Release (-O3). Turbo was on and background load was not controlled. Each optimization followed: bottleneck → hypothesis → change → correctness tests → comparable measurement → trade-offs.*

## Baseline and method

- First baseline: the `poisson_cg` example (CG on 16,384 unknowns, 266 iterations; Jacobi-PCG; GMRES(50) to 1e-10, 1788–1789 iterations), timed end-to-end, plus a micro-benchmark of a parallel `dot` on 16,384 doubles (5,000 calls, after 200 warm-up calls).
- Later measurements: AtlasBench (2 warm-up + 10 measured repetitions, median), stored under `benchmarks/results/`.

## Findings

### P-1: Workers slept between fine-grained parallel operations (fixed)

- **Bottleneck**: iterative solvers issue thousands of short parallel operations. Between them, idle workers blocked on a condition variable and paid the OS wake-up latency on every operation.
- **Hypothesis**: a bounded spin before sleeping removes most of that latency.
- **Change**: `ThreadPoolOptions::spin_iterations` (default 4096; `pause`, yield every 64 rounds).
- **Correctness**: full suite passed; new R-008 covers `spin_iterations = 0`.
- **Measured**: `poisson_cg` end-to-end went from **25.9 s to 8.4 s** (single runs).
- **Trade-off**: brief CPU burn after work ends; can be disabled with 0.
- A matching spin in `TaskGroup::wait()` gave no further measurable gain (8.0–8.5 s over three runs).

### P-2: Single injection queue under external submission (fixed)

- **Bottleneck**: tasks posted by a non-worker thread all went into one mutex-protected queue; 16 workers contended on it.
- **Change**: in work-stealing mode, external submissions are dealt round-robin into worker deques.
- **Measured** (parallel `dot`, 16,384 doubles, per call): see P-3; the two changes were measured together.

### P-3: Over-decomposition of level-1 kernels (fixed)

- **Bottleneck**: a 16,384-element `dot` was split into one task per worker (about 1,000 elements, about 1 µs of work) while each task cost more than that to schedule.
- **Change**: minimum grain of 4096 elements for vector kernels and 512 rows for CSR SpMV (`with_min_grain`). Partitioning still depends only on n, so determinism is preserved.
- **Measured** per-call `dot` time on 16,384 doubles (ns/op):

| threads | before P-2/P-3 (work-stealing) | after (work-stealing) | before (central queue) | after (central queue) |
|---|---|---|---|---|
| 1 | 29,674 | 35,158 | 24,763 | 36,607 |
| 4 | 15,554 | 13,895 | 16,786 | 19,957 |
| 8 | 33,221 | 15,485 | 43,053 | 31,330 |
| 16 | 78,345 | 24,310 | 136,056 | 54,259 |

  Sequential `dot` in the same runs: 18,335 and 22,180 ns/op. Single-thread rows got slower between the runs, while the change cannot have made one-worker execution slower by more than a few hundred ns. This is within the machine's run-to-run variation, which is large (see P-6).
- **End-to-end**: `poisson_cg` went from **8.4 s to 2.5 s**. Cumulatively with P-1: **25.9 s → 2.5 s**.
- **Trade-off**: vectors shorter than 2 × 4096 elements now run on one task, which is intended.

### P-4: Fork/join latency grows with thread count (open)

See the table generated from `benchmarks/results/*_fork-join/` below (section "Current measurements").

- **Bottleneck**: a tiny `parallel_for` (4·p iterations, contention-free body) costs microseconds at p = 1 and tens of microseconds at p = 16.
- **Hypotheses (not yet tested)**: (a) at p = 16 the 16 workers plus spinning occupy all SMT siblings, so the waiting root competes with spinners; (b) mutex-protected deques and one heap allocation per task scale poorly as task count rises with p; (c) `notify_one` wake-ups for workers that went to sleep.
- **Planned experiments**: pin p ≤ physical cores; vary `spin_iterations`; small-buffer `Task`; a Chase–Lev deque prototype.

### P-5: TaskGroup waiter slept while stealable work existed (fixed)

- **Symptom**: E1 data showed the `recursive` schedule at p = 2 taking about 105 ms in some repetitions and about 51 ms in others for identical work (CV 0.27–0.34, against about 0.05 for the other schedules).
- **Cause**: `TaskGroup::wait()` blocked on group completion only. Subtasks spawned after it blocked (by a task running on another worker) did not wake it, so it idled while the other worker ran all of them.
- **Change**: waiters block on the pool's wake-up channel (work queued OR group done), with a targeted notification on group completion.
- **Correctness**: R-009 fails with the old behaviour and passes with the fix; full suite plus 50× stress passed.
- **Measured** at p = 2, 10 repetitions: recursive-schedule CV dropped to 0.06–0.10, and no repetition showed the slow mode (values 63–94 ms in that run).

### P-6: Measurement noise on the test machine (environmental)

In E1, configurations that do identical work at p = 1 differ by up to 1.21–1.49× in median time. Benchmark conclusions on this machine therefore need effects larger than that. Fixed-frequency machines are required for publication-quality numbers.

## Current measurements

Source: `benchmarks/results/20261123T013646Z_default-suite/` and `benchmarks/results/20261123T013548Z_fork-join/` (medium sizes, 2 warm-up + 10 repetitions, medians). Full generated tables: `docs/performance/results.md`. Throughputs were computed by script from `items_per_run / median`.

### P-4 data: fork/join latency (10,000 tiny `parallel_for` calls; per call)

| threads | work_stealing static | work_stealing dynamic | central_queue static | central_queue dynamic |
|---|---|---|---|---|
| 1 | 0.40 µs | 0.45 µs | 0.64 µs | 0.76 µs |
| 2 | 2.80 µs | 2.73 µs | 3.38 µs | 2.10 µs |
| 4 | 7.11 µs | 6.53 µs | 10.47 µs | 10.68 µs |
| 8 | 13.89 µs | 13.32 µs | 36.24 µs | 34.62 µs |
| 16 | 34.68 µs | 37.64 µs | 130.79 µs | 130.82 µs |

Work stealing scales far better than the central queue (3.8× lower latency at 16 threads), but latency still grows roughly linearly with p. This is the most important open runtime performance item.

### Observations (not optimized in v0.1)

| ID | Observation | Evidence | Interpretation / next step |
|---|---|---|---|
| O-1 | Memory-bound kernels stop scaling at about 4 threads | `memory.stream_triad`: 16.2 GB/s at 1 thread, 21.2 GB/s at 16. `numerical.spmv` (1M rows): 8.21 → 4.37 ms at 4 threads, 4.29 ms at 16 | Consistent with DRAM bandwidth saturation on this machine. An estimated 16·nnz + 24·n bytes per SpMV suggests it runs near triad bandwidth. 32-bit column indices would cut traffic (roadmap). |
| O-2 | CG scales to 8 threads, then slows | `numerical.cg`: 964 ms (1) → 442 ms (8) → 512 ms (16) | Bandwidth-bound SpMV plus many short fork/join phases per iteration (P-4); SMT siblings add contention. |
| O-3 | Blocked GEMM | 3.07 GFLOP/s at 1 thread, 21.1 GFLOP/s at 16 (n = 384); naive reference 1.46 GFLOP/s | 6.9× parallel speedup. Absolute performance is far below a tuned BLAS (expected; not measured). |
| O-4 | Per-task overhead | `runtime.task_overhead`: 0.64 µs/task (1 worker) to 1.34 µs/task (16 workers), single producer | One heap allocation plus a mutex per task; small-buffer `Task` planned. |
| O-5 | Task graph | 16,384-node layered DAG: 0.33 µs/node at 16 threads | Adequate for coarse DAGs. |
| O-6 | Graph layouts | Sequential BFS (R-MAT scale 18): CSR 24.4 ms vs adjacency list 31.7 ms; parallel BFS 6.97 ms at 16 threads (1.09 G edges/s) | CSR is 1.30× faster sequentially; parallel BFS gives 3.5× over sequential CSR. |
| O-7 | Allocators (1.5M 64-byte allocations, churn pattern) | new/delete 219 ms; locked pool 116 ms; unlocked pool 66 ms; arena 40 ms (no reuse) | Pool is 1.9× (locked) and 3.3× (unlocked) faster than the platform heap *on this machine's C runtime*. |
| O-8 | Reductions | 32 MB sum: `std::accumulate` 5.93 ms; Atlas recursive schedule at 16 threads 0.48 ms | 12× speedup. The effective rate exceeds triad bandwidth, so the data is probably partly cache-resident (24 MB L3); not interpreted further. |

## Prioritized performance work

1. P-4 fork/join latency: profile with hardware counters on Linux; test the hypotheses listed under P-4.
2. Small-buffer `Task` and a reusable reduction buffer (O-4).
3. 32-bit sparse indices (O-1) with before/after SpMV and CG measurements.
4. A fixed-frequency benchmark machine for all future claims (P-6).
