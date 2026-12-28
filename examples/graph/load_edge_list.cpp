// Load a graph from an edge list file and print a small summary.
//
// Usage:
//   load_edge_list [path/to/edges.txt]
//
// With no argument it reads the bundled sample_edges.txt next to this file
// (the path is baked in by examples/CMakeLists.txt so the CTest run finds it
// from the build directory too). Each non-comment line is "u v"; a leading
// "# nodes N" line sets the vertex count, including isolated vertices.

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

#include "atlas/graph/graph.hpp"
#include "atlas/graph/io.hpp"

#ifndef ATLAS_SAMPLE_EDGES
#define ATLAS_SAMPLE_EDGES "examples/graph/sample_edges.txt"
#endif

int main(int argc, char** argv) {
  const std::string path = argc > 1 ? argv[1] : ATLAS_SAMPLE_EDGES;

  auto edges = atlas::graph::read_edge_list(path);
  if (!edges) {
    // A missing file or a malformed line both land here. The error message
    // names the file and, for a bad line, the line number.
    std::cerr << "could not load edge list from " << path << ": "
              << edges.error().message << '\n';
    return 1;
  }

  const auto graph = atlas::graph::CsrGraph::from_edge_list(
      *edges, atlas::graph::GraphBuildOptions{.symmetrize = true});

  std::size_t max_degree = 0;
  std::uint32_t max_vertex = 0;
  for (std::uint32_t v = 0; v < graph.num_vertices(); ++v) {
    const auto degree = graph.out_degree(v);
    if (degree > max_degree) {
      max_degree = degree;
      max_vertex = v;
    }
  }

  std::cout << "loaded " << path << '\n'
            << "vertices: " << graph.num_vertices() << '\n'
            << "stored edges (after symmetrizing): " << graph.num_edges()
            << '\n'
            << "highest degree: vertex " << max_vertex << " with "
            << max_degree << " neighbours\n";
  return 0;
}
