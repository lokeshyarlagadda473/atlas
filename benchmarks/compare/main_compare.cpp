// atlas-compare: runs the Atlas-versus-external-library comparison workloads.
// Usage is the same as atlas-bench, plus:
//   --blas-lib PATH   CBLAS shared library to use for the GEMM comparison
//                     (or set ATLAS_BLAS_LIBRARY); without it the BLAS
//                     comparison is reported as "not performed".

#include <string>
#include <vector>

#include "compare.hpp"

int main(int argc, char** argv) {
  std::vector<char*> args;
  args.push_back(argv[0]);
  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    if (a == "--blas-lib" && i + 1 < argc) {
      atlasbench::compare::blas_library_hint() = argv[++i];
    } else {
      args.push_back(argv[i]);
    }
  }
  return atlasbench::cli_main(static_cast<int>(args.size()), args.data(),
                              &atlasbench::compare::register_compare_benchmarks);
}
