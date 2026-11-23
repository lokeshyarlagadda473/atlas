# Planned research questions

## RQ2: Work stealing vs a central queue

How do the two pool schedulers differ in throughput and tail latency as the number of tasks per loop, the task duration and the thread count vary? **Data**: the E1 scheduler dimension (pilot) and `runtime.task_overhead`/`runtime.fork_join`. **Planned**: a dedicated sweep of task duration from 1 µs to 1 ms.

## RQ3: Task granularity

What grain minimizes run time for each schedule as a function of per-iteration cost and thread count, and can it be predicted online? **Planned E3**: grain ∈ {16, 64, 256, 1024, 4096, auto} on the E1 workload, plus `numerical.cg` at several sizes. This study motivates an adaptive grain selector.

## RQ4: Scheduling and memory locality

For memory-bound irregular workloads (CSR SpMV on R-MAT-derived power-law matrices, BFS and PageRank on R-MAT graphs), do locality-preserving schedules (static, recursive with LIFO execution) beat load-balancing ones (dynamic) once memory bandwidth saturates? **Prerequisites**: a power-law sparse matrix generator; hardware counters (cache misses, bandwidth) through `perf`/PAPI on Linux. Neither exists yet.

These questions have no results yet.
