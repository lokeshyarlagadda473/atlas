// Stand-alone consumer of an installed Atlas: a thread pool, a parallel
// reduction, a sparse Poisson solve with conjugate gradients and a graph BFS.
// Exit status 0 means every result matched its known answer.

#include <atlas/atlas.hpp>
#include <iostream>

int main() {
  atlas::runtime::ThreadPool pool({.num_threads = 2});
  const atlas::runtime::ExecutionPolicy par(pool);

  // Sum of 1..1000 = 500500, computed in parallel (deterministic combine order).
  const unsigned long long sum = atlas::runtime::parallel_reduce(
      par, std::size_t{1}, std::size_t{1001}, 0ULL,
      [](std::size_t b, std::size_t e, unsigned long long acc) {
        for (std::size_t i = b; i < e; ++i)
          acc += i;
        return acc;
      },
      [](unsigned long long a, unsigned long long b) { return a + b; });

  auto a = atlas::compute::poisson_2d(32, 32);
  atlas::compute::Vector b(a.rows(), 1.0), x(a.rows(), 0.0);
  auto r = atlas::compute::conjugate_gradient(par, atlas::compute::CsrOperator(a), b, x);

  auto g = atlas::graph::CsrGraph::from_edge_list(atlas::graph::make_grid_2d(10, 10),
                                                  {.symmetrize = true});
  auto d = atlas::graph::bfs(par, g, 0);

  std::cout << "Atlas " << atlas::version_string() << ": sum=" << sum
            << " cg converged=" << r.converged() << " iterations=" << r.iterations
            << " bfs(99)=" << d[99] << "\n";
  return (sum == 500500ULL && r.converged() && d[99] == 18) ? 0 : 1;
}
