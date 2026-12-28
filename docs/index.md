# Atlas documentation

Atlas is an open-source C++20 and Python library for parallel computing on multicore CPUs. Its sums and dot products are bitwise identical for any number of threads, when you use the same binary on the same machine. It is pre-1.0 and CPU-only. See [what is guaranteed](reproducibility.md) and [known limitations](known_limitations.md).

!!! note "Release status"
    This documentation describes **Atlas v0.2.0**. Everything documented here is implemented and covered by tests. Planned features are marked as such and listed in `ROADMAP.md` in the repository root.

## Where to start

| I want to… | Go to |
|---|---|
| Understand why parallel sums change | [Same sum for any number of threads](guides/same_sum_any_threads.md) |
| Use Atlas from Python | [Python guide](https://github.com/lokeshyarlagadda473/atlas/tree/main/python) |
| Build and install Atlas | [Installation](installation/index.md) |
| Write my first program | [Your first program](getting_started/first_program.md) |
| Parallelize loops and tasks | [Runtime tutorial](tutorials/runtime.md) |
| Solve sparse linear systems | [Numerical tutorial](tutorials/numerical.md) |
| Analyse graphs | [Graph tutorial](tutorials/graph.md) |
| Measure performance reproducibly | [Benchmarking tutorial](tutorials/benchmarking.md) |
| Understand the design | [Architecture overview](architecture/overview.md) |
| Look up a term | [Glossary](glossary.md) |
| Contribute | [Developer guide](contributing/index.md) |

## Modules

- **Core** — errors and results, configuration, logging, platform detection, RNG, JSON.
- **Runtime** — thread pool, task groups, parallel loops and reductions, task graphs.
- **Memory** — aligned allocation, block pools, arenas, buffer pools, tracking.
- **Compute** — dense and sparse linear algebra, CG and GMRES solvers.
- **Graph** — CSR and adjacency-list graphs, BFS, connected components, PageRank.
- **Profiling** — opt-in region timing, trace export, memory usage.
- **Backend** — execution backend interface (CPU implemented).
- **AtlasBench** — the benchmarking framework.
