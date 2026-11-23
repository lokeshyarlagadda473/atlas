#pragma once

/// @file io.hpp
/// Plain-text edge list input/output.
///
/// Format: one edge "u v" per line, 0-based vertex ids separated by
/// whitespace. Lines starting with '#' or '%' are comments. An optional
/// comment "# vertices: N" sets the vertex count (otherwise max id + 1).

#include <filesystem>
#include <istream>
#include <ostream>

#include "atlas/core/result.hpp"
#include "atlas/graph/graph.hpp"

namespace atlas::graph {

[[nodiscard]] Result<EdgeList> read_edge_list(std::istream& in);
[[nodiscard]] Result<EdgeList> read_edge_list(const std::filesystem::path& path);
[[nodiscard]] Status write_edge_list(std::ostream& out, const EdgeList& edges);
[[nodiscard]] Status write_edge_list(const std::filesystem::path& path, const EdgeList& edges);

}  // namespace atlas::graph
