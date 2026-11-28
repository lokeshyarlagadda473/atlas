# Comparing Atlas with other libraries

`atlas-compare` (CMake option `ATLAS_BUILD_COMPARE`, default OFF) runs the same workloads through Atlas, plain sequential C++, OpenMP, oneTBB, Eigen and a CBLAS library such as OpenBLAS. The measured results and what they do and do not support are in `reports/PERFORMANCE_REPORT.md` at the repository root.

## Fairness contract

- **Same input and same reference.** Every implementation of a workload gets identical, deterministically generated data and its output is checked against an independent reference *before* its timing counts. A failed check is reported and excluded.
- **Thread count.** `threads = p` means p threads of execution including the calling thread, for every runtime: an Atlas pool of p workers measured from inside the pool, `num_threads(p)` for OpenMP, `global_control(max_allowed_parallelism, p)` for oneTBB, `Eigen::setNbThreads(p)` and `openblas_set_num_threads(p)`.
- **What is timed.** Only the operation. Data generation, library initialization, verification and compilation are outside the timed region; warm-up runs absorb thread start-up. Compile time is recorded separately by `run_comparison.py --rebuild`.
- **Whose algorithm.** A library's name is used only when the library's own algorithm runs (oneTBB `parallel_for`, Eigen expressions, OpenBLAS `dgemm`). Loops that we parallelized by hand with `#pragma omp` or `tbb::parallel_for` are labelled as such in the benchmark description.
- **Missing comparisons are reported.** A library that is not installed, or a workload with no fair equivalent (graph algorithms, task graphs, allocators), appears under "Comparisons NOT performed" in every report. Nothing is substituted.
- **Verdicts.** Each external variant is compared with one pre-designated Atlas variant (`PAIRINGS` in `scripts/benchmark/compare_report.py`), never with the best of several. The ratio `median(other)/median(Atlas)` gets a 95% bootstrap CI; "faster/slower" requires the CI to exclude 1, and the ratio is always printed.

## Running it

```sh
cmake -S . -B build/compare -G Ninja -DCMAKE_BUILD_TYPE=Release -DATLAS_BUILD_COMPARE=ON \
      -DATLAS_BUILD_TESTS=OFF -DATLAS_BUILD_EXAMPLES=OFF -DATLAS_COMPARE_FETCH_DEPS=ON
cmake --build build/compare --target atlas-compare
python scripts/benchmark/run_comparison.py --build-dir build/compare \
       [--blas-lib /path/to/libopenblas.so] [--config benchmarks/configs/compare.cfg] [--rebuild]
```

`ATLAS_COMPARE_FETCH_DEPS=ON` downloads Eigen 3.4.1 and oneTBB 2023.2.0 sources (SHA-256 pinned) at configure time. Without it, installed packages are used where found. The BLAS library is loaded at run time (`--blas-lib` or `ATLAS_BLAS_LIBRARY`); the result files record its file name, never its path.

Output directory `benchmarks/results/<UTC>_<label>/`: `results.json` (all raw samples, statistics, hardware, compiler flags, library versions), `results.csv`, `comparison.csv`, `report.md`, `config.cfg`, `command.txt`, `environment.json`.

## Before you trust a number

Close other applications, use a Release build, and consider fixing the CPU frequency. Look at the coefficient of variation of each cell. Repeat on another day and another machine before drawing general conclusions.
