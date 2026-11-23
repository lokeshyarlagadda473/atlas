# Graph subsystem

Source: `include/atlas/graph/*.hpp`, `src/graph/*.cpp`.

## Representations

| Type | Memory | Strengths | Weaknesses |
|---|---|---|---|
| `EdgeList` | 8 B/edge | input/output, generators | no adjacency queries |
| `AdjacencyListGraph` | vector per vertex (24 B header + heap block) | easy incremental construction | pointer chasing; one allocation per vertex |
| `CsrGraph` | 8 B/vertex offsets + 4 B/edge targets | contiguous, cache friendly, immutable | rebuild to modify |

Both adjacency types satisfy the `GraphView` concept (`num_vertices()`, `neighbors(v)` → `span<const vertex_t>`). The sequential `bfs` template therefore runs on either; the AtlasBench pair `baseline.bfs_sequential` / `graph.bfs_adjacency_list` compares the two layouts.

`CsrGraph::from_edge_list` builds with a counting sort, then sorts each neighbour list, optionally symmetrizing, removing self-loops and deduplicating. The adjacency-list builder goes through CSR so that both apply identical rules.

## Algorithms

**BFS (parallel)**: level-synchronous, top-down. The frontier is split into min(|F|, 8P) chunks. Each chunk scans its vertices' neighbours and claims unvisited ones with a CAS on an atomic distance array, appending them to a chunk-local output vector. The chunk outputs are concatenated into the next frontier, so each vertex enters exactly one frontier. Distances equal those of sequential BFS (tested on R-MAT graphs under three schedules). Limitations: no direction-optimizing (bottom-up) phase; the frontier merge is sequential.

**Connected components**: sequential union-find with path halving, where the root of every set is its minimum id. The parallel version is min-label propagation: each sweep lowers the larger endpoint label of every edge to the smaller one with an atomic min, until a sweep changes nothing. Both treat edges as undirected and give identical labels.

**PageRank**: pull-based power iteration over the transpose. Per iteration: compute `contrib[u] = rank[u]/outdeg[u]`, compute the dangling mass with a deterministic reduction, set `new[v] = (1−d)/n + d·(dangling/n + Σ contrib[u])`, then take the L1 change with a deterministic reduction. Each vertex's sum is computed by one thread in a fixed order, so results are bitwise identical for any thread count.

## Generators

`make_path`, `make_cycle`, `make_star`, `make_grid_2d`, `make_erdos_renyi` (G(n, m)) and `make_rmat` (Graph500-style parameters a=0.57, b=c=0.19). All use `atlas::Rng`, so a seed produces the same graph on every platform.

## Data policy

No third-party graph datasets are downloaded or redistributed. The test data (`tests/data/*.edges`) is hand-written, and benchmark graphs are generated.
