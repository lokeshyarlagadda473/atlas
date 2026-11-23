// poisson_cg: solve the 2-D Poisson equation -Δu = 1 on a 128x128 grid with
// Conjugate Gradient, with and without Jacobi preconditioning, and GMRES.

#include <iostream>

#include "atlas/atlas.hpp"

using namespace atlas;
using namespace atlas::compute;

int main() {
  runtime::ThreadPool pool;
  const ExecutionPolicy par(pool);

  const std::size_t nx = 128, ny = 128;
  const CsrMatrix a = poisson_2d(nx, ny);
  const Vector b(a.rows(), 1.0);
  std::cout << "matrix: " << a.rows() << " x " << a.cols() << ", nnz = " << a.nnz() << '\n';

  auto print = [](const char* name, const SolverReport& r) {
    std::cout << name << ": " << to_string(r.status) << " after " << r.iterations
              << " iterations, relative residual " << r.relative_residual() << '\n';
  };

  Vector x(a.rows(), 0.0);
  const auto cg = conjugate_gradient(par, CsrOperator(a), b, x, {.relative_tolerance = 1e-10});
  print("CG          ", cg);

  // The Poisson diagonal is constant, so Jacobi only rescales: expect the
  // same iteration count. It helps on matrices with varying diagonals.
  Vector xj(a.rows(), 0.0);
  const JacobiPreconditioner jacobi(a);
  const auto pcg =
      conjugate_gradient(par, CsrOperator(a), b, xj, {.relative_tolerance = 1e-10}, &jacobi);
  print("Jacobi-PCG  ", pcg);

  Vector xg(a.rows(), 0.0);
  const auto gm = gmres(par, CsrOperator(a), b, xg,
                        {.relative_tolerance = 1e-10, .max_iterations = 5000, .restart = 50});
  print("GMRES(50)   ", gm);

  // Solution at the grid centre (maximum of u for this problem).
  std::cout << "u(center) = " << x[(ny / 2) * nx + nx / 2] << '\n';
  return cg.converged() && pcg.converged() && gm.converged() ? 0 : 1;
}
