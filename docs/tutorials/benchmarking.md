# Benchmarking with AtlasBench

## List and run

```sh
./build/release/benchmarks/atlas-bench --list            # every benchmark, its methodology and limitations
./build/release/benchmarks/atlas-bench --filter graph.bfs --sizes small,medium --threads 1,4,8 \
    --repetitions 20 --out my_results
```

Each instance prints its median time and coefficient of variation. `my_results/results.json` holds every raw sample plus hardware, compiler and build metadata; `results.csv` has one summary row per instance.

Exit status `2` means at least one benchmark **failed its correctness check**. Do not use those timings.

## Reproducible runs

```sh
python scripts/benchmark/run_benchmarks.py --config benchmarks/configs/default.cfg --build-dir build/release
```

This creates `benchmarks/results/<UTC timestamp>_<label>/` with the config, the exact command, raw results and a Markdown `report.md` generated from them.

Config keys (`benchmarks/configs/*.cfg`): `label`, `filter`, `sizes`, `threads`, `schedulers` (`work_stealing`, `central_queue`), `warmup`, `repetitions`, `output_dir`.

## Comparing runs (regression detection)

```sh
python scripts/benchmark/compare.py old/results.json new/results.json --threshold 0.10
```

An instance counts as a regression only when its median slowed by more than the threshold **and** its p10 lies above the old p90, so ordinary noise is not flagged. Compare runs from the same machine and build type only. The script warns when the metadata differ.

## Writing a benchmark

Benchmarks are `Spec`s registered in `benchmarks/<area>/*_benchmarks.cpp`:

```cpp
registry.add(Spec{
    .name = "graph.my_algorithm",
    .group = "graph",
    .description = "What is measured",
    .methodology = "How inputs are built and what run() does",
    .baseline = "baseline.something or 'none'",
    .limitations = "What the numbers do not tell you",
    .parallel = true,
    .sizes = {{"small", 1 << 10}, {"medium", 1 << 16}, {"large", 1 << 20}},
    .make = [](const Instance& in) { return std::make_unique<MyCase>(in); }});
```

`MyCase` derives from `Case`. It builds inputs in `setup()` (not timed), does the measured work in `run()`, and checks the result in `verify()`. Use `in.policy()` to get the policy for the instance's pool, schedule and grain. Set `items_per_run` and `items_unit` if you want throughput reported.

See [methodology](../performance/benchmarking.md) for the statistical rules.
