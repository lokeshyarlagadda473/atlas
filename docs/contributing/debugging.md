# Debugging

## Crashes and memory errors

```sh
cmake --preset asan && cmake --build --preset asan
ctest --preset asan -R "FixedBlockPool" --output-on-failure
```

Run one test directly with GoogleTest filters: `./build/asan/tests/atlas_test_memory --gtest_filter=Arena.*`.

## Data races and deadlocks

- Run `ctest --preset tsan` (Linux/macOS).
- For a suspected hang, run the test under a debugger, interrupt it, and list all thread stacks (`thread apply all bt` in GDB). A worker blocked in `sleep_cv_` while `queued_ > 0` would indicate a lost wake-up; `ThreadPool` is designed to prevent that (see [runtime design](../architecture/runtime.md)).
- Stress-repeat suspicious tests: `ctest -R <name> --repeat until-fail:200`.

## Logging

Set `ATLAS_LOG_LEVEL=debug` (or `trace|info|warn|error|off`) to change the default logger's level. Uncaught exceptions in `post`ed tasks are logged at `error`.

## Runtime introspection

```cpp
atlas::runtime::ThreadPool pool({.enable_timing = true});
// ... run work ...
pool.wait_idle();
atlas::JsonWriter w(std::cerr);
atlas::profiling::write_json(w, pool.stats());   // tasks, steals, sleeps, queue peaks, utilization
```

`TaskGraph::run` returns per-node start/end times and workers. Feed them, or a `Profiler`, into a Chrome trace to visualize the schedule.

## Numerical problems

Enable `SolverOptions::record_history` (the default) and inspect `SolverReport::history`. A plateau suggests ill-conditioning; `breakdown` in CG means the matrix is not SPD.
