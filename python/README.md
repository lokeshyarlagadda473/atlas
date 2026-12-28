# atlas-hpc

**Parallel sums and dot products that give the same bits for any number of threads.** `atlas_hpc` also has CG and GMRES solvers and PageRank built on the same reductions, so a failing numerical test can be replayed exactly. The guarantee covers the same build on the same machine.

Built on [Atlas](https://github.com/lokeshyarlagadda473/atlas), a C++20 work-stealing runtime. Pre-1.0 and CPU-only.

## Installing

Not on PyPI yet; pip builds it from source, which needs Git and a C++20 compiler:

```sh
pip install "git+https://github.com/lokeshyarlagadda473/atlas@v0.2.0"
```

CI builds and tests the package with GCC on Linux, Apple Clang on macOS and MSVC on Windows. MinGW is not supported: in a test on one Windows laptop (MinGW GCC 14, python.org Python 3.14), the build needed `LDFLAGS=-static` and the process then did not exit after using the thread pool.

## Quick tour

```python
import numpy as np
import atlas_hpc as ah

x = np.random.default_rng(0).standard_normal(10_000_000)
ah.sum(x), ah.dot(x, x), ah.norm2(x)      # same bits for any thread count

A = ah.poisson_2d(256, 256)               # scipy.sparse CSR (needs SciPy)
r = ah.cg(A, np.ones(A.shape[0]), rtol=1e-8, preconditioner="jacobi")
r.converged, r.iterations, r.x

edges = np.array([[0, 1], [1, 2], [3, 4]])
ah.bfs(5, edges, 0, directed=False)       # [0, 1, 2, -1, -1]
ah.connected_components(5, edges)
ah.pagerank(5, edges)

ah.set_num_threads(8)                     # 0 = all hardware threads
```

NumPy is the only required dependency. This tour also needs SciPy (`pip install scipy`): without it `poisson_2d` returns a tuple `(indptr, indices, data, shape)`.

## Examples

[`examples/atlas_hpc_tour.py`](examples/atlas_hpc_tour.py) compares `ah.sum` with `numpy.sum` on 1-8 threads and prints the bit patterns, solves a `poisson_2d` system with `ah.cg` (optionally plotting the residual history with `--plot out.png`), and runs PageRank on a small edge list.

## Why bitwise reproducibility?

Floating-point addition depends on order, and many parallel reductions change that order with the thread count or from run to run. That breaks exact regression tests and makes failures hard to replay. The [Atlas Reproducibility Benchmark](https://github.com/lokeshyarlagadda473/atlas/tree/main/research/reproducibility) measures this for OpenMP and oneTBB (NumPy is not measured yet). oneTBB's `parallel_deterministic_reduce` was also repeatable in that test.

Reproducibility is guaranteed for the same binary on the same machine, across thread counts and runs. Different CPUs or compilers can still differ.

## API

| Function | Description |
|---|---|
| `sum(x)`, `dot(x, y)`, `norm2(x)` | deterministic parallel reductions |
| `cg(A, b, x0=None, rtol, atol, maxiter, preconditioner=None\|"jacobi")` | conjugate gradient (SPD) |
| `gmres(A, b, x0=None, rtol, atol, maxiter, restart, preconditioner)` | restarted GMRES |
| `poisson_2d(nx, ny)` | test matrix |
| `bfs(n, edges, source, directed=True)` | hop distances, -1 if unreachable |
| `connected_components(n, edges)` | component labels |
| `pagerank(n, edges, damping, tol, maxiter)` | PageRank scores |
| `set_num_threads(n)`, `get_num_threads()` | thread pool size |

`A` can be a SciPy sparse matrix, a dense NumPy array, or a tuple `(indptr, indices, data, shape)`. Solvers return a `SolveResult` with `x`, `converged`, `status`, `iterations`, `residual_norm`, `relative_residual` and `history`.

## Building from source

```sh
pip install .            # from the repository root; needs a C++20 compiler and CMake
pip install ".[test]" && pytest python/tests
```

License: Apache-2.0.
