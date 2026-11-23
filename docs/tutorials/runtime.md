# Runtime tutorial

## Creating a pool

```cpp
#include <atlas/runtime.hpp>
using namespace atlas::runtime;

ThreadPool pool;                                   // hardware_concurrency() workers, work stealing
ThreadPool small({.num_threads = 4,
                  .scheduler = SchedulerKind::central_queue,
                  .enable_timing = true});         // record busy time for utilization
```

`ThreadPoolOptions`:

| Field | Default | Meaning |
|---|---|---|
| `num_threads` | 0 (= hardware threads) | number of workers |
| `scheduler` | `work_stealing` | `work_stealing` or `central_queue` (see [scheduler design](../architecture/scheduler.md)) |
| `enable_timing` | `false` | measure per-worker busy time (two clock reads per task) |
| `spin_iterations` | 4096 | polling iterations before an idle worker sleeps; 0 disables |

The destructor runs every queued task and joins the workers.

## Tasks and futures

```cpp
auto f = pool.submit([](int a, int b) { return a + b; }, 2, 3);
int five = f.get();                         // rethrows if the task threw

pool.post([] { /* fire and forget */ });     // exceptions are logged and counted
pool.wait_idle();                           // wait for everything submitted so far
```

Use `submit` or a `TaskGroup` when you need errors. Exceptions escaping `post`ed tasks only increment `RuntimeStats::uncaught_exceptions`.

## Task groups (fork/join)

```cpp
TaskGroup group(pool);
for (int i = 0; i < 8; ++i) {
  group.run([i] { work(i); });
}
group.wait();       // helps run queued tasks, then rethrows the first exception
```

`wait()` may be called from inside a pool task: the waiting thread executes other queued tasks instead of blocking, so nested fork/join does not deadlock even on a single-worker pool (this is tested with a recursive Fibonacci on one worker).

## Parallel loops

```cpp
const ExecutionPolicy par(pool, {.schedule = Schedule::dynamic, .grain = 64});

parallel_for(par, 0, n, [&](std::size_t i) { out[i] = f(in[i]); });

parallel_for_range(par, 0, n, [&](std::size_t b, std::size_t e) {
  for (std::size_t i = b; i < e; ++i) out[i] = f(in[i]);       // amortize per-call cost
});
```

| Schedule | Behaviour | Use when |
|---|---|---|
| `static_block` | One contiguous block per worker (grain 0) or grain-sized chunks dealt round-robin | iterations cost the same |
| `dynamic` | Workers claim grain-sized chunks from a shared counter | costs vary unpredictably |
| `guided` | Like dynamic, chunk = max(grain, remaining / 2P) | varying costs, fewer claims |
| `recursive` | Range split in halves into tasks; idle workers steal halves | nested parallelism, work stealing |

The `parallel_loops` example runs an iteration-cost-grows-with-i loop under all four schedules and checks that the results are identical.

## Deterministic reductions

```cpp
double total = parallel_reduce(par, 0, n, 0.0,
    [&](std::size_t b, std::size_t e, double acc) {
      for (std::size_t i = b; i < e; ++i) acc += x[i];
      return acc;
    },
    std::plus<>{});
```

Partitions depend only on `n` (or on an explicit `grain`). Partial results are combined in partition order, so the result is **bitwise identical** for `seq` and for any pool size.

## Cancellation

```cpp
CancellationSource source;
ExecutionPolicy cancellable(pool, {.schedule = Schedule::dynamic, .grain = 1,
                                   .cancellation = source.token()});
try {
  parallel_for(cancellable, 0, n, [&](std::size_t i) { if (found(i)) source.cancel(); });
} catch (const atlas::AtlasError& e) {
  // e.code() == ErrorCode::cancelled
}
```

Cancellation is cooperative: chunks that have not started are skipped; a running body is never interrupted.

## Task graphs

```cpp
TaskGraph g;
auto load      = g.add_task([&] { data = load_data(); }, "load");
auto stats     = g.add_task([&] { mean = compute_mean(data); }, "stats");
auto normalize = g.add_task([&] { scale(data); }, "normalize");
auto report    = g.add_task([&] { print(mean, data); }, "report");
g.add_dependency(load, stats);
g.add_dependency(load, normalize);
g.add_dependency(stats, report);
g.add_dependency(normalize, report);

GraphRunReport r = g.run(pool);      // throws AtlasError(cycle_detected) on cycles
// r.wall_time, r.critical_path, r.nodes[id].start/end/worker
```

A graph can be run many times. If a node throws, nodes that have not started are skipped, and `run` rethrows the exception once the in-flight nodes finish. See the [task dependency model](../architecture/task_graphs.md).

## Statistics

```cpp
pool.wait_idle();                    // counters are exact after this
RuntimeStats s = pool.stats();
s.tasks_executed; s.workers[0].tasks_stolen; s.utilization();   // utilization needs enable_timing
```
