# Your first program

This walks through `examples/runtime/hello_atlas.cpp`, which is compiled and executed by the test suite.

```cpp
#include <iostream>
#include "atlas/atlas.hpp"

int main() {
  std::cout << "Atlas " << atlas::version_string() << '\n';

  atlas::runtime::ThreadPool pool;               // one worker per hardware thread
  std::cout << "workers: " << pool.num_workers() << '\n';

  // 1. Submit a task and wait for its result.
  auto answer = pool.submit([] { return 6 * 7; });
  std::cout << "task result: " << answer.get() << '\n';

  // 2. Deterministic parallel reduction.
  const std::size_t n = 10'000'000;
  const atlas::runtime::ExecutionPolicy par(pool);
  const unsigned long long total = atlas::runtime::parallel_reduce(
      par, 0, n, 0ULL,
      [](std::size_t b, std::size_t e, unsigned long long acc) {
        for (std::size_t i = b; i < e; ++i) acc += i;
        return acc;
      },
      std::plus<>{});
  std::cout << "sum: " << total << '\n';
}
```

## What happens

1. `ThreadPool` starts its workers immediately. Its destructor completes all queued tasks, then joins the workers.
2. `submit` returns a `std::future`. If the task throws, `get()` rethrows the exception.
3. `parallel_reduce(policy, begin, end, identity, chunk, combine)` splits `[begin, end)` into partitions. It calls `chunk(b, e, identity)` on each partition, in parallel, and folds the partial results left-to-right with `combine`. The calling thread helps execute tasks while it waits.

## Build it

Inside the Atlas build tree the example is target `hello_atlas`:

```sh
cmake --build --preset release --target hello_atlas
./build/release/examples/hello_atlas
```

Against an installed Atlas, use the CMake snippet from [Installation](../installation/index.md#use-from-cmake).

## Next

- [Runtime tutorial](../tutorials/runtime.md): schedules, task groups, task graphs, cancellation.
- [Numerical tutorial](../tutorials/numerical.md): sparse matrices and solvers.
