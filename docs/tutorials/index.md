# Tutorials

Each C++ tutorial is built around a runnable example in `examples/`. Every example is compiled and executed by `ctest`, so the code shown here is checked on every build.

| Tutorial | Example program |
|---|---|
| [Runtime: tasks, loops, task graphs](runtime.md) | `examples/runtime/parallel_loops.cpp`, `task_graph_pipeline.cpp` |
| [Memory: pools, arenas, tracking](memory.md) | `examples/runtime/memory_pools.cpp` |
| [Numerical computing](numerical.md) | `examples/numerical/poisson_cg.cpp`, `dense_gemm.cpp` |
| [Graph computing](graph.md) | `examples/graph/graph_analytics.cpp` |
| [Profiling](profiling.md) | `examples/advanced/profiled_pipeline.cpp` |
| [Benchmarking with AtlasBench](benchmarking.md) | `atlas-bench` |

Include everything with `#include <atlas/atlas.hpp>`, or individual modules (`<atlas/runtime.hpp>`, `<atlas/compute.hpp>`, …).

## Python notebook and classroom lab

These need only a browser and a Google account for Colab. `ctest` does not run them.

- **Notebook: same sum, any number of threads.** Why a parallel sum changes with the thread count, first in plain Python and then with `atlas_hpc`. [![Open In Colab](https://colab.research.google.com/assets/colab-badge.svg)](https://colab.research.google.com/github/lokeshyarlagadda473/atlas/blob/main/examples/notebooks/same_sum_any_threads.ipynb)
- **[Classroom lab](classroom_lab.md).** A 60-minute lesson built on the notebook, with questions, answers and a teacher note.
