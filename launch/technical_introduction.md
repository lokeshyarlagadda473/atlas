# DRAFT — A technical introduction to Atlas

*Draft for owner review. Not published.*

## The problem Atlas addresses

Parallel C++ code on multicore CPUs usually combines several libraries: a task runtime (OpenMP, oneTBB), a linear-algebra library (Eigen, a BLAS), a graph library, ad-hoc timing code. Each has its own threading model, and results of parallel floating-point reductions often depend on the number of threads. Atlas explores a single, small, readable stack in which parallel algorithms share one pool, results are reproducible, and performance claims come only from stored measurements.

## Design in five points

1. **One execution-policy abstraction.** Every parallel algorithm takes an `ExecutionPolicy`: sequential, or a pool plus schedule (static, dynamic, guided, recursive), grain size and cancellation token. Nested parallelism shares the pool because waiting threads help execute tasks.
2. **Deterministic reductions.** `parallel_reduce` partitions by problem size only and combines partial results in a fixed order, so the result is bitwise identical for 1 or 64 threads. The CG and GMRES solvers inherit this property.
3. **Work-stealing pool with a central-queue alternative**, selectable per pool, which makes scheduling a research variable (see the E1/E2 studies).
4. **Checked input handling.** File parsers are strict, locale-independent and size-checked before allocation; size arithmetic is overflow-checked.
5. **Measurement infrastructure as a first-class module.** AtlasBench records warm-up, repetitions, raw samples, percentiles, hardware and compiler metadata, verifies each result, and generates reports from files only.

## A short example

```cpp
#include <atlas/atlas.hpp>

int main() {
  atlas::runtime::ThreadPool pool({.num_threads = 8});
  const atlas::runtime::ExecutionPolicy par(pool);

  auto a = atlas::compute::poisson_2d(256, 256);              // sparse SPD matrix
  atlas::compute::Vector b(a.rows(), 1.0), x(a.rows(), 0.0);
  auto r = atlas::compute::conjugate_gradient(par, atlas::compute::CsrOperator(a), b, x);
  // r.iterations and x are identical for any number of threads.
}
```

## What the measurements say

See `reports/PERFORMANCE_REPORT.md` for tables with confidence intervals. In brief, on one 8-core laptop: Atlas matches or beats hand-written OpenMP loops for AXPY, reductions and irregular loops; it trails OpenBLAS/Eigen on GEMM (3–6×) and oneTBB on task-spawn and fork–join overhead (2–6×); sparse kernels are mixed. We publish where we lose.

## Research use

The `research/` directory contains registered hypotheses, run scripts, raw data and reports. E2, a prospective experiment on loop schedules, registered its hypotheses and analysis before collecting data; two of four hypotheses were supported and two refuted on the test machine. Replications on other machines are welcome.

## Status and roadmap

v0.1.0 is a first release: CPU only, `double` only, source distribution. Next priorities (from `project/TASKS.md`): diagnose and reduce runtime overhead at high thread counts, a faster GEMM kernel, replication of benchmarks on Linux and macOS, coverage measurement, and package-manager recipes.
