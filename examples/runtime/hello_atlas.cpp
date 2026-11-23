// hello_atlas: the smallest useful Atlas program.
// Creates a thread pool, runs tasks, and sums a range in parallel.

#include <iostream>
#include <numeric>
#include <vector>

#include "atlas/atlas.hpp"

int main() {
  std::cout << "Atlas " << atlas::version_string() << '\n';

  atlas::runtime::ThreadPool pool;  // one worker per hardware thread
  std::cout << "workers: " << pool.num_workers() << '\n';

  // 1. Submit a task and wait for its result.
  auto answer = pool.submit([] { return 6 * 7; });
  std::cout << "task result: " << answer.get() << '\n';

  // 2. Parallel reduction over 0..9,999,999 (deterministic for any pool size).
  const std::size_t n = 10'000'000;
  const atlas::runtime::ExecutionPolicy par(pool);
  const unsigned long long total = atlas::runtime::parallel_reduce(
      par, 0, n, 0ULL,
      [](std::size_t b, std::size_t e, unsigned long long acc) {
        for (std::size_t i = b; i < e; ++i)
          acc += i;
        return acc;
      },
      std::plus<>{});
  const unsigned long long expected = static_cast<unsigned long long>(n) * (n - 1) / 2;
  std::cout << "sum: " << total << (total == expected ? " (correct)" : " (WRONG)") << '\n';
  return total == expected ? 0 : 1;
}
