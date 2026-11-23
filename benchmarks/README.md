# AtlasBench

AtlasBench is Atlas's reproducible benchmarking framework.

| Path | Contents |
|---|---|
| `framework/` | `atlasbench` library (registry, runner, statistics, CSV/JSON export) and the `atlas-bench` driver |
| `runtime/`, `memory/`, `numerical/`, `graph/` | workloads (`*_benchmarks.cpp`) |
| `configs/` | named configurations: `default.cfg` (full suite), `smoke.cfg` (CI correctness), `fork_join.cfg` |
| `baselines/` | baseline policy |
| `results/` | stored runs (raw data + generated reports) |

```sh
./build/release/benchmarks/atlas-bench --list
python scripts/benchmark/run_benchmarks.py --config benchmarks/configs/default.cfg --build-dir build/release
python scripts/benchmark/compare.py old/results.json new/results.json
```

## Workloads (22)

| Group | Benchmarks |
|---|---|
| runtime | `runtime.reduce`, `runtime.task_overhead`, `runtime.fork_join`, `runtime.task_graph` |
| research | `research.irregular_loop` |
| memory | `memory.alloc_pool_locked`, `memory.alloc_pool_unlocked`, `memory.alloc_arena`, `memory.buffer_pool`, `memory.stream_triad` |
| numerical | `numerical.gemm`, `numerical.spmv`, `numerical.cg` |
| graph | `graph.bfs`, `graph.bfs_adjacency_list`, `graph.connected_components`, `graph.pagerank` |
| baseline | `baseline.reduce_sequential`, `memory.alloc_new_delete`, `baseline.buffer_new`, `baseline.gemm_reference`, `baseline.bfs_sequential` |

`atlas-bench --list` prints, for each benchmark, what it measures, its methodology, its baseline, its sizes and its limitations.

## Rules

1. Every case implements `verify()`. Failed verification is exported as `verified=false` and makes `atlas-bench` exit with status 2.
2. Raw samples are always stored. Every statistic is computed from them.
3. Reports are generated from result files, never written by hand.
4. Measured work runs inside a pool worker (`Spec::run_inside_pool`), so exactly `threads` threads execute it.

See [docs/performance/benchmarking.md](../docs/performance/benchmarking.md) for the methodology.
