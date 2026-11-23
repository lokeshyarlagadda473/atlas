// dense_gemm: blocked parallel matrix multiplication validated against the
// reference triple loop.

#include <iostream>

#include "atlas/atlas.hpp"

using namespace atlas;
using namespace atlas::compute;

int main() {
  runtime::ThreadPool pool;
  const std::size_t n = 384;
  const Matrix a = random_dense(n, n, 1);
  const Matrix b = random_dense(n, n, 2);
  Matrix c(n, n), reference(n, n);

  Stopwatch t_ref;
  gemm_reference(a, b, reference);
  const double ref_s = t_ref.elapsed_seconds();

  Stopwatch t_par;
  gemm(ExecutionPolicy(pool), a, b, c);
  const double par_s = t_par.elapsed_seconds();

  const double err = max_abs_diff(c, reference);
  const double gflop = 2.0 * static_cast<double>(n * n * n) * 1e-9;
  std::cout << "n = " << n << ", max |C - C_ref| = " << err << '\n';
  std::cout << "reference: " << gflop / ref_s << " GFLOP/s (single run)\n";
  std::cout << "atlas gemm: " << gflop / par_s << " GFLOP/s on " << pool.num_workers()
            << " workers (single run)\n";
  return err < 1e-10 ? 0 : 1;
}
