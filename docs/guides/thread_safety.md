# Thread-safety guide

This page collects, in one place, what every public Atlas type guarantees when used from several threads. The header comment of each type is the authoritative source; this page summarises them for v0.1.x.

**Default rule.** Unless a row below says otherwise: different objects may be used from different threads at the same time; the same object may be *read* (const member functions) concurrently; the same object must not be *modified* concurrently with any other access.

## Runtime

| Type | Concurrent use | Notes |
|---|---|---|
| `ThreadPool` | **All public member functions are thread-safe.** | Every accepted task runs exactly once; `shutdown()` drains queued tasks. Tasks submitted from inside a running task are accepted during shutdown; submissions from other threads after shutdown starts throw `AtlasError(shutdown)`. Exceptions from `post()` tasks are counted and logged; use `submit()` or `TaskGroup` to propagate them. No ordering between independent tasks. |
| `TaskGroup` | `run()` may be called concurrently, including from tasks in the same group. | `wait()` helps execute pool tasks, so waiting inside a pool task does not deadlock. The first exception is rethrown; a throw cancels tasks not yet started. The destructor waits but swallows exceptions. The pool must outlive the group. |
| `TaskGraph` | **Build single-threaded**: `add_task` and `add_dependency` are not thread-safe. | After building it is immutable and may be `run()` any number of times; ready nodes run concurrently on the pool. |
| `CancellationSource` / `CancellationToken` | Thread-safe. | Requesting cancellation and polling may happen from any thread. |
| `ExecutionPolicy` | Copyable value; safe to share read-only. | Refers to a pool, which must outlive it. |
| `parallel_for`, `parallel_for_range`, `parallel_transform` | Your loop body runs concurrently on several threads. | The body must not write the same memory from different iterations. Note `std::vector<bool>`: writes to different elements are a data race (bit-packed). |
| `parallel_reduce` | The chunk function runs concurrently; combine runs on the calling thread in a fixed order. | Chunk functions must only touch their own range and their accumulator. |

## Memory

| Type | Concurrent use |
|---|---|
| `Arena` | **Not thread-safe.** Use one arena per thread. |
| `FixedBlockPool` | Thread-safe by default (a mutex); construct with `.thread_safe = false` for single-thread use without the lock. |
| `BufferPool` | Thread-safe. |
| `TrackingResource` | Thread-safe if its upstream resource is. Counters are atomic. |
| `AllocationStats` / `AllocationCounter` | Thread-safe counters. |
| `AlignedAllocator` | Stateless; thread-safe. |

## Compute and graph

| Type / function | Concurrent use |
|---|---|
| `CooMatrix`, `CsrMatrix`, `CscMatrix`, `Vector`, `CsrGraph` | Default rule: concurrent reads are fine; do not modify one while others use it. |
| `spmv`, `gemm`, `dot`, `norm2`, `axpy`, `conjugate_gradient`, `gmres`, `jacobi`, `bfs`, `connected_components`, `pagerank` | Safe to call concurrently on **different output objects**. Inputs may be shared read-only. Each call parallelises internally using the policy you pass. |
| `read_matrix_market`, edge-list readers | Safe to call concurrently on different streams. |

## Core and profiling

| Type | Concurrent use |
|---|---|
| `Logger`, default logger | Thread-safe. Custom sinks must be thread-safe themselves. |
| `Config` | Concurrent reads are fine. Enumeration of keys is not safe while another thread modifies the store. |
| `Profiler` | Recording regions is thread-safe; ignored when disabled. |
| `ScopedRegion` | One object per thread/scope (it is a stack object). |

## Calling Atlas from inside Atlas tasks

- Calling a parallel algorithm from inside a task of the **same** pool is allowed: waiting threads help run queued tasks instead of blocking.
- Do not destroy a `ThreadPool` from one of its own tasks.
- Do not block a pool task on something only another pool task can make progress on unless you wait through `TaskGroup::wait()` or a future obtained from the same pool and accept the reduced parallelism.

## Reporting a problem

Thread-safety bugs are **P1**. If you see a data race, crash or hang, please open an issue with the ThreadSanitizer report if you have one.
