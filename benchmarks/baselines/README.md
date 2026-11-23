# Baselines

## In-tree baselines (implemented)

Every Atlas benchmark names a baseline in its `Spec::baseline` field. In v0.1.0 the baselines are:

| Baseline | Compared with |
|---|---|
| `baseline.reduce_sequential` (`std::accumulate`) | `runtime.reduce` |
| `memory.alloc_new_delete` (global `operator new`/`delete`) | `memory.alloc_pool_*`, `memory.alloc_arena` |
| `baseline.buffer_new` (`new[]`/`delete[]`) | `memory.buffer_pool` |
| `baseline.gemm_reference` (naive triple loop) | `numerical.gemm` |
| `baseline.bfs_sequential` (queue BFS on CSR) | `graph.bfs`, `graph.bfs_adjacency_list` |
| the same benchmark at `threads=1` | `numerical.spmv`, `numerical.cg`, `graph.pagerank`, `memory.stream_triad` |

## External baselines (not implemented)

Comparisons against established libraries would show whether Atlas is competitive. **None has been run.** Atlas makes no claim of being faster or slower than them. Candidates for v0.2.0:

| Library | License | Comparable benchmarks |
|---|---|---|
| OpenMP (`#pragma omp parallel for schedule(...)`) | compiler runtime | `runtime.reduce`, `research.irregular_loop` |
| oneTBB (`parallel_for`, `parallel_reduce`) | Apache-2.0 | runtime benchmarks |
| Eigen (`SparseMatrix`, `ConjugateGradient`) | MPL-2.0 | `numerical.spmv`, `numerical.cg` |
| OpenBLAS (`dgemm`) | BSD-3-Clause | `numerical.gemm` |

Requirements for adding one: build it as an *optional* dependency (off by default), use identical inputs and verification, run on the same machine in the same session, and document versions and build flags.
