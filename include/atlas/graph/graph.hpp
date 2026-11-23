#pragma once

/// @file graph.hpp
/// Graph representations: edge lists, adjacency lists, and CSR.
///
/// Vertex ids are 32-bit (`vertex_t`), which limits graphs to fewer than
/// 2^32 - 1 vertices but halves the memory traffic of traversal compared
/// with 64-bit ids. Edge offsets are 64-bit, so edge counts are unbounded.

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <utility>
#include <vector>

namespace atlas::graph {

using vertex_t = std::uint32_t;
using edge_t = std::size_t;

/// Sentinel for "no vertex" / "unreachable".
inline constexpr vertex_t invalid_vertex = std::numeric_limits<vertex_t>::max();

/// A list of directed edges (u, v) over vertices [0, num_vertices).
struct EdgeList {
  vertex_t num_vertices = 0;
  std::vector<std::pair<vertex_t, vertex_t>> edges;
};

struct GraphBuildOptions {
  /// Add (v, u) for every (u, v), producing an undirected graph.
  bool symmetrize = false;
  bool remove_self_loops = false;
  /// Remove repeated (u, v) pairs. Neighbour lists are always sorted.
  bool deduplicate = false;
};

class CsrGraph;

/// Vector-of-vectors adjacency list. Easy to mutate; less cache friendly
/// than CsrGraph for traversal.
class AdjacencyListGraph {
 public:
  AdjacencyListGraph() = default;
  explicit AdjacencyListGraph(vertex_t num_vertices) : adjacency_(num_vertices) {}

  static AdjacencyListGraph from_edge_list(const EdgeList& edges,
                                           const GraphBuildOptions& options = {});

  /// Adds directed edge u -> v. Throws AtlasError(out_of_range).
  void add_edge(vertex_t u, vertex_t v);
  /// Adds u -> v and v -> u (once if u == v).
  void add_undirected_edge(vertex_t u, vertex_t v);

  [[nodiscard]] vertex_t num_vertices() const noexcept {
    return static_cast<vertex_t>(adjacency_.size());
  }
  [[nodiscard]] std::size_t num_edges() const noexcept { return num_edges_; }
  [[nodiscard]] std::span<const vertex_t> neighbors(vertex_t v) const noexcept {
    return adjacency_[v];
  }
  [[nodiscard]] std::size_t out_degree(vertex_t v) const noexcept { return adjacency_[v].size(); }

  [[nodiscard]] CsrGraph to_csr() const;

 private:
  std::vector<std::vector<vertex_t>> adjacency_;
  std::size_t num_edges_ = 0;
};

/// Compressed sparse row graph: out-neighbours of v are
/// targets[offsets[v] .. offsets[v+1]). Immutable after construction.
class CsrGraph {
 public:
  CsrGraph() = default;
  /// Validates and adopts raw arrays. Throws AtlasError(invalid_argument).
  CsrGraph(vertex_t num_vertices, std::vector<edge_t> offsets, std::vector<vertex_t> targets);

  /// O(V + E log(max degree)).
  static CsrGraph from_edge_list(const EdgeList& edges, const GraphBuildOptions& options = {});

  [[nodiscard]] vertex_t num_vertices() const noexcept { return num_vertices_; }
  [[nodiscard]] std::size_t num_edges() const noexcept { return targets_.size(); }
  [[nodiscard]] std::span<const vertex_t> neighbors(vertex_t v) const noexcept {
    return {targets_.data() + offsets_[v], offsets_[v + 1] - offsets_[v]};
  }
  [[nodiscard]] std::size_t out_degree(vertex_t v) const noexcept {
    return offsets_[v + 1] - offsets_[v];
  }
  [[nodiscard]] std::span<const edge_t> offsets() const noexcept { return offsets_; }
  [[nodiscard]] std::span<const vertex_t> targets() const noexcept { return targets_; }

  /// Graph with every edge reversed (in-neighbour lists). O(V + E).
  [[nodiscard]] CsrGraph transpose() const;
  /// True if for every edge (u, v) the edge (v, u) exists. Edge multiplicity is
  /// ignored. O(V + E log d).
  [[nodiscard]] bool is_symmetric() const;
  [[nodiscard]] std::size_t memory_bytes() const noexcept {
    return offsets_.size() * sizeof(edge_t) + targets_.size() * sizeof(vertex_t);
  }

 private:
  vertex_t num_vertices_ = 0;
  std::vector<edge_t> offsets_{0};
  std::vector<vertex_t> targets_;
};

/// Requirements for generic graph algorithms (satisfied by both classes).
template <class G>
concept GraphView = requires(const G& g, vertex_t v) {
  { g.num_vertices() } -> std::convertible_to<vertex_t>;
  { g.neighbors(v) } -> std::convertible_to<std::span<const vertex_t>>;
};

}  // namespace atlas::graph
