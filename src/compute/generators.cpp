#include "atlas/compute/generators.hpp"

#include <cmath>

#include "atlas/core/error.hpp"
#include "atlas/core/random.hpp"

namespace atlas::compute {

CsrMatrix poisson_1d(std::size_t n) {
  require(n > 0, ErrorCode::invalid_argument, "poisson_1d: n must be positive");
  CooMatrix coo(n, n);
  coo.reserve(3 * n);
  for (std::size_t i = 0; i < n; ++i) {
    if (i > 0)
      coo.add(i, i - 1, -1.0);
    coo.add(i, i, 2.0);
    if (i + 1 < n)
      coo.add(i, i + 1, -1.0);
  }
  return CsrMatrix::from_coo(coo);
}

CsrMatrix poisson_2d(std::size_t nx, std::size_t ny) {
  require(nx > 0 && ny > 0, ErrorCode::invalid_argument, "poisson_2d: grid must be non-empty");
  const std::size_t n = nx * ny;
  CooMatrix coo(n, n);
  coo.reserve(5 * n);
  for (std::size_t y = 0; y < ny; ++y) {
    for (std::size_t x = 0; x < nx; ++x) {
      const std::size_t i = y * nx + x;
      if (y > 0)
        coo.add(i, i - nx, -1.0);
      if (x > 0)
        coo.add(i, i - 1, -1.0);
      coo.add(i, i, 4.0);
      if (x + 1 < nx)
        coo.add(i, i + 1, -1.0);
      if (y + 1 < ny)
        coo.add(i, i + nx, -1.0);
    }
  }
  return CsrMatrix::from_coo(coo);
}

CsrMatrix convection_diffusion_1d(std::size_t n, double peclet) {
  require(n > 0, ErrorCode::invalid_argument, "convection_diffusion_1d: n must be positive");
  require(peclet >= 0.0, ErrorCode::invalid_argument, "convection_diffusion_1d: peclet < 0");
  CooMatrix coo(n, n);
  for (std::size_t i = 0; i < n; ++i) {
    if (i > 0)
      coo.add(i, i - 1, -1.0 - peclet);
    coo.add(i, i, 2.0 + peclet);
    if (i + 1 < n)
      coo.add(i, i + 1, -1.0);
  }
  return CsrMatrix::from_coo(coo);
}

CsrMatrix random_sparse(std::size_t n, std::size_t nnz_per_row, std::uint64_t seed, bool symmetric,
                        bool diagonally_dominant) {
  require(n > 0, ErrorCode::invalid_argument, "random_sparse: n must be positive");
  Rng rng(seed);
  CooMatrix coo(n, n);
  coo.reserve(n * (nnz_per_row * (symmetric ? 2 : 1) + 1));
  std::vector<double> row_abs(n, 0.0);
  for (std::size_t i = 0; i < n; ++i) {
    for (std::size_t k = 0; k < nnz_per_row; ++k) {
      const auto j = static_cast<std::size_t>(rng.uniform_below(n));
      if (j == i) {
        continue;
      }
      const double v = 2.0 * rng.uniform_double() - 1.0;
      coo.add(i, j, v);
      row_abs[i] += std::abs(v);
      if (symmetric) {
        coo.add(j, i, v);
        row_abs[j] += std::abs(v);
      }
    }
  }
  for (std::size_t i = 0; i < n; ++i) {
    coo.add(i, i, diagonally_dominant ? 1.0 + row_abs[i] : 2.0 * rng.uniform_double() - 1.0);
  }
  return CsrMatrix::from_coo(coo);
}

Matrix random_dense(std::size_t rows, std::size_t cols, std::uint64_t seed) {
  Rng rng(seed);
  Matrix m(rows, cols);
  for (std::size_t i = 0; i < m.size(); ++i) {
    m.data()[i] = 2.0 * rng.uniform_double() - 1.0;
  }
  return m;
}

Vector random_vector(std::size_t n, std::uint64_t seed) {
  Rng rng(seed);
  Vector v(n);
  for (double& x : v) {
    x = 2.0 * rng.uniform_double() - 1.0;
  }
  return v;
}

}  // namespace atlas::compute
