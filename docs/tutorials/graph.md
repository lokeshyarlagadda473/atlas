# Graph computing tutorial

## Building graphs

```cpp
using namespace atlas::graph;
EdgeList edges = make_rmat(/*scale=*/16, /*edge_factor=*/16, /*seed=*/42);   // 65,536 vertices
CsrGraph g = CsrGraph::from_edge_list(edges, {.symmetrize = true,
                                              .remove_self_loops = true,
                                              .deduplicate = true});
AdjacencyListGraph adj = AdjacencyListGraph::from_edge_list(edges, {.symmetrize = true});
```

Generators return one direction per undirected edge; use `symmetrize = true` for undirected graphs. Vertex ids are 32-bit (`vertex_t`).

Load and save plain edge lists ("u v" per line, `#` comments, optional `# vertices: N`):

```cpp
Result<EdgeList> e = read_edge_list("graph.edges");
Status s = write_edge_list("out.edges", edges);
```

Atlas ships no third-party datasets. The test data in `tests/data/` is hand-written.

## Breadth-first search

```cpp
std::vector<vertex_t> d1 = bfs(g, source);          // sequential, any GraphView (CSR or adjacency list)
std::vector<vertex_t> d2 = bfs(par, g, source);     // parallel level-synchronous, CSR
// unreachable vertices have distance invalid_vertex
```

## Connected components

```cpp
auto labels = connected_components(g);          // union-find
auto same   = connected_components(par, g);     // parallel label propagation; identical labels
std::size_t k = count_components(labels);
```

Edges are treated as undirected, which gives weakly connected components for directed input. Each vertex is labelled with the smallest id in its component.

## PageRank

```cpp
PageRankResult pr = pagerank(par, g, {.damping = 0.85, .tolerance = 1e-10, .max_iterations = 100});
// pr.ranks sums to 1; pr.converged, pr.iterations, pr.final_delta
```

Dangling vertices (no out-edges) spread their rank uniformly. Results are bitwise identical between `seq` and any pool size.

## Complexity summary

| Algorithm | Work | Notes |
|---|---|---|
| `CsrGraph::from_edge_list` | O(V + E log d) | d = max degree (per-list sort) |
| `bfs` (both) | O(V + E) | parallel: O(diameter) synchronization steps |
| `connected_components(g)` | O(E α(V)) | union-find with path halving |
| `connected_components(par, g)` | O(E · sweeps) | sweeps ≤ component diameter + 1 |
| `pagerank` | O((V + E) · iterations) | plus one O(V + E) transpose |
