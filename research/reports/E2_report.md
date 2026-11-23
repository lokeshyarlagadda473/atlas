# Experiment report: E2 (prospective): loop schedules and pool schedulers

- **Registration**: [H2](../research_questions/H2_prospective.md), committed in `87aba29` before any E2 measurement existed. The run was done once; nothing was discarded or repeated.
- **Raw data**: `research/results/20261123T204852Z_scheduling-E2/` (20 `block<k>_p<p>/results.json` files, `order.json`, `config.cfg`, `command.txt`). **Analysis**: `analysis.md` there, produced by the pre-registered `experiment_scripts/analyze_E2.py` with no changes after the data existed.
- **Machine**: Intel Core i7-11800H laptop (8 cores / 16 threads), Windows 11, GCC 14.2.0, Release without `-march=native`, Atlas 0.1.0 (commit `5a43491`). No CPU pinning or frequency control; the machine was otherwise idle.
- **Design**: 3 distributions × 4 schedules × 2 grains × 2 pool schedulers × p ∈ {1, 4, 8, 16}; 5 blocks of 6 repetitions after 2 warm-up runs (30 samples per configuration); thread-count order shuffled per block (order stored). 192 configurations, all verified.
- **Status**: one machine, one run. Supports statements about this laptop only. Not an independent replication of E1 (the author had seen E1).

## Noise controls

| Check | Result |
|---|---|
| p = 1 max/min of medians across schedules (should be ≈ 1 if all do identical work) | 1.04–1.07 for five of six (distribution, scheduler) groups; **1.56 for uniform / work_stealing** |
| Configurations with block medians differing by > 10% | 131 of 192 |

The registered rule flags the run **NOISY** (any group above 10%). Two things deserve a plain explanation.

1. The uniform / work_stealing p = 1 outlier is not random noise: `static` and `dynamic` (both grains) run in about 90–95 ms while `guided` and `recursive` take about 130–140 ms, in every block. The assumption behind the control, that all schedules do identical work at p = 1, is therefore wrong for this workload: how the loop is chunked changes the speed of the uniform kernel (probably code generation or instruction-level parallelism inside the chunk; **not investigated**). Heavy-tail and linear workloads do not show it. This makes the p = 1 spread a poor noise proxy and it should be redesigned in any follow-up.
2. Block-to-block differences above 10% are common (131/192), which means drift (thermal/boost/background) is substantial on this laptop. Blocking and 30 samples per cell reduce but do not remove its effect on the pooled medians.

Per the protocol a flagged run makes outcomes inconclusive "unless the effect exceeds the noise". The effects below are 12–68%, mostly well above the 4–7% p = 1 spread of the clean groups, so they are reported, but H2c at p = 8 (12%) is close to the drift level and should be read cautiously.

## Confirmatory outcomes (rules and statistics exactly as registered)

| Hyp | Test | R = ratio [95% CI] | Holm p | Result |
|---|---|---|---|---|
| H2a | uniform, static ÷ dynamic64, p = 4 | 0.916 [0.891, 0.929] | 0.002 | non-inferiority holds |
| | p = 8 | 0.926 [0.912, 0.944] | 0.002 | holds |
| | p = 16 | **1.461** [1.375, 1.514] | 1.0 | **fails: static took ~46% longer** |
| H2b | linear, static ÷ dynamic(auto), p = 16 | 1.684 [1.648, 1.711] | 0.002 | superiority holds |
| H2c | heavy_tail, static ÷ dynamic64, p = 8 | 1.123 [1.095, 1.168] | 0.002 | superiority holds |
| | p = 16 | 1.639 [1.558, 1.722] | 0.002 | holds |
| H2d | uniform, central ÷ work_stealing, static, p = 4 | 1.631 [1.585, 1.659] | 1.0 | not equivalent |
| | static, p = 16 | 1.272 [1.214, 1.334] | 1.0 | not equivalent |
| | dynamic64, p = 4 | 1.323 [1.276, 1.396] | 1.0 | not equivalent |
| | dynamic64, p = 16 | 1.042 [0.993, 1.092] | 1.0 | equivalence not shown (CI exceeds 5% margin) |

Mechanical outcomes: **H2a refuted** (at p = 16), **H2b supported**, **H2c supported**, **H2d refuted** (central_queue was slower than work_stealing in three of four tests; the fourth was inconclusive-to-equivalent but did not meet the rule). All carry the run-level NOISY caveat above.

## What this does and does not show

- On this machine, dynamic scheduling beats static for the linear and heavy-tailed workloads at high thread counts, as predicted (H2b, H2c).
- Our prediction for uniform work was wrong at 16 threads: `static` was much slower than `dynamic`. A *possible* reason is that p = 16 uses hyper-threads on 8 physical cores, so equal-sized static blocks finish at different times; this was **not tested** (it would need a pinned or physical-core-only run, or a heterogeneous-speed control).
- Our prediction that central_queue ≈ work_stealing for the non-recursive schedules was wrong: the central queue was slower by 27–63% for `static` and by about 32% for `dynamic64` at p = 4, even though only about p tasks are created per loop. The mechanism is unknown (wake-up latency or lock contention are candidates). The runtime's default scheduler is work_stealing, so users are not affected by default.
- Nothing here was measured on another CPU, OS or compiler. E2b (independent machine) and a pinned-core run are the necessary next steps; the p = 1 control must be redesigned (per-schedule code generation differs).

## Deviations from the registration

None in design, data collection or analysis. One note: the run used `build/gcc` (Release, no `-march=native`), not the `build/release` default named in the script's usage text; the build directory is not part of the registered protocol.
