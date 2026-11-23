# RQ1: How do loop schedules compare under increasing workload irregularity?

## Question

For a data-parallel loop whose per-iteration cost follows a uniform, linearly skewed, or heavy-tailed distribution, how do the `static_block`, `dynamic`, `guided` and `recursive` schedules compare in parallel speedup as the thread count grows?

## Motivation

Static partitioning has minimal overhead but cannot rebalance skewed costs. Dynamic schedules rebalance at the price of synchronization per chunk. Where the crossover lies for each schedule, and how it depends on the cost distribution and on the thread count, determines which default Atlas should choose and whether an adaptive policy is worthwhile.

## Variables

| Kind | Variable | Levels (E1) |
|---|---|---|
| Independent | schedule | static, dynamic, guided, recursive |
| Independent | cost distribution | uniform, linear, heavy_tail (Pareto α = 1.5) |
| Independent | threads | 1, 2, 4, 8, 16 |
| Independent | grain | auto, 64 |
| Independent | pool scheduler | work_stealing, central_queue |
| Dependent | median wall time; speedup vs 1 thread; time relative to static | |
| Controlled | total work (identical cost array, fixed seed 2026); n = 200,000 iterations; compiler, flags, machine; warm-up 2, repetitions 10 | |

## Workload

`research.irregular_loop` (AtlasBench). Iteration i performs `cost[i]` dependent floating-point multiply-adds on registers, so the workload is compute-bound and isolates load balance from memory effects. Mean cost is about 256 operations per iteration for every distribution.

## Experiments

- **E1 (pilot)**: config `experiment_configs/scheduling_study.cfg`. Status: run; see `reports/E1_pilot_report.md`.
- **E1b (planned)**: repeat E1 on at least two further machines (a desktop or server with fixed frequency, and an ARM system), with 30 repetitions.

## Hypotheses

Stated in `H1_schedules.md` (see its registration-status note).
