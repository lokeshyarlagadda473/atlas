// matrix_market_solve: read a Matrix Market (.mtx) file and solve Ax = b
// with b set to all ones, using Conjugate Gradient.
//
// Usage:
//   matrix_market_solve [file.mtx]
//
// With no arguments, the example writes a small symmetric positive
// definite matrix to a temporary file and reads it back, so it can run
// in CI without a download.

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "atlas/atlas.hpp"

using namespace atlas;
using namespace atlas::compute;

namespace {

std::filesystem::path write_demo_matrix() {
  const auto path = std::filesystem::temp_directory_path() /
                    "atlas_matrix_market_demo.mtx";
  std::ofstream out(path);
  out << "%%MatrixMarket matrix coordinate real symmetric\n";
  out << "% 4x4 tridiagonal matrix with 2 on the diagonal and -1 beside it.\n";
  out << "4 4 7\n";
  out << "1 1 2.0\n";
  out << "2 1 -1.0\n";
  out << "2 2 2.0\n";
  out << "3 2 -1.0\n";
  out << "3 3 2.0\n";
  out << "4 3 -1.0\n";
  out << "4 4 2.0\n";
  return path;
}

}  // namespace

int main(int argc, char* argv[]) {
  if (argc > 2) {
    std::cerr << "usage: matrix_market_solve [file.mtx]\n";
    return 1;
  }

  const std::filesystem::path path =
      argc == 2 ? std::filesystem::path(argv[1]) : write_demo_matrix();

  auto loaded = read_matrix_market(path);
  if (!loaded) {
    std::cerr << "error: could not read Matrix Market file '" << path.string()
              << "': " << loaded.error().message << '\n';
    return 1;
  }

  const CsrMatrix a = CsrMatrix::from_coo(*loaded);
  if (a.rows() != a.cols()) {
    std::cerr << "error: matrix must be square to solve Ax = b, got "
              << a.rows() << " x " << a.cols() << '\n';
    return 1;
  }

  runtime::ThreadPool pool;
  const ExecutionPolicy par(pool);
  const Vector b(a.rows(), 1.0);
  Vector x(a.rows(), 0.0);

  std::cout << "matrix: " << a.rows() << " x " << a.cols()
            << ", nnz = " << a.nnz() << '\n';

  const auto report = conjugate_gradient(
      par, CsrOperator(a), b, x, {.relative_tolerance = 1e-10});
  std::cout << "CG " << to_string(report.status) << " after "
            << report.iterations << " iterations, relative residual "
            << report.relative_residual() << '\n';

  return report.converged() ? 0 : 1;
}
