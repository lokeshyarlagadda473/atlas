// Graph workloads: BFS (CSR vs adjacency list, sequential vs parallel),
// connected components, PageRank on R-MAT graphs.

#include <memory>

#include "atlas/graph.hpp"
#include "atlasbench/benchmark.hpp"

namespace atlasbench {
namespace {

using namespace atlas::graph;

/// R-MAT scale for each size label (2^scale vertices, edge factor 16).
const std::map<std::string, std::size_t> rmat_scales{{"small", 14}, {"medium", 18}, {"large", 21}};

EdgeList build_edges(std::size_t scale) {
  return make_rmat(static_cast<unsigned>(scale), 16, 20261122);
}

const GraphBuildOptions undirected{
    .symmetrize = true, .remove_self_loops = true, .deduplicate = true};

enum class BfsKind { csr_parallel, csr_sequential, adjacency_sequential };

class BfsCase final : public Case {
 public:
  BfsCase(const Instance& in, BfsKind kind) : in_(in), kind_(kind) {}
  void setup() override {
    const EdgeList edges = build_edges(in_.n);
    csr_ = CsrGraph::from_edge_list(edges, undirected);
    if (kind_ == BfsKind::adjacency_sequential) {
      adj_ = AdjacencyListGraph::from_edge_list(edges, undirected);
    }
    // Start from the highest-degree vertex so the search covers the giant component.
    for (vertex_t v = 0; v < csr_.num_vertices(); ++v) {
      if (csr_.out_degree(v) > csr_.out_degree(source_))
        source_ = v;
    }
    items_per_run = static_cast<double>(csr_.num_edges());
    items_unit = "edge";
  }
  void run() override {
    switch (kind_) {
      case BfsKind::csr_parallel:
        dist_ = bfs(in_.policy(), csr_, source_);
        break;
      case BfsKind::csr_sequential:
        dist_ = bfs(csr_, source_);
        break;
      case BfsKind::adjacency_sequential:
        dist_ = bfs(adj_, source_);
        break;
    }
  }
  bool verify() override { return dist_ == bfs(csr_, source_); }

 private:
  Instance in_;
  BfsKind kind_;
  CsrGraph csr_;
  AdjacencyListGraph adj_;
  vertex_t source_ = 0;
  std::vector<vertex_t> dist_;
};

class ComponentsCase final : public Case {
 public:
  explicit ComponentsCase(const Instance& in) : in_(in) {}
  void setup() override {
    g_ = CsrGraph::from_edge_list(build_edges(in_.n), undirected);
    items_per_run = static_cast<double>(g_.num_edges());
    items_unit = "edge";
  }
  void run() override {
    labels_ =
        in_.pool != nullptr ? connected_components(in_.policy(), g_) : connected_components(g_);
  }
  bool verify() override { return labels_ == connected_components(g_); }

 private:
  Instance in_;
  CsrGraph g_;
  std::vector<vertex_t> labels_;
};

class PageRankCase final : public Case {
 public:
  explicit PageRankCase(const Instance& in) : in_(in) {}
  void setup() override {
    g_ = CsrGraph::from_edge_list(build_edges(in_.n), {.remove_self_loops = true});
    items_per_run = static_cast<double>(g_.num_edges()) * iterations;
    items_unit = "edge";
  }
  void run() override {
    // Fixed iteration count; transpose construction is included in the time.
    result_ = pagerank(in_.policy(), g_, {.tolerance = 0.0, .max_iterations = iterations});
  }
  bool verify() override {
    double total = 0.0;
    for (const double r : result_.ranks)
      total += r;
    return result_.iterations == iterations && std::abs(total - 1.0) < 1e-9;
  }
  static constexpr std::size_t iterations = 20;

 private:
  Instance in_;
  CsrGraph g_;
  PageRankResult result_;
};

}  // namespace

void register_graph_benchmarks(Registry& registry) {
  const std::string rmat =
      "R-MAT (a=.57, b=.19, c=.19), edge factor 16, fixed seed; sizes are the "
      "R-MAT scale (2^scale vertices); symmetrized, deduplicated.";
  registry.add(Spec{.name = "graph.bfs",
                    .group = "graph",
                    .description = "Level-synchronous parallel BFS on a CSR graph.",
                    .methodology = rmat + " Source: max-degree vertex. Throughput counts all "
                                          "directed edges (TEPS-like).",
                    .baseline = "baseline.bfs_sequential",
                    .limitations = "Top-down only (no direction optimization); frontier merge is "
                                   "sequential.",
                    .parallel = true,
                    .sizes = rmat_scales,
                    .variants = {{{"schedule", "static"}}, {{"schedule", "dynamic"}}},
                    .make = [](const Instance& in) {
                      return std::make_unique<BfsCase>(in, BfsKind::csr_parallel);
                    }});
  registry.add(Spec{.name = "baseline.bfs_sequential",
                    .group = "baseline",
                    .description = "Queue-based sequential BFS on the same CSR graph.",
                    .methodology = rmat,
                    .baseline = "none",
                    .limitations = "",
                    .parallel = false,
                    .sizes = rmat_scales,
                    .make = [](const Instance& in) {
                      return std::make_unique<BfsCase>(in, BfsKind::csr_sequential);
                    }});
  registry.add(
      Spec{.name = "graph.bfs_adjacency_list",
           .group = "graph",
           .description = "Sequential BFS on a vector-of-vectors adjacency list "
                          "(graph-structure comparison with baseline.bfs_sequential).",
           .methodology = rmat,
           .baseline = "baseline.bfs_sequential",
           .limitations = "Allocation layout of the adjacency list depends on the allocator.",
           .parallel = false,
           .sizes = rmat_scales,
           .make = [](const Instance& in) {
             return std::make_unique<BfsCase>(in, BfsKind::adjacency_sequential);
           }});
  registry.add(
      Spec{.name = "graph.connected_components",
           .group = "graph",
           .description = "Parallel min-label propagation connected components.",
           .methodology = rmat,
           .baseline = "union-find (same benchmark verifies against it)",
           .limitations = "Label propagation needs O(diameter) sweeps; union-find is "
                          "often faster sequentially.",
           .parallel = true,
           .sizes = rmat_scales,
           .make = [](const Instance& in) { return std::make_unique<ComponentsCase>(in); }});
  registry.add(Spec{.name = "graph.pagerank",
                    .group = "graph",
                    .description = "20 PageRank power iterations (pull formulation).",
                    .methodology = "Directed R-MAT graph (not symmetrized), self-loops removed; "
                                   "includes building the transpose.",
                    .baseline = "same benchmark at threads=1",
                    .limitations = "Fixed iteration count; convergence is not measured here.",
                    .parallel = true,
                    .sizes = rmat_scales,
                    .make = [](const Instance& in) { return std::make_unique<PageRankCase>(in); }});
}

}  // namespace atlasbench
