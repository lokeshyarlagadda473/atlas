# Experiment: inline (small-buffer) Task storage — 2026-12-09

**Hypothesis:** per-task heap allocation is a main cost of task startup (Task malloc measured 58→281 ns from 1→16 threads). Storing callables ≤ 48 bytes inside `Task` should cut task_overhead and fork_join latency.

**Method:** `atlas-compare --filter atlas --threads 1,4,8,16 --repetitions 15`, main (b5a15df+) vs this branch, interleaved base/sbo × 3 rounds, laptop on AC power (i7-11800H, Windows, GCC 14). Medians of the three per-round medians, in ms.

| Benchmark | Threads | main | inline Task | ratio |
|---|---|---|---|---|
| task_overhead | 1 | 44.1 | 61.5 | **1.40 (worse)** |
| task_overhead | 4 | 111.1 | 87.7 | 0.79 |
| task_overhead | 8 | 121.1 | 90.5 | 0.75 |
| task_overhead | 16 | 136.8 | 99.2 | 0.73 |
| fork_join | 4 | 72.4 | 76.4 | 1.06 |
| fork_join | 8 | 149.6 | 170.6 | **1.14 (worse)** |
| fork_join | 16 | 322.7 | 418.0 | **1.30 (worse)** |
| irregular_loop (8 variants) | 4–16 | — | — | 0.74–0.92 |

The fork_join regression appeared in all three rounds (16 threads: 316–340 ms vs 399–426 ms). Single-thread results for unrelated kernels (cg, spmv) also moved by ~20%, so differences under ~20% are within this machine's noise; the fork_join trend with thread count is not.

**Likely cause (not verified):** `Task` grows from 8 to 64 bytes, so every deque push, pop and steal moves a full cache line, and queues hold 8× more bytes; fork_join is dominated by queue traffic rather than allocation.

**Decision:** not merged. This is the third optimisation that helps task_overhead but hurts fork_join (see the earlier steal-probe and epoch idle-policy attempts on `perf/task-overhead`). Per decision gate G1 (`ecosystem/INTERNATIONAL_ROADMAP.md`), the remaining options before 31 January 2027 are a Linux `perf` profile on CI hardware, and an inline buffer with the Task kept at 8 bytes via a per-worker task slab. If neither clears the gate, v0.2.0 ships with the documented limitation.
