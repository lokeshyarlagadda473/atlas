# Profiling design

Source: `include/atlas/profiling/profiler.hpp`, `src/profiling/*.cpp`.

## Components

- **`Profiler`**: stores `RegionEvent{name, start_ns, end_ns, thread}` under a mutex. Times are relative to the profiler's creation. `thread` is a small sequential id assigned to each thread on first use.
- **`ScopedRegion`**: RAII timer. With a null or disabled profiler, it neither reads the clock nor records anything.
- **Output**: `summary()` aggregates by name (count, total, min, max, mean). `write_json()` writes metadata and the summary. `write_chrome_trace()` writes the Trace Event Format ("X" complete events, microseconds) for Perfetto or `chrome://tracing`.
- **`process_memory_usage()`**: Windows `GetProcessMemoryInfo` (working set / peak), Linux `/proc/self/status` (VmRSS / VmHWM), macOS `task_info` plus `getrusage`.
- **`write_json(...)` overloads**: structured output for `RuntimeStats`, `AllocationStats` and `MemoryUsage`.

## Making profiling optional

Three independent switches, all off by default:

1. `ThreadPoolOptions::enable_timing`: per-task busy time (two `steady_clock` reads per task).
2. `Profiler` enabled flag, or passing `nullptr` to `ScopedRegion`.
3. AtlasBench does not enable pool timing during measured runs.

## Measurement limitations

- Recording takes a lock, so fine-grained regions from many threads serialize on it. A per-thread buffer design is planned.
- `steady_clock` resolution and read cost vary by platform. Regions shorter than a few hundred nanoseconds are not meaningful.
- Pool utilization is busy time ÷ (uptime × workers). It includes the time a task spends helping inside `TaskGroup::wait`, so nested parallelism can count the same interval at several levels.
- Hardware performance counters (cache misses, bandwidth) are not collected.
