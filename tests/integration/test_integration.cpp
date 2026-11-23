// Integration tests: modules working together.

#include <atomic>
#include <numeric>
#include <sstream>

#include <gtest/gtest.h>

#include "atlas/atlas.hpp"

using namespace atlas;

TEST(Integration, RuntimeWithMemoryPoolsAcrossTasks) {
  runtime::ThreadPool pool({.num_threads = 4});
  memory::FixedBlockPool blocks({.block_size = sizeof(double) * 8});
  memory::BufferPool buffers;
  std::atomic<long> checksum{0};
  runtime::parallel_for(pool, 0, 2000, [&](std::size_t i) {
    auto* p = static_cast<double*>(blocks.allocate());
    for (int k = 0; k < 8; ++k)
      p[k] = static_cast<double>(i);
    memory::Buffer scratch = buffers.acquire(256 + (i % 7) * 64);
    auto view = scratch.as<double>();
    view[0] = p[7];
    checksum.fetch_add(static_cast<long>(view[0]));
    blocks.deallocate(p);
  });
  EXPECT_EQ(checksum.load(), 1999L * 2000L / 2L);
  EXPECT_EQ(blocks.stats().in_use, 0u);
  EXPECT_EQ(buffers.stats().outstanding, 0u);
  EXPECT_GT(buffers.stats().hits, 0u);
}

TEST(Integration, SolverInsideTaskGraphPipeline) {
  // generate -> solve -> verify, expressed as a task graph.
  runtime::ThreadPool pool({.num_threads = 4});
  const runtime::ExecutionPolicy par(pool);
  compute::CsrMatrix a;
  compute::Vector b, x;
  compute::SolverReport report;
  double residual = -1.0;
  runtime::TaskGraph g;
  const auto gen_a = g.add_task([&] { a = compute::poisson_2d(40, 40); }, "matrix");
  const auto gen_b = g.add_task([&] { b = compute::random_vector(1600, 3); }, "rhs");
  const auto solve = g.add_task(
      [&] {
        x.assign(b.size(), 0.0);
        // Nested parallelism: the solver's loops run on the same pool.
        report = compute::conjugate_gradient(par, compute::CsrOperator(a), b, x);
      },
      "solve");
  const auto verify = g.add_task(
      [&] { residual = compute::residual_norm(par, compute::CsrOperator(a), b, x); }, "verify");
  g.add_dependency(gen_a, solve);
  g.add_dependency(gen_b, solve);
  g.add_dependency(solve, verify);
  const auto run = g.run(pool);
  EXPECT_EQ(run.nodes_executed, 4u);
  EXPECT_TRUE(report.converged());
  EXPECT_LE(residual, 1e-8 * compute::norm2(runtime::seq, b) * 1.0001);
}

TEST(Integration, GraphAlgorithmsShareOnePool) {
  runtime::ThreadPool pool({.num_threads = 4, .enable_timing = true});
  const runtime::ExecutionPolicy par(pool, {.schedule = runtime::Schedule::dynamic});
  const auto g = graph::CsrGraph::from_edge_list(graph::make_rmat(13, 8, 5), {.symmetrize = true});
  const auto dist = graph::bfs(par, g, 0);
  const auto labels = graph::connected_components(par, g);
  const auto pr = graph::pagerank(par, g);
  // Every vertex reached by BFS from 0 is in 0's component, and vice versa.
  for (graph::vertex_t v = 0; v < g.num_vertices(); ++v) {
    EXPECT_EQ(dist[v] != graph::invalid_vertex, labels[v] == labels[0]);
  }
  EXPECT_TRUE(pr.converged);
  const auto stats = pool.stats();
  EXPECT_GT(stats.tasks_executed, 0u);
  ASSERT_TRUE(stats.utilization().has_value());
}

TEST(Integration, ProfilingAroundComputeProducesStructuredOutput) {
  runtime::ThreadPool pool({.num_threads = 2});
  profiling::Profiler profiler;
  profiler.set_metadata("matrix", "poisson_2d(30,30)");
  const auto a = compute::poisson_2d(30, 30);
  compute::Vector b(900, 1.0), x(900, 0.0);
  {
    profiling::ScopedRegion region(&profiler, "cg");
    (void)compute::conjugate_gradient(runtime::ExecutionPolicy(pool), compute::CsrOperator(a), b,
                                      x);
  }
  std::ostringstream out;
  JsonWriter w(out);
  w.begin_object();
  w.key("runtime");
  profiling::write_json(w, pool.stats());
  w.key("memory");
  profiling::write_json(w, profiling::process_memory_usage());
  w.end_object();
  EXPECT_TRUE(w.complete());
  EXPECT_EQ(profiler.summary().at(0).name, "cg");
}
