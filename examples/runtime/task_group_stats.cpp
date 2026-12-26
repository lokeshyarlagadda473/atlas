// Run a few different tasks with TaskGroup and read their results back.
//
// The three statistics are independent, so they are submitted to one
// TaskGroup and collected with wait(). A fourth task that throws shows how
// a failure surfaces: wait() rethrows the first task exception, after every
// task in the group has finished.

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

#include "atlas/runtime/task_group.hpp"
#include "atlas/runtime/thread_pool.hpp"

int main() {
  const std::vector<double> values = {4.0, 8.0, 15.0, 16.0, 23.0, 42.0};

  atlas::runtime::ThreadPool pool;
  atlas::runtime::TaskGroup group(pool);

  auto sum = group.run([&values] {
    return std::accumulate(values.begin(), values.end(), 0.0);
  });
  auto smallest = group.run([&values] {
    return *std::min_element(values.begin(), values.end());
  });
  auto largest = group.run([&values] {
    return *std::max_element(values.begin(), values.end());
  });

  group.wait();  const double total = sum.get();

  std::cout << "count: " << values.size() << '\n'
            << "sum: " << total << '\n'
            << "min: " << smallest.get() << '\n'
            << "max: " << largest.get() << '\n'
            << "mean: " << total / static_cast<double>(values.size())
            << '\n';

  // A throwing task does not stop the group. The exception is rethrown by
  // wait(), so wrap it when a task can fail.
  atlas::runtime::TaskGroup failing(pool);
  auto ok = failing.run([] { return 1; });
  failing.run([]() -> int {
    throw std::runtime_error("example task failure");
  });
  try {
    failing.wait();
  } catch (const std::exception& error) {
    std::cout << "caught from wait(): " << error.what() << '\n';
  }
  std::cout << "the other task still ran and returned " << ok.get() << '\n';
  return 0;
}
