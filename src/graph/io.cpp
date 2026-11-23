#include "atlas/graph/io.hpp"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>

#include "atlas/core/parse.hpp"

namespace atlas::graph {

Result<EdgeList> read_edge_list(std::istream& in) {
  EdgeList list;
  std::string line;
  std::size_t line_no = 0;
  std::uint64_t declared = 0;
  bool has_declared = false;
  std::uint64_t max_id = 0;
  bool any = false;
  while (std::getline(in, line)) {
    ++line_no;
    const std::string_view view(line);
    if (is_blank(view)) {
      continue;
    }
    const std::size_t first = view.find_first_not_of(" \t\r");
    if (view[first] == '#' || view[first] == '%') {
      const std::size_t key = view.find("vertices:");
      if (key != std::string_view::npos) {
        std::string_view value[1];
        if (split_tokens(view.substr(key + 9), value, 1) == 1) {
          if (const auto d = parse_u64(value[0])) {
            declared = *d;
            has_declared = true;
          }
        }
      }
      continue;
    }
    // "u v" with optional extra columns (e.g. weights), which are ignored.
    std::string_view t[3];
    const std::size_t nt = split_tokens(view, t, 3);
    const auto u = nt >= 2 ? parse_u64(t[0]) : std::nullopt;
    const auto v = nt >= 2 ? parse_u64(t[1]) : std::nullopt;
    if (!u || !v) {
      return Error{ErrorCode::parse_error, "edge list line " + std::to_string(line_no) +
                                               ": expected two non-negative decimal vertex ids"};
    }
    if (*u >= invalid_vertex || *v >= invalid_vertex) {
      return Error{ErrorCode::parse_error,
                   "edge list line " + std::to_string(line_no) + ": vertex id exceeds 32 bits"};
    }
    max_id = std::max({max_id, *u, *v});
    any = true;
    list.edges.emplace_back(static_cast<vertex_t>(*u), static_cast<vertex_t>(*v));
  }
  const std::uint64_t inferred = any ? max_id + 1 : 0;
  if (inferred >= invalid_vertex) {
    return Error{ErrorCode::parse_error,
                 "edge list: vertex ids imply 2^32-1 or more vertices, which exceeds the "
                 "32-bit vertex id range"};
  }
  if (has_declared) {
    if (declared < inferred || declared >= invalid_vertex) {
      return Error{ErrorCode::parse_error, "edge list: declared vertex count is inconsistent"};
    }
    list.num_vertices = static_cast<vertex_t>(declared);
  } else {
    list.num_vertices = static_cast<vertex_t>(inferred);
  }
  return list;
}

Result<EdgeList> read_edge_list(const std::filesystem::path& path) {
  std::ifstream in(path);
  if (!in) {
    return Error{ErrorCode::io_error, "cannot open '" + path.string() + "'"};
  }
  return read_edge_list(in);
}

Status write_edge_list(std::ostream& out, const EdgeList& edges) {
  const ClassicLocaleGuard locale_guard(out);
  out << "# vertices: " << edges.num_vertices << '\n';
  out << "# edges: " << edges.edges.size() << '\n';
  for (const auto& [u, v] : edges.edges) {
    out << u << ' ' << v << '\n';
  }
  if (!out) {
    return Error{ErrorCode::io_error, "write_edge_list: stream error"};
  }
  return {};
}

Status write_edge_list(const std::filesystem::path& path, const EdgeList& edges) {
  std::ofstream out(path);
  if (!out) {
    return Error{ErrorCode::io_error, "cannot open '" + path.string() + "' for writing"};
  }
  return write_edge_list(out, edges);
}

}  // namespace atlas::graph
