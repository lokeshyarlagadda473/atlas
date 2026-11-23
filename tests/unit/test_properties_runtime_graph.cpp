// Property-based tests for the runtime, graph and memory modules.

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <memory>
#include <numeric>
#include <set>
#include <stdexcept>
#include <vector>

#include <gtest/gtest.h>

#include "atlas/atlas.hpp"

#include "property.hpp"

using namespace atlas;
using atlas_test::property_cases;

namespace {
constexpr std::size_t huge = std::numeric_limits<std::size_t>::max();

struct Pools {
  std::vector<std::unique_ptr<runtime::ThreadPool>> pools;
  Pools() {
    for (std::size_t t : {1u, 2u, 5u}) {
      pools.push_back(std::make_unique<runtime::ThreadPool>(
          runtime::ThreadPoolOptions{.num_threads = t,
                                     .scheduler = t == 2 ? runtime::SchedulerKind::central_queue
                                                         : runtime::SchedulerKind::work_stealing}));
    }
  }
};
}  // namespace

// ---------------------------------------------------------------- runtime

TEST(PropertyRuntime, ParallelForVisitsEveryIndexExactlyOnce) {
  Pools p;
  const runtime::Schedule schedules[] = {runtime::Schedule::static_block,
                                         runtime::Schedule::dynamic, runtime::Schedule::guided,
                                         runtime::Schedule::recursive};
  const std::size_t grains[] = {0, 1, 2, 7, 64, huge, huge - 1, huge / 2};
  ATLAS_PROPERTY(seed, property_cases()) {
    Rng rng(seed);
    const std::size_t begin = rng.uniform_below(50);
    const std::size_t len = rng.uniform_below(3000);
    const auto schedule = schedules[rng.uniform_below(4)];
    const std::size_t grain =
        rng.uniform_below(3) == 0 ? rng.uniform_below(500) : grains[rng.uniform_below(8)];
    auto& pool = *p.pools[rng.uniform_below(p.pools.size())];
    std::vector<std::atomic<int>> hits(len);
    runtime::parallel_for(runtime::ExecutionPolicy(pool, {.schedule = schedule, .grain = grain}),
                          begin, begin + len, [&](std::size_t i) { hits[i - begin].fetch_add(1); });
    for (std::size_t i = 0; i < len; ++i) {
      ASSERT_EQ(hits[i].load(), 1) << "index " << i << " schedule " << runtime::to_string(schedule)
                                   << " grain " << grain << " len " << len;
    }
  }
}

TEST(PropertyRuntime, ParallelRangeBodiesGetDisjointInOrderChunksCoveringTheRange) {
  Pools p;
  ATLAS_PROPERTY(seed, property_cases()) {
    Rng rng(seed);
    const std::size_t begin = rng.uniform_below(100), len = 1 + rng.uniform_below(2000);
    const auto schedule = static_cast<runtime::Schedule>(rng.uniform_below(4));
    std::vector<std::pair<std::size_t, std::size_t>> chunks;
    std::mutex m;
    runtime::parallel_for_range(
        runtime::ExecutionPolicy(*p.pools[rng.uniform_below(3)],
                                 {.schedule = schedule, .grain = rng.uniform_below(100)}),
        begin, begin + len, [&](std::size_t b, std::size_t e) {
          std::lock_guard<std::mutex> lock(m);
          chunks.emplace_back(b, e);
        });
    std::sort(chunks.begin(), chunks.end());
    std::size_t cursor = begin;
    for (const auto& [b, e] : chunks) {
      ASSERT_EQ(b, cursor) << "gap or overlap";
      ASSERT_LT(b, e) << "empty chunk";
      cursor = e;
    }
    EXPECT_EQ(cursor, begin + len);
  }
}

TEST(PropertyRuntime, ParallelReduceIsExactForIntegersAndRaceFreeForBool) {
  Pools p;
  ATLAS_PROPERTY(seed, property_cases()) {
    Rng rng(seed);
    const std::size_t n = rng.uniform_below(5000);
    const std::size_t grain = rng.uniform_below(2) == 0 ? 0 : 1 + rng.uniform_below(600);
    const auto schedule = static_cast<runtime::Schedule>(rng.uniform_below(4));
    auto& pool = *p.pools[rng.uniform_below(3)];
    const runtime::ExecutionPolicy par(pool, {.schedule = schedule, .grain = grain});
    const std::uint64_t got = runtime::parallel_reduce(
        par, 0, n, std::uint64_t{0},
        [](std::size_t b, std::size_t e, std::uint64_t acc) {
          for (std::size_t i = b; i < e; ++i)
            acc += i * i;
          return acc;
        },
        std::plus<>{});
    std::uint64_t want = 0;
    for (std::size_t i = 0; i < n; ++i)
      want += i * i;
    EXPECT_EQ(got, want);
    // T = bool exercises the slot type (a bit-packed vector<bool> would race).
    const std::size_t target = n == 0 ? 0 : rng.uniform_below(n);
    const bool found = runtime::parallel_reduce(
        par, 0, n, false,
        [&](std::size_t b, std::size_t e, bool acc) { return acc || (b <= target && target < e); },
        std::logical_or<>{});
    EXPECT_EQ(found, n != 0);
  }
}

TEST(PropertyRuntime, ExceptionsFromAnyIterationReachTheCaller) {
  Pools p;
  ATLAS_PROPERTY(seed, property_cases(80)) {
    Rng rng(seed);
    const std::size_t n = 1 + rng.uniform_below(2000);
    const std::size_t bad = rng.uniform_below(n);
    const auto schedule = static_cast<runtime::Schedule>(rng.uniform_below(4));
    std::atomic<std::size_t> ran{0};
    try {
      runtime::parallel_for(
          runtime::ExecutionPolicy(*p.pools[rng.uniform_below(3)],
                                   {.schedule = schedule, .grain = 1 + rng.uniform_below(50)}),
          0, n, [&](std::size_t i) {
            ran.fetch_add(1);
            if (i == bad)
              throw std::out_of_range("injected");
          });
      FAIL() << "exception was swallowed";
    } catch (const std::out_of_range&) {
    }
    EXPECT_GE(ran.load(), 1u);
    EXPECT_LE(ran.load(), n);
  }
}

TEST(PropertyRuntime, RandomTaskGraphsRespectDependenciesAndFailureSemantics) {
  Pools p;
  ATLAS_PROPERTY(seed, property_cases(80)) {
    Rng rng(seed);
    const std::size_t n = 1 + rng.uniform_below(60);
    std::vector<std::vector<std::size_t>> preds(n);
    for (std::size_t j = 1; j < n; ++j) {
      const std::size_t k = rng.uniform_below(4);
      for (std::size_t e = 0; e < k; ++e)
        preds[j].push_back(rng.uniform_below(j));  // dups allowed
    }
    const bool inject = rng.uniform_below(3) == 0;
    const std::size_t bad = inject ? rng.uniform_below(n) : n;
    std::vector<std::atomic<int>> done(n), runs(n);
    std::atomic<int> violations{0};
    runtime::TaskGraph g;
    for (std::size_t i = 0; i < n; ++i) {
      g.add_task([&, i] {
        for (const std::size_t q : preds[i]) {
          if (done[q].load(std::memory_order_acquire) == 0)
            violations.fetch_add(1);
        }
        runs[i].fetch_add(1);
        if (i == bad)
          throw std::runtime_error("injected");
        done[i].store(1, std::memory_order_release);
      });
    }
    for (std::size_t i = 0; i < n; ++i)
      for (const std::size_t q : preds[i])
        g.add_dependency(q, i);
    auto& pool = *p.pools[rng.uniform_below(3)];
    bool threw = false;
    try {
      g.run(pool);
    } catch (const std::runtime_error&) {
      threw = true;
    }
    EXPECT_EQ(violations.load(), 0);
    EXPECT_EQ(threw, inject);
    for (std::size_t i = 0; i < n; ++i) {
      EXPECT_LE(runs[i].load(), 1) << "node ran twice: " << i;
      if (!inject) {
        EXPECT_EQ(runs[i].load(), 1) << "node never ran: " << i;
      }
    }
    if (inject) {
      // A node that ran must have had all its predecessors completed (checked
      // via `violations`); descendants of the failed node must not have run.
      std::vector<bool> tainted(n, false);
      tainted[bad] = true;
      for (std::size_t i = bad + 1; i < n; ++i)
        for (const std::size_t q : preds[i])
          if (tainted[q])
            tainted[i] = true;
      for (std::size_t i = bad + 1; i < n; ++i) {
        if (tainted[i]) {
          EXPECT_EQ(runs[i].load(), 0) << "descendant of failed node ran: " << i;
        }
      }
    }
  }
}

// ------------------------------------------------------------------ graph

namespace {
struct RefGraph {
  std::size_t n = 0;
  std::vector<std::vector<std::size_t>> adj;  // sorted per vertex
};

RefGraph build_reference(const graph::EdgeList& e, const graph::GraphBuildOptions& o) {
  RefGraph g;
  g.n = e.num_vertices;
  g.adj.assign(g.n, {});
  for (const auto& [u, v] : e.edges) {
    if (o.remove_self_loops && u == v)
      continue;
    g.adj[u].push_back(v);
    if (o.symmetrize && u != v)
      g.adj[v].push_back(u);
  }
  for (auto& l : g.adj) {
    std::sort(l.begin(), l.end());
    if (o.deduplicate)
      l.erase(std::unique(l.begin(), l.end()), l.end());
  }
  return g;
}

graph::EdgeList random_edges(Rng& rng, std::size_t max_n, std::size_t max_m) {
  graph::EdgeList e;
  e.num_vertices = static_cast<graph::vertex_t>(rng.uniform_below(max_n + 1));  // 0 allowed
  if (e.num_vertices > 0) {
    const std::size_t m = rng.uniform_below(max_m + 1);
    for (std::size_t i = 0; i < m; ++i) {  // self-loops and duplicates occur naturally
      e.edges.emplace_back(static_cast<graph::vertex_t>(rng.uniform_below(e.num_vertices)),
                           static_cast<graph::vertex_t>(rng.uniform_below(e.num_vertices)));
    }
  }
  return e;
}
}  // namespace

TEST(PropertyGraph, CsrAndAdjacencyListMatchTheNaiveConstruction) {
  ATLAS_PROPERTY(seed, property_cases()) {
    Rng rng(seed);
    const graph::EdgeList e = random_edges(rng, 25, 90);
    const graph::GraphBuildOptions o{.symmetrize = rng.uniform_below(2) == 0,
                                     .remove_self_loops = rng.uniform_below(2) == 0,
                                     .deduplicate = rng.uniform_below(2) == 0};
    const RefGraph ref = build_reference(e, o);
    const graph::CsrGraph csr = graph::CsrGraph::from_edge_list(e, o);
    const auto adj = graph::AdjacencyListGraph::from_edge_list(e, o);
    ASSERT_EQ(csr.num_vertices(), ref.n);
    std::size_t edges = 0;
    for (graph::vertex_t v = 0; v < ref.n; ++v) {
      const auto nbrs = csr.neighbors(v);
      EXPECT_EQ(std::vector<std::size_t>(nbrs.begin(), nbrs.end()), ref.adj[v]) << "vertex " << v;
      const auto a = adj.neighbors(v);
      EXPECT_EQ(std::vector<std::size_t>(a.begin(), a.end()), ref.adj[v]);
      edges += ref.adj[v].size();
    }
    EXPECT_EQ(csr.num_edges(), edges);
    // Symmetry: compare with the definition on the reference adjacency.
    bool symmetric = true;
    for (std::size_t u = 0; u < ref.n && symmetric; ++u)
      for (std::size_t v : ref.adj[u])
        if (!std::binary_search(ref.adj[v].begin(), ref.adj[v].end(), u))
          symmetric = false;
    EXPECT_EQ(csr.is_symmetric(), symmetric);
    // Transpose twice returns the same lists (as multisets).
    const graph::CsrGraph tt = csr.transpose().transpose();
    for (graph::vertex_t v = 0; v < ref.n; ++v) {
      const auto nbrs = tt.neighbors(v);
      EXPECT_EQ(std::vector<std::size_t>(nbrs.begin(), nbrs.end()), ref.adj[v]);
    }
  }
}

TEST(PropertyGraph, BfsComponentsAndPageRankMatchIndependentReferences) {
  Pools p;
  ATLAS_PROPERTY(seed, property_cases(100)) {
    Rng rng(seed);
    const graph::EdgeList e = random_edges(rng, 30, 100);
    const bool undirected = rng.uniform_below(2) == 0;
    const graph::GraphBuildOptions o{.symmetrize = undirected};
    const RefGraph ref = build_reference(e, o);
    const graph::CsrGraph g = graph::CsrGraph::from_edge_list(e, o);
    const std::size_t n = ref.n;
    const runtime::ExecutionPolicy par(
        *p.pools[rng.uniform_below(3)],
        {.schedule = static_cast<runtime::Schedule>(rng.uniform_below(3))});

    // Reference distances: Floyd-Warshall on hop counts (shares no code with BFS).
    const std::size_t inf = 1'000'000;
    std::vector<std::vector<std::size_t>> d(n, std::vector<std::size_t>(n, inf));
    for (std::size_t i = 0; i < n; ++i) {
      d[i][i] = 0;
      for (std::size_t v : ref.adj[i])
        d[i][v] = std::min<std::size_t>(d[i][v], 1);
    }
    for (std::size_t k = 0; k < n; ++k)
      for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j)
          d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);

    if (n > 0) {
      const auto source = static_cast<graph::vertex_t>(rng.uniform_below(n));
      const auto seq_dist = graph::bfs(g, source);
      const auto par_dist = graph::bfs(par, g, source);
      EXPECT_EQ(seq_dist, par_dist);
      for (std::size_t v = 0; v < n; ++v) {
        const graph::vertex_t want = d[source][v] >= inf
                                         ? graph::invalid_vertex
                                         : static_cast<graph::vertex_t>(d[source][v]);
        ASSERT_EQ(seq_dist[v], want) << "source " << source << " target " << v;
      }
    } else {
      EXPECT_THROW((void)graph::bfs(g, 0), AtlasError);
    }

    // Components: edges are undirected for this purpose; label = min reachable id
    // in the undirected closure (Floyd-Warshall reachability).
    std::vector<std::vector<bool>> reach(n, std::vector<bool>(n, false));
    for (std::size_t i = 0; i < n; ++i) {
      reach[i][i] = true;
      for (std::size_t v : ref.adj[i])
        reach[i][v] = reach[v][i] = true;
    }
    for (std::size_t k = 0; k < n; ++k)
      for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j)
          if (reach[i][k] && reach[k][j])
            reach[i][j] = true;
    std::vector<graph::vertex_t> labels(n);
    for (std::size_t v = 0; v < n; ++v) {
      std::size_t m = v;
      for (std::size_t u = 0; u < n; ++u)
        if (reach[v][u])
          m = std::min(m, u);
      labels[v] = static_cast<graph::vertex_t>(m);
    }
    EXPECT_EQ(graph::connected_components(g), labels);
    EXPECT_EQ(graph::connected_components(par, g), labels);
    std::set<graph::vertex_t> distinct(labels.begin(), labels.end());
    EXPECT_EQ(graph::count_components(labels), distinct.size());

    // PageRank vs an independent dense power iteration (multi-edges count with
    // multiplicity, dangling mass is spread uniformly).
    const graph::PageRankOptions po{.damping = 0.85, .tolerance = 1e-14, .max_iterations = 5000};
    const auto pr = graph::pagerank(par, g, po);
    if (n == 0) {
      EXPECT_TRUE(pr.converged);
      EXPECT_TRUE(pr.ranks.empty());
    } else {
      std::vector<double> r(n, 1.0 / static_cast<double>(n)), nr(n);
      for (int it = 0; it < 600; ++it) {
        double dangling = 0.0;
        std::fill(nr.begin(), nr.end(), 0.0);
        for (std::size_t u = 0; u < n; ++u) {
          if (ref.adj[u].empty()) {
            dangling += r[u];
          } else {
            for (std::size_t v : ref.adj[u])
              nr[v] += r[u] / static_cast<double>(ref.adj[u].size());
          }
        }
        for (std::size_t v = 0; v < n; ++v)
          nr[v] =
              0.15 / static_cast<double>(n) + 0.85 * (nr[v] + dangling / static_cast<double>(n));
        r = nr;
      }
      ASSERT_EQ(pr.ranks.size(), n);
      double total = 0.0;
      for (std::size_t v = 0; v < n; ++v) {
        EXPECT_NEAR(pr.ranks[v], r[v], 1e-11) << "vertex " << v;
        total += pr.ranks[v];
      }
      EXPECT_NEAR(total, 1.0, 1e-12);
      EXPECT_EQ(graph::pagerank(runtime::seq, g, po).ranks, pr.ranks);  // deterministic
    }
  }
}

TEST(PropertyGraph, InvalidInputIsRejected) {
  const graph::EdgeList bad{3, {{0, 3}}};
  EXPECT_THROW(graph::CsrGraph::from_edge_list(bad), AtlasError);
  graph::AdjacencyListGraph a(2);
  EXPECT_THROW(a.add_edge(2, 0), AtlasError);
  const auto g = graph::CsrGraph::from_edge_list(graph::make_path(4));
  EXPECT_THROW((void)graph::bfs(g, 4), AtlasError);
  EXPECT_THROW((void)graph::pagerank(runtime::seq, g, {.damping = -0.1}), AtlasError);
  EXPECT_THROW((void)graph::pagerank(runtime::seq, g, {.tolerance = -1.0}), AtlasError);
  EXPECT_THROW((void)graph::make_erdos_renyi(0, 5, 1), AtlasError);
  EXPECT_THROW((void)graph::make_rmat(0, 4, 1), AtlasError);
  EXPECT_THROW((void)graph::make_rmat(32, 1, 1), AtlasError);
  EXPECT_THROW((void)graph::make_rmat(4, 4, 1, 0.9, 0.9, 0.9), AtlasError);
  EXPECT_EQ(graph::make_path(0).edges.size(), 0u);
  EXPECT_EQ(graph::make_cycle(2).edges.size(), 1u);
  EXPECT_EQ(graph::make_grid_2d(0, 5).num_vertices, 0u);
}

// ----------------------------------------------------------------- memory

TEST(PropertyMemory, FixedBlockPoolBehavesLikeItsModel) {
  ATLAS_PROPERTY(seed, property_cases(80)) {
    Rng rng(seed);
    const std::size_t block = 1 + rng.uniform_below(100);
    const std::size_t align = std::size_t{1} << rng.uniform_below(7);
    memory::FixedBlockPool pool({.block_size = block,
                                 .blocks_per_chunk = 1 + rng.uniform_below(20),
                                 .alignment = align,
                                 .thread_safe = rng.uniform_below(2) == 0});
    ASSERT_GE(pool.block_size(), block);
    std::vector<std::pair<unsigned char*, unsigned char>> live;  // pointer, fill pattern
    std::set<unsigned char*> seen;
    for (int step = 0; step < 400; ++step) {
      if (live.empty() || rng.uniform_below(100) < 55) {
        auto* p = static_cast<unsigned char*>(pool.allocate());
        ASSERT_TRUE(memory::is_aligned(p, std::max(align, alignof(void*))));
        ASSERT_TRUE(seen.insert(p).second || true);
        ASSERT_TRUE(pool.owns(p));
        const auto pattern = static_cast<unsigned char>(1 + rng.uniform_below(250));
        std::memset(p, pattern, block);
        for (const auto& [q, pat] : live) {
          ASSERT_NE(p, q) << "live block handed out twice";
          ASSERT_TRUE(p + pool.block_size() <= q || q + pool.block_size() <= p) << "overlap";
        }
        live.emplace_back(p, pattern);
      } else {
        const std::size_t i = rng.uniform_below(live.size());
        const auto [p, pat] = live[i];
        for (std::size_t b = 0; b < block; ++b)
          ASSERT_EQ(p[b], pat) << "block corrupted";
        pool.deallocate(p);
        live.erase(live.begin() + static_cast<std::ptrdiff_t>(i));
      }
      const auto s = pool.stats();
      ASSERT_EQ(s.in_use, live.size());
      ASSERT_EQ(s.allocations - s.deallocations, live.size());
    }
    for (const auto& [p, pat] : live) {
      for (std::size_t b = 0; b < block; ++b)
        ASSERT_EQ(p[b], pat);
      pool.deallocate(p);
    }
    EXPECT_EQ(pool.stats().in_use, 0u);
  }
}

TEST(PropertyMemory, ArenaAllocationsAreAlignedDisjointAndSurviveGrowth) {
  ATLAS_PROPERTY(seed, property_cases(80)) {
    Rng rng(seed);
    memory::Arena arena(64 + rng.uniform_below(512));
    for (int round = 0; round < 3; ++round) {  // reset() makes memory reusable
      std::vector<std::tuple<unsigned char*, std::size_t, unsigned char>> blocks;
      std::size_t requested = 0;
      for (int i = 0; i < 120; ++i) {
        const std::size_t size = 1 + rng.uniform_below(rng.uniform_below(8) == 0 ? 5000 : 200);
        const std::size_t align = std::size_t{1} << rng.uniform_below(8);
        auto* p = static_cast<unsigned char*>(arena.allocate(size, align));
        ASSERT_TRUE(memory::is_aligned(p, align));
        const auto pat = static_cast<unsigned char>(1 + rng.uniform_below(250));
        std::memset(p, pat, size);
        blocks.emplace_back(p, size, pat);
        requested += size;
      }
      EXPECT_GE(arena.bytes_used(), requested);
      EXPECT_GE(arena.bytes_reserved(), arena.bytes_used());
      auto sorted = blocks;
      std::sort(sorted.begin(), sorted.end());
      for (std::size_t i = 0; i + 1 < sorted.size(); ++i) {
        ASSERT_LE(std::get<0>(sorted[i]) + std::get<1>(sorted[i]), std::get<0>(sorted[i + 1]))
            << "overlapping arena blocks";
      }
      for (const auto& [p, size, pat] : blocks) {
        for (std::size_t b = 0; b < size; ++b)
          ASSERT_EQ(p[b], pat) << "block corrupted by a later allocation";
      }
      arena.reset();
      EXPECT_EQ(arena.bytes_used(), 0u);
    }
  }
}

TEST(PropertyMemory, BufferPoolBuffersNeverOverlapAndAccountingBalances) {
  ATLAS_PROPERTY(seed, property_cases(80)) {
    Rng rng(seed);
    memory::BufferPool pool(
        {.alignment = 64, .max_cached_buffer_bytes = 4096, .max_total_cached_bytes = 16384});
    std::vector<std::pair<memory::Buffer, unsigned char>> live;
    for (int step = 0; step < 300; ++step) {
      if (live.empty() || rng.uniform_below(100) < 55) {
        const std::size_t bytes = rng.uniform_below(10) == 0 ? 0 : 1 + rng.uniform_below(9000);
        memory::Buffer b = pool.acquire(bytes);
        ASSERT_GE(b.capacity(), b.size());
        ASSERT_EQ(b.size(), bytes);
        ASSERT_TRUE(memory::is_aligned(b.data(), 64));
        const auto pat = static_cast<unsigned char>(1 + rng.uniform_below(250));
        if (bytes > 0)
          std::memset(b.data(), pat, bytes);
        for (const auto& [other, p2] : live) {
          ASSERT_TRUE(b.data() + b.capacity() <= other.data() ||
                      other.data() + other.capacity() <= b.data())
              << "pool handed out overlapping buffers";
        }
        live.emplace_back(std::move(b), pat);
      } else {
        const std::size_t i = rng.uniform_below(live.size());
        const auto& [b, pat] = live[i];
        for (std::size_t k = 0; k < b.size(); ++k)
          ASSERT_EQ(static_cast<unsigned char>(b.data()[k]), pat) << "buffer corrupted";
        live.erase(live.begin() + static_cast<std::ptrdiff_t>(i));
      }
      const auto s = pool.stats();
      ASSERT_EQ(s.outstanding, live.size());
      ASSERT_LE(s.cached_bytes, 16384u);
    }
    live.clear();
    EXPECT_EQ(pool.stats().outstanding, 0u);
    pool.trim();
    EXPECT_EQ(pool.stats().cached_bytes, 0u);
  }
}

TEST(PropertyMemory, AllocatorsRejectInvalidArguments) {
  EXPECT_THROW((void)memory::aligned_allocate(16, 0), AtlasError);
  EXPECT_THROW((void)memory::aligned_allocate(16, 48), AtlasError);
  EXPECT_THROW((void)memory::aligned_allocate(huge, 64), std::bad_alloc);
  EXPECT_THROW((void)memory::aligned_allocate(huge - 32, 64), std::bad_alloc);
  EXPECT_THROW(memory::FixedBlockPool({.block_size = 0}), AtlasError);
  EXPECT_THROW(memory::FixedBlockPool({.blocks_per_chunk = 0}), AtlasError);
  EXPECT_THROW(memory::FixedBlockPool({.alignment = 3}), AtlasError);
  memory::Arena arena;
  EXPECT_THROW((void)arena.allocate(8, 3), AtlasError);
  EXPECT_THROW(memory::BufferPool({.alignment = 100}), AtlasError);
  EXPECT_THROW(memory::BufferPool({.max_cached_buffer_bytes = huge}), AtlasError);
  EXPECT_THROW(memory::TrackingResource(nullptr), AtlasError);
  memory::aligned_deallocate(nullptr);  // must be a no-op
  memory::FixedBlockPool ok({});
  ok.deallocate(nullptr);
  memory::AlignedAllocator<double> alloc;
  EXPECT_THROW((void)alloc.allocate(huge / 4), std::bad_array_new_length);
}
