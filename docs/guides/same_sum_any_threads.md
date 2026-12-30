# Why does my parallel sum change with the number of threads?

Because floating-point addition is not associative: `(a + b) + c` and `a + (b + c)` can round to different values. A parallel sum adds pieces of the data separately and then adds the pieces. If the way the data is cut, or the order the pieces are added, depends on the number of threads or on which thread finishes first, the last bits of the result can change.

The differences are usually tiny. They still matter when you want to replay a failing test exactly, or compare two runs bit for bit.

## What common tools promise

| Tool | What its documentation says |
|---|---|
| `std::reduce` (C++17) | It applies the operation "in an unspecified order, which yields a nondeterministic result for non-associative or non-commutative `binary_op` such as floating-point addition" ([C++ working draft, reduce](https://eel.is/c++draft/reduce)). |
| OpenMP `reduction` clause | "The location in the OpenMP program at which values are combined and the order in which values are combined are unspecified", so there is no guarantee of bitwise-identical results, even with the same number of threads ([OpenMP 5.0, section 2.19.5](https://www.openmp.org/spec-html/5.0/openmpsu107.html)). |
| oneTBB `parallel_reduce` | It "makes the choice of body splitting nondeterministically" ([oneTBB specification](https://github.com/uxlfoundation/oneAPI-spec/blob/main/source/elements/oneTBB/source/algorithms/functions/parallel_reduce_func.rst)). |
| oneTBB `parallel_deterministic_reduce` | It splits the range and joins partial results in a deterministic way ([oneTBB specification](https://github.com/uxlfoundation/oneAPI-spec/blob/main/source/elements/oneTBB/source/algorithms/functions/parallel_deterministic_reduce_func.rst)). |

oneTBB's deterministic reduce is a real solution. To get the same result on different thread counts, use it with `simple_partitioner` (the default) and a grain size that you choose and keep fixed. `static_partitioner` cuts the range according to the number of threads.

## What Atlas does

`atlas::runtime::parallel_reduce` cuts the range into pieces whose size depends only on the length of the range (or on a grain size you set), never on the number of threads. Each piece is stored in its own slot, and the slots are added from left to right. The sequential policy uses the same pieces. `sum`, `dot`, `norm2`, Conjugate Gradient, GMRES and PageRank are built on it. See [ADR-0003](../architecture/decisions/0003-deterministic-reductions.md).

## C++ example

`sum_in_pieces` imitates a hand-written parallel sum with one piece per thread.

```cpp
#include <atlas/atlas.hpp>

#include <cstddef>
#include <cstdio>
#include <numeric>
#include <vector>

// What a hand-written parallel sum does: one piece per thread, then add the pieces.
// The pieces are summed one after another here, so the output does not depend on timing.
double sum_in_pieces(const std::vector<double>& x, std::size_t pieces) {
  double total = 0.0;
  for (std::size_t p = 0; p < pieces; ++p) {
    const auto first = x.begin() + static_cast<std::ptrdiff_t>(x.size() * p / pieces);
    const auto last = x.begin() + static_cast<std::ptrdiff_t>(x.size() * (p + 1) / pieces);
    total += std::accumulate(first, last, 0.0);
  }
  return total;
}

int main() {
  std::vector<double> x(4'000'000);
  for (std::size_t i = 0; i < x.size(); ++i) {
    x[i] = 1.0 / static_cast<double>(i + 1);
  }

  for (const std::size_t n : {1, 2, 8}) {
    atlas::runtime::ThreadPool pool({.num_threads = n});
    const atlas::runtime::ExecutionPolicy par(pool);
    std::printf("%zu  pieces: %a  Atlas: %a\n", n, sum_in_pieces(x, n),
                atlas::compute::sum(par, x));
  }
}
```

Save it as `same_sum.cpp` and put this `CMakeLists.txt` next to it. Then run `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release` and `cmake --build build`.

```cmake
cmake_minimum_required(VERSION 3.25)
project(same_sum CXX)
set(CMAKE_CXX_STANDARD 20)
include(FetchContent)
FetchContent_Declare(atlas GIT_REPOSITORY https://github.com/lokeshyarlagadda473/atlas.git GIT_TAG v0.2.0 GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(atlas)
add_executable(same_sum same_sum.cpp)
target_link_libraries(same_sum PRIVATE Atlas::atlas)
```

Output with GCC 14 on one Windows laptop:

```
1  pieces: 0x1.f8edbcd67fde6p+3  Atlas: 0x1.f8edbcd68001p+3
2  pieces: 0x1.f8edbcd67fe8fp+3  Atlas: 0x1.f8edbcd68001p+3
8  pieces: 0x1.f8edbcd680059p+3  Atlas: 0x1.f8edbcd68001p+3
```

The `pieces` column changes with the number of pieces. The `Atlas` column does not. Your digits may differ from these.

## Python example

Install the package from source as described in the [Python guide](https://github.com/lokeshyarlagadda473/atlas/tree/main/python), then run:

```python
import numpy as np
import atlas_hpc as ah

x = 1.0 / np.arange(1, 4_000_001)

for n in (1, 3, 7):
    total = 0.0
    for piece in np.array_split(x, n):  # one piece per thread, then add the pieces
        total += float(piece.sum())
    ah.set_num_threads(n)
    print(n, "pieces:", total.hex(), " Atlas:", float(ah.sum(x)).hex())
```

Output on the same laptop (NumPy 2.5.5):

```
1 pieces: 0x1.f8edbcd680027p+3  Atlas: 0x1.f8edbcd680010p+3
3 pieces: 0x1.f8edbcd680024p+3  Atlas: 0x1.f8edbcd680010p+3
7 pieces: 0x1.f8edbcd680024p+3  Atlas: 0x1.f8edbcd680010p+3
```

## Measured comparison

Sum of 4,000,000 values with mixed signs and magnitudes, on 1, 2, 4, 8 and 16 threads, five runs each (25 runs per row). Windows laptop with 16 hardware threads, GCC 14.2 (MinGW, libgomp), oneTBB 2023.2, Atlas 0.2.0.

| Method | Distinct results in 25 runs | Largest relative spread |
|---|---|---|
| Atlas `parallel_reduce` | 1 | 0 |
| oneTBB `parallel_deterministic_reduce` | 1 | 0 |
| OpenMP `reduction(+)`, static schedule | 10 | 1.8e-13 |
| OpenMP `reduction(+)`, dynamic schedule | 20 | 2.8e-13 |
| oneTBB `parallel_reduce` | 20 | 2.4e-13 |

Source: the [reproducibility benchmark](https://github.com/lokeshyarlagadda473/atlas/tree/main/research/reproducibility), with raw bit patterns, a second run on a Linux CI machine and the command to repeat it. These are results for these setups, not for every OpenMP or oneTBB installation.

A [larger comparison](../performance/reproducibility_comparison.md) covers more data sets, dot products, NumPy and accuracy.

## Limits

- The guarantee covers the **same binary on the same machine**. A different compiler, different flags, a different CPU or a different Atlas version can change the last bits. See [Reproducibility](../reproducibility.md).
- The grain size is part of the input. Changing it can change the result.
- The result is repeatable, not more accurate, and it can differ from a plain loop, NumPy or a BLAS.
- Your own `chunk` and `combine` functions must not depend on the thread, on time or on shared mutable state.

## Other options

- **oneTBB `parallel_deterministic_reduce`**, as above, if you already use oneTBB.
- **[ReproBLAS](https://bebop.cs.berkeley.edu/reproblas/)**, if results must not depend on the order of summation at all, for example across different machines. Atlas does not provide that.
- **Compare with a tolerance.** If you only need results to agree approximately, you do not need bitwise reproducibility.
