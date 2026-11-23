#include <cstdlib>
#include <string>

#include "compare.hpp"

namespace atlasbench::compare {

void add_impl(Registry& registry, ImplSpec s) {
  Spec spec;
  spec.name = "compare." + s.workload + "." + s.impl;
  spec.group = "compare";
  spec.description = s.description;
  spec.methodology = s.methodology;
  spec.baseline = "compare." + s.workload + ".atlas";
  spec.limitations = s.limitations;
  spec.parallel = s.parallel;
  spec.run_inside_pool = s.run_inside_pool;
  spec.manages_threads = s.external && s.parallel;
  spec.sizes = std::move(s.sizes);
  spec.variants = std::move(s.variants);
  spec.make = std::move(s.make);
  registry.add(std::move(spec));
}

std::string& blas_library_hint() {
  static std::string hint;
  return hint;
}

namespace {

/// Records environment variables that change how the external runtimes
/// schedule or bind threads, so a result can be interpreted later.
void record_runtime_environment() {
  for (const char* name : {"OMP_NUM_THREADS", "OMP_PROC_BIND", "OMP_PLACES", "OMP_WAIT_POLICY",
                           "OMP_SCHEDULE", "OMP_DYNAMIC", "GOMP_SPINCOUNT", "GOMP_CPU_AFFINITY",
                           "KMP_AFFINITY", "KMP_BLOCKTIME", "TBB_VERSION", "OPENBLAS_NUM_THREADS",
                           "OPENBLAS_CORETYPE", "OMP_THREAD_LIMIT", "MKL_NUM_THREADS"}) {
#if defined(_MSC_VER)
    char* raw = nullptr;
    std::size_t len = 0;
    if (_dupenv_s(&raw, &len, name) == 0 && raw != nullptr) {
      set_metadata(std::string("env.") + name, raw);
      std::free(raw);
    }
#else
    if (const char* raw = std::getenv(name)) {  // NOLINT(concurrency-mt-unsafe)
      set_metadata(std::string("env.") + name, raw);
    }
#endif
  }
}

}  // namespace

void register_compare_benchmarks(Registry& registry) {
  record_runtime_environment();
  register_atlas_side(registry);
  register_openmp(registry);
  register_tbb(registry);
  register_eigen(registry);
  register_blas(registry);

  // Workloads for which no comparison exists. Listed so that their absence is
  // visible in every report, not silently implied to be "equal".
  report_unavailable("graph algorithms (BFS, connected components, PageRank)",
                     "not compared: no external graph library is included in this suite");
  report_unavailable("task graphs",
                     "not compared: oneTBB's flow graph is a different programming "
                     "model; no equivalent workload was implemented");
  report_unavailable("memory allocators",
                     "not compared: no external allocator (jemalloc, "
                     "tbb::scalable_allocator, ...) is included");
  report_unavailable("GMRES / Jacobi preconditioning",
                     "not compared: Eigen's equivalents differ "
                     "in restart and orthogonalization details");
}

}  // namespace atlasbench::compare
