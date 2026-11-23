// profiled_pipeline: instrument a workload with the Atlas profiler and write
// a Chrome trace (open atlas_trace.json in https://ui.perfetto.dev) plus a
// JSON summary including runtime statistics.

#include <fstream>
#include <iostream>

#include "atlas/atlas.hpp"

using namespace atlas;

int main() {
  runtime::ThreadPool pool({.num_threads = 4, .enable_timing = true});
  profiling::Profiler profiler;
  profiler.set_metadata("workload", "poisson_2d(64,64) CG + rmat(12) pagerank");

  {
    profiling::ScopedRegion total(&profiler, "pipeline");
    compute::CsrMatrix a;
    {
      profiling::ScopedRegion r(&profiler, "build_matrix");
      a = compute::poisson_2d(64, 64);
    }
    compute::Vector b(a.rows(), 1.0), x(a.rows(), 0.0);
    {
      profiling::ScopedRegion r(&profiler, "cg_solve");
      (void)compute::conjugate_gradient(runtime::ExecutionPolicy(pool), compute::CsrOperator(a), b,
                                        x);
    }
    {
      profiling::ScopedRegion r(&profiler, "pagerank");
      const auto g = graph::CsrGraph::from_edge_list(graph::make_rmat(12, 8, 3));
      (void)graph::pagerank(runtime::ExecutionPolicy(pool), g);
    }
    // Per-task regions recorded from worker threads.
    runtime::parallel_for(pool, 0, 32,
                          [&](std::size_t) { profiling::ScopedRegion r(&profiler, "small_task"); });
  }
  pool.wait_idle();

  std::ofstream trace("atlas_trace.json");
  profiler.write_chrome_trace(trace);

  JsonWriter w(std::cout);
  w.begin_object();
  w.key("regions").begin_array();
  for (const auto& s : profiler.summary()) {
    w.begin_object()
        .field("name", s.name)
        .field("count", s.count)
        .field("total_ns", s.total_ns)
        .end_object();
  }
  w.end_array();
  w.key("runtime");
  profiling::write_json(w, pool.stats());
  w.key("process_memory");
  profiling::write_json(w, profiling::process_memory_usage());
  w.end_object();
  std::cout << "\nwrote atlas_trace.json\n";
  return trace.good() ? 0 : 1;
}
