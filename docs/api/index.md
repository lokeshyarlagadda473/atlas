# API reference

The complete API reference is generated from header comments by Doxygen:

```sh
doxygen docs/api/Doxyfile        # output: docs/api/generated/html/index.html
```

CI generates it on every push (`.github/workflows/docs.yml`, artifact `site`).

!!! note
    Doxygen was not available on the machine used to prepare v0.1.0, so the generated reference had not been built locally at the time of the audit. The headers are fully commented, and the configuration is checked by CI.

## Header map

| Header | Main declarations |
|---|---|
| `atlas/core/error.hpp` | `ErrorCode`, `Error`, `AtlasError`, `require`, `throw_error` |
| `atlas/core/result.hpp` | `Status`, `Result<T>` |
| `atlas/core/config.hpp` | `Config` |
| `atlas/core/logging.hpp` | `LogLevel`, `LogSink`, `StreamSink`, `Logger`, `default_logger`, `log_*` |
| `atlas/core/platform.hpp` | `PlatformInfo`, `platform_info`, `compiler_id`, `ATLAS_OS_*`, `ATLAS_ARCH_*` |
| `atlas/core/random.hpp` | `SplitMix64`, `Rng` |
| `atlas/core/json.hpp` | `JsonWriter` |
| `atlas/core/timer.hpp` | `Stopwatch` |
| `atlas/core/types.hpp` | `cache_line_size`, `ceil_div`, `align_up`, `is_power_of_two` |
| `atlas/core/version.hpp` (generated) | `ATLAS_VERSION_*`, `version_string`, `build_info` |
| `atlas/runtime/task.hpp` | `Task` |
| `atlas/runtime/thread_pool.hpp` | `ThreadPool`, `ThreadPoolOptions`, `SchedulerKind`, `RuntimeStats`, `WorkerStats` |
| `atlas/runtime/task_group.hpp` | `TaskGroup`, `CancellationSource`, `CancellationToken` |
| `atlas/runtime/parallel.hpp` | `ExecutionPolicy`, `seq`, `Schedule`, `ParallelOptions`, `parallel_for`, `parallel_for_range`, `parallel_reduce`, `parallel_transform` |
| `atlas/runtime/task_graph.hpp` | `TaskGraph`, `GraphRunReport`, `NodeTiming` |
| `atlas/memory/aligned.hpp` | `aligned_allocate`, `AlignedAllocator`, `aligned_vector`, `CachePadded` |
| `atlas/memory/fixed_block_pool.hpp` | `FixedBlockPool`, `PoolStats` |
| `atlas/memory/arena.hpp` | `Arena` |
| `atlas/memory/buffer_pool.hpp` | `BufferPool`, `Buffer`, `BufferPoolStats` |
| `atlas/memory/tracking_resource.hpp` | `TrackingResource` |
| `atlas/memory/allocation_stats.hpp` | `AllocationStats`, `AllocationCounter` |
| `atlas/compute/vector_ops.hpp` | `Vector`, `dot`, `norm2`, `norm_inf`, `sum`, `axpy`, `xpby`, `scale`, `fill`, `copy`, `with_min_grain` |
| `atlas/compute/dense.hpp` | `Matrix`, `gemv`, `gemm`, `gemm_reference`, `transpose`, `max_abs_diff`, `solve_dense` |
| `atlas/compute/sparse.hpp` | `Triplet`, `CooMatrix`, `CsrMatrix`, `CscMatrix`, `spmv` |
| `atlas/compute/matrix_market.hpp` | `read_matrix_market`, `write_matrix_market` |
| `atlas/compute/solvers.hpp` | `LinearOperator`, `CsrOperator`, `DenseOperator`, `Preconditioner`, `JacobiPreconditioner`, `SolverOptions`, `SolverReport`, `SolverStatus`, `conjugate_gradient`, `gmres`, `residual_norm` |
| `atlas/compute/generators.hpp` | `poisson_1d`, `poisson_2d`, `convection_diffusion_1d`, `random_sparse`, `random_dense`, `random_vector` |
| `atlas/graph/graph.hpp` | `vertex_t`, `edge_t`, `invalid_vertex`, `EdgeList`, `GraphBuildOptions`, `AdjacencyListGraph`, `CsrGraph`, `GraphView` |
| `atlas/graph/algorithms.hpp` | `bfs`, `connected_components`, `count_components`, `pagerank`, `PageRankOptions`, `PageRankResult` |
| `atlas/graph/generators.hpp` | `make_path`, `make_cycle`, `make_star`, `make_grid_2d`, `make_erdos_renyi`, `make_rmat` |
| `atlas/graph/io.hpp` | `read_edge_list`, `write_edge_list` |
| `atlas/profiling/profiler.hpp` | `Profiler`, `ScopedRegion`, `RegionSummary`, `MemoryUsage`, `process_memory_usage`, `write_json` |
| `atlas/backend/backend.hpp` | `Backend`, `CpuBackend`, `DeviceKind`, `DeviceInfo`, `available_backends`, `create_backend` |
