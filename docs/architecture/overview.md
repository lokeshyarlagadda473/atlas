# Architecture overview

## Component graph

```
                 ┌────────────┐
                 │    core    │  errors, Result, Config, logging, platform, RNG, JSON
                 └─────┬──────┘
          ┌────────────┼─────────────┐
     ┌────▼────┐  ┌────▼─────┐       │
     │ memory  │  │ runtime  │       │
     └────┬────┘  └────┬─────┘       │
          │  ┌─────────┼──────────┬──┴────────┐
     ┌────▼──▼──┐ ┌────▼────┐ ┌───▼─────┐ ┌───▼──────┐
     │ compute  │ │  graph  │ │ backend │ │profiling │
     └──────────┘ └─────────┘ └─────────┘ └──────────┘
                        ▲
                  AtlasBench (benchmarks/) depends on all of them
```

| Library | Depends on | Exported target |
|---|---|---|
| `atlas_core` | Threads | `Atlas::core` |
| `atlas_memory` | core | `Atlas::memory` |
| `atlas_runtime` | core, Threads | `Atlas::runtime` |
| `atlas_profiling` | core, runtime, memory | `Atlas::profiling` |
| `atlas_compute` | core, runtime, memory | `Atlas::compute` |
| `atlas_graph` | core, runtime | `Atlas::graph` |
| `atlas_backend` | core, runtime, memory | `Atlas::backend` |
| `atlas` (interface) | all of the above | `Atlas::atlas` |

The dependency graph is acyclic and enforced by CMake: each library links only its declared dependencies, so a forbidden include fails to link.

## Execution model

Every data-parallel algorithm takes an `ExecutionPolicy` as its first parameter:

- `seq` (default-constructed policy): run on the calling thread.
- `ExecutionPolicy(pool, {schedule, grain, cancellation})`: run on a `ThreadPool`.

Policies are non-owning, cheap values. Algorithms never create threads of their own. One pool can serve the whole application, and nested parallelism (a parallel solver inside a task-graph node) runs on that same pool. Waiting threads help execute queued work.

## Cross-cutting conventions

- **Errors**: precondition violations throw `AtlasError` with an `ErrorCode`. Environmental failures (I/O, parsing, unsupported backend) return `Result<T>`/`Status`. Numerical non-convergence is reported in result structs. See [ADR-0004](decisions/0004-error-model.md).
- **Determinism**: reductions use thread-count-independent partitioning ([ADR-0003](decisions/0003-deterministic-reductions.md)). Generators use the portable `atlas::Rng`, so a seed gives the same workload on every platform.
- **Ownership**: RAII everywhere. Views (`CsrOperator`, `ExecutionPolicy`, `std::span` parameters) never own data. Pools and arenas own their memory.
- **Instrumentation**: off by default (`enable_timing`, `Profiler`), so measurement never silently perturbs normal runs.

## Module documents

[Runtime](runtime.md) · [Scheduler](scheduler.md) · [Task graphs](task_graphs.md) · [Memory](memory.md) · [Numerical](numerical.md) · [Graph](graph.md) · [Backend](backend.md) · [Profiling](profiling.md) · [Benchmark methodology](../performance/benchmarking.md)

## Extension points for future work

| Future capability | Where it plugs in |
|---|---|
| GPU backends (CUDA/HIP) | new `Backend` implementations; `DeviceKind` already enumerates them ([backend design](backend.md)) |
| More scheduling policies | new `Schedule` values in `parallel.hpp` and/or `SchedulerKind` values in `ThreadPool::Impl` |
| NUMA-aware allocation | new allocators in `memory/` and an optional placement hint in `ExecutionPolicy` |
| Distributed task graphs | a separate module consuming `TaskGraph`'s node/edge structure; the runtime itself stays single-process |
| More solvers / preconditioners | implement `LinearOperator`/`Preconditioner`; no core changes needed |

These are deliberately **not** implemented as speculative abstractions in v0.1.0.
