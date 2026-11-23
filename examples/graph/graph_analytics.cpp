// graph_analytics: generate an R-MAT graph, then run BFS, connected
// components and PageRank in parallel, checking against sequential results.

#include <algorithm>
#include <iostream>
#include <numeric>

#include "atlas/atlas.hpp"

using namespace atlas;
using namespace atlas::graph;

int main() {
  runtime::ThreadPool pool;
  const ExecutionPolicy par(pool, {.schedule = runtime::Schedule::dynamic});

  const CsrGraph g = CsrGraph::from_edge_list(
      make_rmat(16, 16, 42), {.symmetrize = true, .remove_self_loops = true, .deduplicate = true});
  std::cout << "R-MAT graph: " << g.num_vertices() << " vertices, " << g.num_edges()
            << " directed edges (" << g.memory_bytes() / (1 << 20) << " MiB CSR)\n";

  const auto dist = bfs(par, g, 0);
  const bool bfs_ok = dist == bfs(g, 0);
  const auto reached =
      std::count_if(dist.begin(), dist.end(), [](vertex_t d) { return d != invalid_vertex; });
  vertex_t depth = 0;
  for (const vertex_t d : dist) {
    if (d != invalid_vertex)
      depth = std::max(depth, d);
  }
  std::cout << "BFS from 0: reached " << reached << " vertices, depth " << depth
            << (bfs_ok ? "" : " MISMATCH") << '\n';

  const auto labels = connected_components(par, g);
  const bool cc_ok = labels == connected_components(g);
  std::cout << "connected components: " << count_components(labels) << (cc_ok ? "" : " MISMATCH")
            << '\n';

  const auto pr = pagerank(par, g);
  const auto top = std::max_element(pr.ranks.begin(), pr.ranks.end()) - pr.ranks.begin();
  std::cout << "PageRank: " << pr.iterations << " iterations, converged=" << pr.converged
            << ", top vertex " << top << " (degree " << g.out_degree(static_cast<vertex_t>(top))
            << ", rank " << pr.ranks[static_cast<std::size_t>(top)] << ")\n";
  return bfs_ok && cc_ok && pr.converged ? 0 : 1;
}
