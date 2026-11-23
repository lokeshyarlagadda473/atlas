#include "atlas/graph/graph.hpp"

#include <algorithm>
#include <numeric>
#include <string>

#include "atlas/core/error.hpp"

namespace atlas::graph {
namespace {

void check_vertex(vertex_t v, vertex_t n) {
  require(
      v < n, ErrorCode::out_of_range,
      "vertex " + std::to_string(v) + " out of range (num_vertices = " + std::to_string(n) + ")");
}

}  // namespace

void AdjacencyListGraph::add_edge(vertex_t u, vertex_t v) {
  check_vertex(u, num_vertices());
  check_vertex(v, num_vertices());
  adjacency_[u].push_back(v);
  ++num_edges_;
}

void AdjacencyListGraph::add_undirected_edge(vertex_t u, vertex_t v) {
  add_edge(u, v);
  if (u != v) {
    add_edge(v, u);
  }
}

AdjacencyListGraph AdjacencyListGraph::from_edge_list(const EdgeList& edges,
                                                      const GraphBuildOptions& options) {
  // Build through CSR so that both representations apply identical
  // symmetrization, self-loop and deduplication rules.
  const CsrGraph csr = CsrGraph::from_edge_list(edges, options);
  AdjacencyListGraph g(csr.num_vertices());
  for (vertex_t v = 0; v < csr.num_vertices(); ++v) {
    const auto nbrs = csr.neighbors(v);
    g.adjacency_[v].assign(nbrs.begin(), nbrs.end());
    g.num_edges_ += nbrs.size();
  }
  return g;
}

CsrGraph AdjacencyListGraph::to_csr() const {
  std::vector<edge_t> offsets(adjacency_.size() + 1, 0);
  for (std::size_t v = 0; v < adjacency_.size(); ++v) {
    offsets[v + 1] = offsets[v] + adjacency_[v].size();
  }
  std::vector<vertex_t> targets;
  targets.reserve(offsets.back());
  for (const auto& list : adjacency_) {
    targets.insert(targets.end(), list.begin(), list.end());
  }
  return CsrGraph(num_vertices(), std::move(offsets), std::move(targets));
}

CsrGraph::CsrGraph(vertex_t num_vertices, std::vector<edge_t> offsets,
                   std::vector<vertex_t> targets)
    : num_vertices_(num_vertices), offsets_(std::move(offsets)), targets_(std::move(targets)) {
  require(num_vertices != invalid_vertex, ErrorCode::invalid_argument,
          "CsrGraph: too many vertices for 32-bit ids");
  require(offsets_.size() == static_cast<std::size_t>(num_vertices_) + 1,
          ErrorCode::invalid_argument, "CsrGraph: offsets must have num_vertices+1 entries");
  require(offsets_.front() == 0 && offsets_.back() == targets_.size(), ErrorCode::invalid_argument,
          "CsrGraph: offsets must start at 0 and end at num_edges");
  for (std::size_t v = 0; v < num_vertices_; ++v) {
    require(offsets_[v] <= offsets_[v + 1], ErrorCode::invalid_argument,
            "CsrGraph: offsets are not monotone");
  }
  for (const vertex_t t : targets_) {
    require(t < num_vertices_, ErrorCode::invalid_argument, "CsrGraph: target out of range");
  }
}

CsrGraph CsrGraph::from_edge_list(const EdgeList& edges, const GraphBuildOptions& options) {
  const vertex_t n = edges.num_vertices;
  require(n != invalid_vertex, ErrorCode::invalid_argument, "CsrGraph: too many vertices");
  std::vector<edge_t> offsets(static_cast<std::size_t>(n) + 1, 0);
  auto keep = [&](vertex_t u, vertex_t v) { return !(options.remove_self_loops && u == v); };
  for (const auto& [u, v] : edges.edges) {
    check_vertex(u, n);
    check_vertex(v, n);
    if (!keep(u, v))
      continue;
    ++offsets[static_cast<std::size_t>(u) + 1];
    if (options.symmetrize && u != v) {
      ++offsets[static_cast<std::size_t>(v) + 1];
    }
  }
  std::partial_sum(offsets.begin(), offsets.end(), offsets.begin());
  std::vector<vertex_t> targets(offsets.back());
  std::vector<edge_t> cursor(offsets.begin(), offsets.end() - 1);
  for (const auto& [u, v] : edges.edges) {
    if (!keep(u, v))
      continue;
    targets[cursor[u]++] = v;
    if (options.symmetrize && u != v) {
      targets[cursor[v]++] = u;
    }
  }
  // Sort each neighbour list (and optionally remove duplicates).
  std::vector<edge_t> new_offsets(offsets.size(), 0);
  std::size_t write = 0;
  for (std::size_t v = 0; v < n; ++v) {
    auto first = targets.begin() + static_cast<std::ptrdiff_t>(offsets[v]);
    auto last = targets.begin() + static_cast<std::ptrdiff_t>(offsets[v + 1]);
    std::sort(first, last);
    if (options.deduplicate) {
      last = std::unique(first, last);
    }
    for (auto it = first; it != last; ++it) {
      targets[write++] = *it;
    }
    new_offsets[v + 1] = write;
  }
  targets.resize(write);
  targets.shrink_to_fit();
  CsrGraph g;
  g.num_vertices_ = n;
  g.offsets_ = std::move(new_offsets);
  g.targets_ = std::move(targets);
  return g;
}

CsrGraph CsrGraph::transpose() const {
  std::vector<edge_t> offsets(offsets_.size(), 0);
  for (const vertex_t t : targets_) {
    ++offsets[static_cast<std::size_t>(t) + 1];
  }
  std::partial_sum(offsets.begin(), offsets.end(), offsets.begin());
  std::vector<vertex_t> targets(targets_.size());
  std::vector<edge_t> cursor(offsets.begin(), offsets.end() - 1);
  for (vertex_t u = 0; u < num_vertices_; ++u) {
    for (const vertex_t v : neighbors(u)) {
      targets[cursor[v]++] = u;  // sources visited in order => sorted lists
    }
  }
  CsrGraph t;
  t.num_vertices_ = num_vertices_;
  t.offsets_ = std::move(offsets);
  t.targets_ = std::move(targets);
  return t;
}

bool CsrGraph::is_symmetric() const {
  // Symmetric means: for every edge (u, v) the edge (v, u) exists. Edge
  // multiplicity is irrelevant, so compare the *sets* of out- and
  // in-neighbours of every vertex (transpose() yields sorted in-lists; the
  // out-lists are sorted here because raw arrays need not be).
  const CsrGraph t = transpose();
  std::vector<vertex_t> out;
  std::vector<vertex_t> in;
  for (vertex_t v = 0; v < num_vertices_; ++v) {
    out.assign(neighbors(v).begin(), neighbors(v).end());
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    in.assign(t.neighbors(v).begin(), t.neighbors(v).end());
    in.erase(std::unique(in.begin(), in.end()), in.end());
    if (out != in) {
      return false;
    }
  }
  return true;
}

}  // namespace atlas::graph
