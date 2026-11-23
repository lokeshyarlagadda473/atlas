# Superseded runs

## 20261123T011245Z_scheduling-study-E1

**Why superseded:** this run executed each measured `parallel_for` from the external benchmark thread. That thread helps execute pool tasks while it waits, so for schedules that create many tasks (`recursive`) the effective number of executing threads was p + 1, while `static`, `dynamic` and `guided` (P tasks per loop) gained almost nothing from the helper. The single-thread control showed it: at p = 1, every non-recursive configuration had a minimum time of 82–123 ms, but every `recursive` configuration had a minimum of 50–73 ms for identical work.

**Correction:** AtlasBench now runs each measured operation from inside a pool worker (`Spec::run_inside_pool`, default true), so exactly p threads execute. The corrected run is in the parent directory.

The same correction applies to `benchmarks/results/superseded/`.

## 20261123T011724Z_scheduling-study-E1

**Why superseded:** measured before the fix to `TaskGroup::wait()` (PERFORMANCE_AUDIT P-5). A blocked waiter did not wake for subtasks spawned after it blocked, so the `recursive` schedule's timings at p = 2 were bimodal (about 51 ms or about 105 ms per run). This run first exposed the defect, through a speedup of 1.0–1.2× at p = 2 followed by about 3× at p = 4. The defect was then reproduced, fixed and guarded by regression test R-009, and E1 was re-run.
