#include "repro_sweep.hpp"

#include <algorithm>
#include <atlas/atlas.hpp>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <stdexcept>
#include <thread>
#include <utility>

#if defined(_OPENMP)
#include <omp.h>
#endif
#if defined(ATLAS_HAVE_TBB)
#include <oneapi/tbb.h>
#endif

namespace atlasrepro {
namespace {

using atlas::runtime::ExecutionPolicy;
using atlas::runtime::ThreadPool;
using atlas::runtime::ThreadPoolOptions;

// Fixed, so that they never depend on the thread count.
constexpr int kOmpDynamicChunk = 4096;
constexpr std::size_t kTbbDeterministicGrain = 4096;

/// Uniform value in [0,1) from a 64-bit linear congruential generator.
double next_unit(std::uint64_t& s) {
  s = s * 6364136223846793005ULL + 1442695040888963407ULL;
  return static_cast<double>(s >> 11) * 0x1.0p-53;
}

// ---------------------------------------------------------------- data sets

struct DataSet {
  std::string name;
  Vec x, y;
};

DataSet make_uniform_positive(std::size_t n) {
  DataSet d{"uniform_positive", Vec(n), Vec(n)};
  std::uint64_t s = 101;
  for (std::size_t i = 0; i < n; ++i) {
    d.x[i] = next_unit(s);
    d.y[i] = next_unit(s);
  }
  return d;
}

DataSet make_uniform_signed(std::size_t n) {
  DataSet d{"uniform_signed", Vec(n), Vec(n)};
  std::uint64_t s = 202;
  for (std::size_t i = 0; i < n; ++i) {
    d.x[i] = 2.0 * next_unit(s) - 1.0;
    d.y[i] = 2.0 * next_unit(s) - 1.0;
  }
  return d;
}

/// Large values that cancel exactly in pairs (in the sum and in the dot
/// product), plus one small positive value in five, in shuffled order. The
/// exact result is tiny compared with the terms.
DataSet make_cancellation(std::size_t n) {
  DataSet d{"cancellation", Vec(n), Vec(n)};
  std::uint64_t s = 303;
  const std::size_t pairs = n * 2 / 5;
  for (std::size_t i = 0; i < pairs; ++i) {
    const double v = std::pow(10.0, 8.0 * next_unit(s));
    const double w = 0.5 + next_unit(s);
    d.x[2 * i] = v;
    d.x[2 * i + 1] = -v;
    d.y[2 * i] = d.y[2 * i + 1] = w;
  }
  for (std::size_t i = 2 * pairs; i < n; ++i) {
    d.x[i] = 1e-6 * next_unit(s);
    d.y[i] = 0.5 + next_unit(s);
  }
  for (std::size_t i = n; i > 1; --i) {
    const auto j = static_cast<std::size_t>(next_unit(s) * static_cast<double>(i));
    std::swap(d.x[i - 1], d.x[j]);
    std::swap(d.y[i - 1], d.y[j]);
  }
  return d;
}

/// Control: every partial result is an exactly representable integer, so no
/// rounding happens and any order must give the same bits.
DataSet make_small_integers(std::size_t n) {
  DataSet d{"small_integers", Vec(n), Vec(n)};
  std::uint64_t s = 404;
  for (std::size_t i = 0; i < n; ++i) {
    d.x[i] = std::floor(2001.0 * next_unit(s)) - 1000.0;
    d.y[i] = std::floor(2001.0 * next_unit(s)) - 1000.0;
  }
  return d;
}

std::vector<DataSet> make_data_sets(std::size_t n) {
  std::vector<DataSet> v;
  v.push_back(make_uniform_positive(n));
  v.push_back(make_uniform_signed(n));
  v.push_back({"wide_range", make_wide_range(n, 42), make_wide_range(n, 7)});
  v.push_back(make_cancellation(n));
  v.push_back(make_small_integers(n));
  return v;
}

// ---------------------------------------------------------------- participation

std::atomic<int> g_epoch{0};
std::atomic<int> g_seen{0};

void mark_thread() {
  thread_local int last = 0;
  const int now = g_epoch.load(std::memory_order_relaxed);
  if (last != now) {
    last = now;
    g_seen.fetch_add(1, std::memory_order_relaxed);
  }
}

/// Largest number of threads seen working on one reduction in `tries` tries.
int threads_seen(const Kernel& k, const Vec& x, std::size_t threads, int tries) {
  int best = 0;
  for (int i = 0; i < tries; ++i) {
    g_seen = 0;
    ++g_epoch;
    k.probe(x, threads, mark_thread);
    best = std::max(best, g_seen.load());
  }
  return best;
}

// ---------------------------------------------------------------- kernels

template <class Body>
double atlas_reduce(std::size_t n, std::size_t threads, const Body& body) {
  ThreadPool pool(ThreadPoolOptions{.num_threads = threads});
  return atlas::runtime::parallel_reduce(ExecutionPolicy(pool), 0, n, 0.0, body,
                                         [](double a, double b) { return a + b; });
}

Kernel atlas_kernel() {
  return {"Atlas",
          "parallel_reduce",
          "default partitions",
          [](const Vec& x, std::size_t t) {
            return atlas_reduce(x.size(), t, [&](std::size_t b, std::size_t e, double acc) {
              for (std::size_t i = b; i < e; ++i)
                acc += x[i];
              return acc;
            });
          },
          [](const Vec& x, const Vec& y, std::size_t t) {
            ThreadPool pool(ThreadPoolOptions{.num_threads = t});
            return atlas::compute::dot(ExecutionPolicy(pool), x, y);
          },
          [](const Vec& x, std::size_t t, void (*mark)()) {
            atlas_reduce(x.size(), t, [&](std::size_t b, std::size_t e, double acc) {
              for (std::size_t i = b; i < e; ++i) {
                mark();
                acc += x[i];
              }
              return acc;
            });
          }};
}

#if defined(_OPENMP)
// schedule(runtime) would hide the schedule from the reader, so each one is
// written out.
Kernel omp_static_kernel() {
  return {"OpenMP",
          "reduction(+)",
          "static",
          [](const Vec& x, std::size_t t) {
            double s = 0.0;
            const auto len = static_cast<long long>(x.size());
#pragma omp parallel for reduction(+ : s) schedule(static) num_threads(static_cast<int>(t))
            for (long long i = 0; i < len; ++i)
              s += x[static_cast<std::size_t>(i)];
            return s;
          },
          [](const Vec& x, const Vec& y, std::size_t t) {
            double s = 0.0;
            const auto len = static_cast<long long>(x.size());
#pragma omp parallel for reduction(+ : s) schedule(static) num_threads(static_cast<int>(t))
            for (long long i = 0; i < len; ++i)
              s += x[static_cast<std::size_t>(i)] * y[static_cast<std::size_t>(i)];
            return s;
          },
          [](const Vec& x, std::size_t t, void (*mark)()) {
            const auto len = static_cast<long long>(x.size());
#pragma omp parallel for schedule(static) num_threads(static_cast<int>(t))
            for (long long i = 0; i < len; ++i)
              mark();
          }};
}

Kernel omp_dynamic_kernel() {
  return {"OpenMP",
          "reduction(+)",
          "dynamic chunk=" + std::to_string(kOmpDynamicChunk),
          [](const Vec& x, std::size_t t) {
            double s = 0.0;
            const auto len = static_cast<long long>(x.size());
#pragma omp parallel for reduction(+ : s) schedule(dynamic, kOmpDynamicChunk) \
    num_threads(static_cast<int>(t))
            for (long long i = 0; i < len; ++i)
              s += x[static_cast<std::size_t>(i)];
            return s;
          },
          [](const Vec& x, const Vec& y, std::size_t t) {
            double s = 0.0;
            const auto len = static_cast<long long>(x.size());
#pragma omp parallel for reduction(+ : s) schedule(dynamic, kOmpDynamicChunk) \
    num_threads(static_cast<int>(t))
            for (long long i = 0; i < len; ++i)
              s += x[static_cast<std::size_t>(i)] * y[static_cast<std::size_t>(i)];
            return s;
          },
          [](const Vec& x, std::size_t t, void (*mark)()) {
            const auto len = static_cast<long long>(x.size());
#pragma omp parallel for schedule(dynamic, kOmpDynamicChunk) num_threads(static_cast<int>(t))
            for (long long i = 0; i < len; ++i)
              mark();
          }};
}
#endif

#if defined(ATLAS_HAVE_TBB)
using Range = tbb::blocked_range<std::size_t>;

template <bool Deterministic, class Term>
double tbb_reduce(std::size_t n, std::size_t threads, const Term& term) {
  const tbb::global_control limit(tbb::global_control::max_allowed_parallelism, threads);
  const auto body = [&](const Range& r, double acc) {
    for (std::size_t i = r.begin(); i < r.end(); ++i)
      acc += term(i);
    return acc;
  };
  if constexpr (Deterministic)
    return tbb::parallel_deterministic_reduce(Range(0, n, kTbbDeterministicGrain), 0.0, body,
                                              std::plus<>());
  else
    return tbb::parallel_reduce(Range(0, n), 0.0, body, std::plus<>());
}

template <bool Deterministic>
Kernel tbb_kernel() {
  return {"oneTBB",
          Deterministic ? "parallel_deterministic_reduce" : "parallel_reduce",
          Deterministic ? "simple_partitioner grain=" + std::to_string(kTbbDeterministicGrain)
                        : "auto_partitioner",
          [](const Vec& x, std::size_t t) {
            return tbb_reduce<Deterministic>(x.size(), t, [&](std::size_t i) { return x[i]; });
          },
          [](const Vec& x, const Vec& y, std::size_t t) {
            return tbb_reduce<Deterministic>(x.size(), t,
                                             [&](std::size_t i) { return x[i] * y[i]; });
          },
          [](const Vec& x, std::size_t t, void (*mark)()) {
            tbb_reduce<Deterministic>(x.size(), t, [&](std::size_t i) {
              mark();
              return x[i];
            });
          }};
}
#endif

Kernel serial_kernel() {
  return {"serial",
          "plain loop",
          "left to right",
          [](const Vec& x, std::size_t) {
            double s = 0.0;
            for (double v : x)
              s += v;
            return s;
          },
          [](const Vec& x, const Vec& y, std::size_t) {
            double s = 0.0;
            for (std::size_t i = 0; i < x.size(); ++i)
              s += x[i] * y[i];
            return s;
          },
          {},
          false};
}

// ---------------------------------------------------------------- output

std::ofstream open_out(const std::filesystem::path& p, std::ios::openmode mode = std::ios::out) {
  std::ofstream f(p, mode);
  if (!f)
    throw std::runtime_error("cannot write " + p.string());
  return f;
}

void write_vector(const std::filesystem::path& p, const Vec& v) {
  auto f = open_out(p, std::ios::binary);
  f.write(reinterpret_cast<const char*>(v.data()),
          static_cast<std::streamsize>(v.size() * sizeof(double)));
}

std::string compiler_name() {
#if defined(__clang__)
  return "Clang " __clang_version__;
#elif defined(__GNUC__)
  return "GCC " __VERSION__;
#elif defined(_MSC_VER)
  return "MSVC " + std::to_string(_MSC_FULL_VER);
#else
  return "unknown";
#endif
}

}  // namespace

Vec make_wide_range(std::size_t n, std::uint64_t seed) {
  Vec v(n);
  std::uint64_t s = seed;
  for (auto& x : v) {
    const double u = next_unit(s);
    const double e = next_unit(s) * 16.0 - 8.0;
    x = (u - 0.5) * std::pow(10.0, e);
  }
  return v;
}

std::vector<Kernel> sum_dot_kernels(std::vector<Skipped>& skipped) {
  std::vector<Kernel> k;
  k.push_back(serial_kernel());
  k.push_back(atlas_kernel());
#if defined(_OPENMP)
  k.push_back(omp_static_kernel());
  k.push_back(omp_dynamic_kernel());
#else
  skipped.push_back({"OpenMP", "compiler without OpenMP"});
#endif
#if defined(ATLAS_HAVE_TBB)
  k.push_back(tbb_kernel<false>());
  k.push_back(tbb_kernel<true>());
#else
  skipped.push_back({"oneTBB", "oneTBB not found when the build was configured"});
#endif
  return k;
}

int run_sweep(const std::string& out_dir, const std::vector<std::size_t>& sizes,
              const std::vector<std::size_t>& threads, int runs) {
  const std::filesystem::path out(out_dir);
  std::filesystem::create_directories(out);
  std::vector<Skipped> skipped;
  const auto kernels = sum_dot_kernels(skipped);
#if defined(_OPENMP)
  omp_set_dynamic(0);  // use exactly the requested number of threads
#endif

  auto csv = open_out(out / "runs.csv");
  csv << "library,method,schedule,operation,n,data_set,threads,repetition,result\n";
  std::string participation;
  bool atlas_varied = false;
  for (const std::size_t n : sizes) {
    for (const DataSet& d : make_data_sets(n)) {
      const std::string stem = d.name + "_" + std::to_string(n);
      write_vector(out / (stem + ".x.f64"), d.x);
      write_vector(out / (stem + ".y.f64"), d.y);
      std::set<std::uint64_t> atlas_sum, atlas_dot;
      // Repetitions are the outer loop, so runs of one configuration are
      // spread over time instead of back to back.
      for (int rep = 0; rep < runs; ++rep) {
        for (const std::size_t t : threads) {
          for (const Kernel& k : kernels) {
            if (!k.parallel && t != threads.front())
              continue;  // the serial loop has no thread count
            const std::size_t used = k.parallel ? t : 1;
            for (const bool is_dot : {false, true}) {
              const double r = is_dot ? k.dot(d.x, d.y, used) : k.sum(d.x, used);
              char buf[64];
              std::snprintf(buf, sizeof buf, "%a", r);
              csv << k.library << ',' << k.method << ',' << k.schedule << ','
                  << (is_dot ? "dot" : "sum") << ',' << n << ',' << d.name << ',' << used << ','
                  << rep << ',' << buf << '\n';
              if (k.library == "Atlas")
                (is_dot ? atlas_dot : atlas_sum).insert(std::bit_cast<std::uint64_t>(r));
            }
          }
        }
      }
      atlas_varied = atlas_varied || atlas_sum.size() > 1 || atlas_dot.size() > 1;
    }
    // Did the requested threads really work? Counted separately, so that the
    // measured loops stay plain.
    const Vec x(n, 1.0);
    for (const Kernel& k : kernels) {
      if (!k.parallel)
        continue;
      participation += participation.empty() ? "" : ",\n";
      participation += "    {\"library\": \"" + k.library + "\", \"method\": \"" + k.method +
                       "\", \"schedule\": \"" + k.schedule + "\", \"n\": " + std::to_string(n) +
                       ", \"max_threads_seen\": {";
      for (std::size_t i = 0; i < threads.size(); ++i)
        participation += (i ? ", \"" : "\"") + std::to_string(threads[i]) +
                         "\": " + std::to_string(threads_seen(k, x, threads[i], 10));
      participation += "}}";
    }
  }
  csv.close();
  if (!csv)
    throw std::runtime_error("writing runs.csv failed");

  auto j = open_out(out / "build.json");
  j << "{\n  \"atlas_version\": \"" << ATLAS_VERSION_STRING << "\",\n  \"compiler\": \""
    << compiler_name() << "\",\n  \"hardware_threads\": " << std::thread::hardware_concurrency()
    << ",\n";
#if defined(_OPENMP)
  j << "  \"openmp_macro\": " << _OPENMP << ",\n";
#endif
#if defined(ATLAS_HAVE_TBB)
  j << "  \"onetbb_version\": \"" << TBB_VERSION_MAJOR << '.' << TBB_VERSION_MINOR << '.'
    << TBB_VERSION_PATCH
    << "\",\n  \"onetbb_runtime_interface\": " << TBB_runtime_interface_version() << ",\n";
#endif
  j << "  \"skipped\": [";
  for (std::size_t i = 0; i < skipped.size(); ++i)
    j << (i ? ", " : "") << "{\"library\": \"" << skipped[i].library << "\", \"reason\": \""
      << skipped[i].reason << "\"}";
  j << "],\n  \"participation\": [\n" << participation << "\n  ]\n}\n";

  if (atlas_varied) {
    std::fprintf(stderr, "FAIL: an Atlas result is not reproducible\n");
    return 1;
  }
  return 0;
}

}  // namespace atlasrepro
