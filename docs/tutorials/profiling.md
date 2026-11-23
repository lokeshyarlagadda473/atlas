# Profiling tutorial

```cpp
#include <atlas/profiling/profiler.hpp>
using namespace atlas;

profiling::Profiler profiler;                       // enabled; Profiler(false) is disabled
profiler.set_metadata("workload", "poisson_2d(64,64)");
{
  profiling::ScopedRegion region(&profiler, "cg_solve");   // nullptr profiler = no-op
  solve();
}
for (const auto& s : profiler.summary()) {          // sorted by total time
  std::cout << s.name << ": " << s.count << " calls, " << s.total_ns << " ns\n";
}
std::ofstream trace("atlas_trace.json");
profiler.write_chrome_trace(trace);                 // open in https://ui.perfetto.dev
```

Structured reports:

```cpp
JsonWriter w(std::cout);
w.begin_object();
w.key("runtime");  profiling::write_json(w, pool.stats());
w.key("memory");   profiling::write_json(w, profiling::process_memory_usage());
w.end_object();
```

## Measurement limitations

- Regions are timed with `steady_clock`. Clock resolution and read cost depend on the platform (typically tens of nanoseconds).
- Every recorded region takes a mutex. Profiling very fine-grained regions from many threads therefore perturbs the workload. Profile coarse phases, or keep the profiler disabled.
- `process_memory_usage()` reports the resident set / working set as the OS sees it. On macOS, "peak" comes from `getrusage`.
- Pool busy time is recorded only with `ThreadPoolOptions::enable_timing = true`.

See `examples/advanced/profiled_pipeline.cpp`.
