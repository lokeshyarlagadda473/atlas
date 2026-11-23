#include "atlas/graph/io.hpp"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>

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
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    const auto first = line.find_first_not_of(" \t");
    if (first == std::string::npos) {
      continue;
    }
    if (line[first] == '#' || line[first] == '%') {
      const auto key = line.find("vertices:");
      if (key != std::string::npos) {
        std::istringstream rest(line.substr(key + 9));
        if (rest >> declared) {
          has_declared = true;
        }
      }
      continue;
    }
    std::istringstream entry(line);
    std::uint64_t u = 0, v = 0;
    if (!(entry >> u >> v)) {
      return Error{ErrorCode::parse_error,
                   "edge list line " + std::to_string(line_no) + ": expected two vertex ids"};
    }
    if (u >= invalid_vertex || v >= invalid_vertex) {
      return Error{ErrorCode::parse_error,
                   "edge list line " + std::to_string(line_no) + ": vertex id exceeds 32 bits"};
    }
    max_id = std::max({max_id, u, v});
    any = true;
    list.edges.emplace_back(static_cast<vertex_t>(u), static_cast<vertex_t>(v));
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
