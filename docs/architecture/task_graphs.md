# Task dependency model

Source: `include/atlas/runtime/task_graph.hpp`, `src/runtime/task_graph.cpp`.

## Model

A `TaskGraph` is a directed graph. Node `i` holds a `std::function<void()>` and a name. An edge `before → after` means *`after` may start only after `before` has finished*, including the visibility of all memory writes `before` made.

- Built single-threaded (`add_task`, `add_dependency` are not thread-safe); immutable while running.
- Duplicate edges are allowed and counted consistently. Self-edges and unknown ids throw `invalid_argument`.
- `topological_order()` / `validate()` run Kahn's algorithm in O(V + E). A cycle yields `ErrorCode::cycle_detected`.

## Execution (`run(pool)`)

1. Validate (cycles → throw).
2. Initialize one atomic counter per node to its number of predecessors.
3. Launch every node with no predecessors into a `TaskGroup`.
4. When a node finishes, decrement each successor's counter with `fetch_sub(acq_rel)`. The predecessor that brings a counter to zero launches that successor. The acquire-release chain makes every predecessor's writes visible to the successor.
5. `group.wait()` (helping) waits for all launched nodes.

Every node is launched exactly once: only one decrement can observe the transition 1 → 0.

## Failure semantics

If a node throws, its group is cancelled. Nodes not yet started are skipped, and successors of the failed node are never launched. `run` rethrows the first exception after in-flight nodes complete. `GraphRunReport::nodes[i].executed` shows which nodes ran.

## Report

`GraphRunReport` gives the wall time, the number of executed nodes, and per-node start/end time (relative to the start of the run) and worker index. `critical_path` is the longest dependency chain of measured node durations: a lower bound on the wall time with unlimited workers. Comparing the two shows how much parallelism the graph exposes.

## Tests

`tests/concurrency/test_task_graph.cpp` covers the empty graph, a diamond graph (50 repetitions), a 2000-node random DAG whose nodes assert that all predecessors have finished, cycle detection, invalid edges, failure propagation, and observed concurrency in wide graphs.
