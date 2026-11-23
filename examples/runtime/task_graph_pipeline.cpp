// task_graph_pipeline: a small DAG with fan-out and fan-in.
//
//   load --> stats ------> report
//     \                    ^
//      +--> normalize -----+

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

#include "atlas/atlas.hpp"

using namespace atlas;

int main() {
  runtime::ThreadPool pool({.num_threads = 2});
  std::vector<double> data;
  double mean = 0.0, maximum = 0.0;
  std::vector<double> normalized;

  runtime::TaskGraph g;
  const auto load = g.add_task(
      [&] {
        const auto v = compute::random_vector(100000, 2026);
        data.assign(v.begin(), v.end());
      },
      "load");
  const auto stats = g.add_task(
      [&] {
        mean = std::accumulate(data.begin(), data.end(), 0.0) / static_cast<double>(data.size());
      },
      "stats");
  const auto normalize = g.add_task(
      [&] {
        maximum = *std::max_element(data.begin(), data.end(),
                                    [](double a, double b) { return std::abs(a) < std::abs(b); });
        normalized.resize(data.size());
        std::transform(data.begin(), data.end(), normalized.begin(),
                       [&](double x) { return x / std::abs(maximum); });
      },
      "normalize");
  const auto report = g.add_task(
      [&] {
        std::cout << "mean=" << mean << " max|x|=" << std::abs(maximum)
                  << " normalized[0]=" << normalized[0] << '\n';
      },
      "report");
  g.add_dependency(load, stats);
  g.add_dependency(load, normalize);
  g.add_dependency(stats, report);
  g.add_dependency(normalize, report);

  const auto run = g.run(pool);
  std::cout << "executed " << run.nodes_executed << " nodes in "
            << static_cast<double>(run.wall_time.count()) / 1e6 << " ms\n";
  for (std::size_t id = 0; id < g.size(); ++id) {
    const auto& t = run.nodes[id];
    std::cout << "  " << g.name(id) << ": " << static_cast<double>((t.end - t.start).count()) / 1e6
              << " ms\n";
  }
  return run.nodes_executed == 4 ? 0 : 1;
}
