# Superseded benchmark runs

- `20261123T010619Z_default-suite` and `20261123T011144Z_fork-join` were measured before AtlasBench began running parallel workloads from inside a pool worker (`Spec::run_inside_pool`). In these runs the calling thread could help execute tasks, so "threads = p" could mean up to p + 1 executing threads. In the default-suite run, `runtime.fork_join` also used a body that incremented one shared atomic counter, which added cache-line contention to the measurement.

The measurements are genuine but answer a different question from the current definition. Use the runs in the parent directory.

- `20261123T012013Z_fork-join` and `20261123T012109Z_default-suite` (and `research/results/superseded/20261123T011724Z_scheduling-study-E1`) were measured after the harness correction but **before** the fix to `TaskGroup::wait()` (PERFORMANCE_AUDIT finding P-5). A waiting worker could sleep until its whole group finished, even while stealable subtasks appeared, so recursive splitting sometimes ran on a single worker. This showed up as bimodal timings (for example `research.irregular_loop` with the recursive schedule at p = 2: about 51 ms or about 105 ms per run). Other benchmarks whose parallel phases wait on task groups may also be affected.
