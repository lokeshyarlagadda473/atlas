# Runtime design

Source: `include/atlas/runtime/*.hpp`, `src/runtime/*.cpp`.

## Components

| Type | Role |
|---|---|
| `Task` | move-only type-erased `void()` callable (C++20 stand-in for `std::move_only_function`) |
| `ThreadPool` | owns workers and queues; `post`, `submit`, `try_run_one`, `wait_idle`, `shutdown`, `stats` |
| `TaskGroup` | fork/join set with exception capture and cancellation |
| `CancellationSource` / `CancellationToken` | cooperative cancellation flag |
| `parallel_for`, `parallel_for_range`, `parallel_reduce`, `parallel_transform` | data-parallel algorithms (header templates) |
| `ExecutionPolicy` | where/how algorithms run |
| `TaskGraph` | DAG of tasks with dependency-driven execution |

## Concurrency guarantees

**ThreadPool**

1. All member functions are thread-safe.
2. Every accepted task runs exactly once, including tasks still queued at `shutdown()` (drain semantics).
3. After `shutdown()` begins, `post`/`submit` from threads not currently running one of the pool's tasks throw `AtlasError(shutdown)`. Tasks running inside the pool may still submit, so in-flight work can finish.
4. `wait_idle()` and `shutdown()` called from inside one of the pool's own tasks throw `AtlasError(invalid_argument)` instead of deadlocking.
5. Exceptions escaping `post`ed tasks are caught, logged and counted. `submit` delivers them through the future.
6. No ordering is guaranteed between independent tasks.
7. Statistics are relaxed counters: approximate while tasks run, exact after `wait_idle()`.

**TaskGroup**

1. `run()` may be called concurrently, including from tasks in the group.
2. `wait()` returns only after every task started by `run()` has finished. While waiting it executes other queued pool tasks. It then rethrows the first captured exception.
3. Task state is held in a `shared_ptr`, so a task finishing after `wait()` returns never touches freed memory.
4. The destructor waits but swallows exceptions.

**Parallel algorithms** — the body must be safe to call concurrently for disjoint indices. The first exception is rethrown on the calling thread, and the remaining chunks are skipped.

## Deadlock freedom with nested parallelism

A thread blocked in `TaskGroup::wait()` first tries `try_run_one()`. It sleeps on the group's condition variable only when no queued task can be found. At that point every unfinished task of the group is already running on some thread, and since fork/join programs form a tree, those tasks do not depend on the sleeper. The test `TaskGroup.NestedWaitsOnSingleWorkerDoNotDeadlock` computes a recursive Fibonacci with nested groups on a **one-worker** pool.

## Shutdown protocol

1. Set `stopping_` (seq_cst). Spin until `external_posters_` is 0. Posters increment it *before* checking `stopping_`, so a racing post either sees `stopping_` and throws, or is counted and completes its push.
2. Wake all sleepers and join the workers. A worker exits only when `stopping_` is set **and** `queued_ == 0`.
3. Run any tasks still pending (for example, posted by helper threads after the workers exited) on the shutdown thread until `pending_ == 0`.

## Sleep/wake protocol (no lost wake-ups)

- `queued_` counts tasks pushed but not yet popped. It is incremented *before* the push.
- An idle worker first spins (bounded by `spin_iterations`, yielding every 64 iterations). Then, under `sleep_mutex_`, it increments `sleeping_`, re-reads `queued_`, and waits only if it is 0.
- A poster increments `queued_`, pushes, then reads `sleeping_`. If it is non-zero, it takes `sleep_mutex_` and calls `notify_one`.

All of these operations are sequentially consistent. Either the worker sees `queued_ > 0` or the poster sees `sleeping_ > 0`; and because the poster takes the mutex before notifying, the notification cannot fall between the worker's check and its wait.

## Known limitations (v0.1.0)

- Queues are mutex-protected deques ([ADR-0002](decisions/0002-lock-based-deques.md)). Each task also costs one heap allocation (`Task`'s type erasure). Measured per-task overhead is about 1 µs; see [results](../performance/results.md).
- No thread pinning, priorities or NUMA awareness.
- `TaskGroup::wait()` from inside a task can grow the stack when helping runs deeply nested tasks.
