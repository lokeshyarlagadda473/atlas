// BLAS comparison for GEMM, through a CBLAS shared library loaded at run
// time (no link-time dependency). Any library exporting cblas_dgemm works;
// ILP64 builds and the scipy-openblas symbol prefix used by Python wheels are
// detected automatically. Tested with OpenBLAS.

#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

#include "compare.hpp"
#include "problems.hpp"

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace atlasbench::compare {
namespace {

using Dgemm32 = void (*)(int, int, int, int, int, int, double, const double*, int, const double*,
                         int, double, double*, int);
using Dgemm64 = void (*)(int, int, int, std::int64_t, std::int64_t, std::int64_t, double,
                         const double*, std::int64_t, const double*, std::int64_t, double, double*,
                         std::int64_t);
using SetThreads = void (*)(int);
using GetConfig = const char* (*)();

constexpr int row_major = 101;
constexpr int no_trans = 111;

class BlasLibrary {
 public:
  BlasLibrary() = default;
  BlasLibrary(const BlasLibrary&) = delete;
  BlasLibrary& operator=(const BlasLibrary&) = delete;

  /// Tries `path` (or a list of common names if empty). Returns an empty
  /// string on success, otherwise the reason it failed.
  std::string load(const std::string& path) {
    std::vector<std::string> candidates;
    if (!path.empty()) {
      candidates.push_back(path);
    } else {
#if defined(_WIN32)
      candidates = {"libopenblas.dll", "openblas.dll"};
#elif defined(__APPLE__)
      candidates = {"libopenblas.dylib", "/opt/homebrew/opt/openblas/lib/libopenblas.dylib",
                    "/usr/local/opt/openblas/lib/libopenblas.dylib"};
#else
      candidates = {"libopenblas.so.0", "libopenblas.so", "libcblas.so.3", "libblas.so.3"};
#endif
    }
    std::string last_error = "no candidate library found";
    for (const auto& c : candidates) {
      handle_ = open(c);
      if (handle_ == nullptr) {
        last_error = "could not load '" + c + "'";
        continue;
      }
      if (resolve()) {
        library_name_ =
            c.substr(c.find_last_of("/\\") == std::string::npos ? 0 : c.find_last_of("/\\") + 1);
        return {};
      }
      last_error =
          "'" + c +
          "' does not export cblas_dgemm (tried plain, 64_-suffixed and scipy_-prefixed names)";
      handle_ = nullptr;
    }
    return last_error;
  }

  void gemm(std::int64_t n, const double* a, const double* b, double* c) const {
    if (dgemm64_ != nullptr) {
      dgemm64_(row_major, no_trans, no_trans, n, n, n, 1.0, a, n, b, n, 0.0, c, n);
    } else {
      const int m = static_cast<int>(n);
      dgemm32_(row_major, no_trans, no_trans, m, m, m, 1.0, a, m, b, m, 0.0, c, m);
    }
  }

  [[nodiscard]] bool can_set_threads() const { return set_threads_ != nullptr; }
  void set_threads(int p) const {
    if (set_threads_ != nullptr)
      set_threads_(p);
  }
  [[nodiscard]] std::string config() const {
    return get_config_ != nullptr ? get_config_() : "(not reported)";
  }
  [[nodiscard]] const std::string& name() const { return library_name_; }
  [[nodiscard]] bool ilp64() const { return dgemm64_ != nullptr; }

 private:
  static void* open(const std::string& path) {
#if defined(_WIN32)
    return reinterpret_cast<void*>(
        LoadLibraryExA(path.c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH));
#else
    return dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
#endif
  }
  [[nodiscard]] void* symbol(const char* name) const {
#if defined(_WIN32)
    return reinterpret_cast<void*>(GetProcAddress(static_cast<HMODULE>(handle_), name));
#else
    return dlsym(handle_, name);
#endif
  }

  bool resolve() {
    // (name prefix, 64-bit integer suffix)
    const struct {
      const char* prefix;
      const char* suffix;
    } flavours[] = {{"", ""}, {"", "64_"}, {"scipy_", ""}, {"scipy_", "64_"}};
    for (const auto& f : flavours) {
      const std::string sfx = f.suffix;
      void* gemm = symbol((std::string(f.prefix) + "cblas_dgemm" + sfx).c_str());
      if (gemm == nullptr)
        continue;
      if (sfx.empty()) {
        dgemm32_ = reinterpret_cast<Dgemm32>(gemm);
      } else {
        dgemm64_ = reinterpret_cast<Dgemm64>(gemm);
      }
      for (const char* t : {"openblas_set_num_threads", "goto_set_num_threads"}) {
        if (void* s = symbol((std::string(f.prefix) + t + sfx).c_str())) {
          set_threads_ = reinterpret_cast<SetThreads>(s);
          break;
        }
      }
      if (void* g = symbol((std::string(f.prefix) + "openblas_get_config" + sfx).c_str())) {
        get_config_ = reinterpret_cast<GetConfig>(g);
      }
      return true;
    }
    return false;
  }

  void* handle_ = nullptr;
  Dgemm32 dgemm32_ = nullptr;
  Dgemm64 dgemm64_ = nullptr;
  SetThreads set_threads_ = nullptr;
  GetConfig get_config_ = nullptr;
  std::string library_name_;
};

}  // namespace

void register_blas(Registry& registry) {
  std::string path = blas_library_hint();
  if (path.empty()) {
#if defined(_MSC_VER)
    char* raw = nullptr;
    std::size_t len = 0;
    if (_dupenv_s(&raw, &len, "ATLAS_BLAS_LIBRARY") == 0 && raw != nullptr) {
      path = raw;
      std::free(raw);
    }
#else
    if (const char* raw = std::getenv("ATLAS_BLAS_LIBRARY"))
      path = raw;  // NOLINT(concurrency-mt-unsafe)
#endif
  }
  // Intentionally leaked: the library stays loaded for the life of the process,
  // so function pointers captured by benchmark cases never dangle.
  auto* lib = new BlasLibrary();
  const std::string error = lib->load(path);
  if (!error.empty()) {
    report_unavailable("BLAS (dgemm)", error +
                                           "; pass --blas-lib <path> or set ATLAS_BLAS_LIBRARY "
                                           "(any library exporting cblas_dgemm, e.g. OpenBLAS)");
    delete lib;
    return;
  }
  set_metadata("blas.library", lib->name());  // file name only: no local paths in results
  set_metadata("blas.config", lib->config());
  set_metadata("blas.ilp64", lib->ilp64() ? "yes" : "no");
  set_metadata("blas.thread_control", lib->can_set_threads() ? "yes (openblas_set_num_threads)"
                                                             : "no (library default thread count)");

  ImplSpec s;
  s.workload = "gemm";
  s.impl = "blas";
  s.description = "cblas_dgemm from the loaded BLAS library (" + lib->name() + ")";
  s.methodology =
      "Row-major C = A * B through the library's CBLAS interface; same buffers and check as "
      "the other gemm implementations. Threads are set with the library's own setter.";
  s.limitations =
      "Which kernel runs (e.g. SkylakeX vs Haswell) is chosen by the library at run time; "
      "see libraries.blas.config. A vendor BLAS is expected to be far faster than any "
      "simple C++ loop nest.";
  s.sizes = gemm_sizes;
  s.external = true;
  s.parallel = lib->can_set_threads();
  s.make = [lib](const Instance& in) {
    auto p = std::make_shared<GemmProblem>();
    const int threads = static_cast<int>(in.threads);
    return std::make_unique<FnCase>([p, n = in.n] { p->setup(n); },
                                    [p, lib, threads] {
                                      if (threads > 0)
                                        lib->set_threads(threads);
                                      lib->gemm(static_cast<std::int64_t>(p->n), p->a.data(),
                                                p->b.data(), p->c.data());
                                    },
                                    [p] { return p->verify(); }, 0.0, "flop");
  };
  add_impl(registry, s);
}

}  // namespace atlasbench::compare
