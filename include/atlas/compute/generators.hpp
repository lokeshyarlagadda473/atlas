#pragma once

/// @file generators.hpp
/// Deterministic generators for test and benchmark matrices.

#include <cstddef>
#include <cstdint>

#include "atlas/compute/dense.hpp"
#include "atlas/compute/sparse.hpp"

namespace atlas::compute {

/// 1-D Poisson matrix tridiag(-1, 2, -1) of order n. SPD.
[[nodiscard]] CsrMatrix poisson_1d(std::size_t n);

/// 2-D Poisson (5-point Laplacian) on an nx-by-ny grid with Dirichlet
/// boundaries: order nx*ny, diagonal 4, off-diagonals -1. SPD.
[[nodiscard]] CsrMatrix poisson_2d(std::size_t nx, std::size_t ny);

/// 1-D convection-diffusion with upwinding: tridiag(-1 - p, 2 + p, -1), p >= 0.
/// Nonsymmetric for p > 0; nonsingular (irreducibly diagonally dominant).
[[nodiscard]] CsrMatrix convection_diffusion_1d(std::size_t n, double peclet);

/// Random sparse matrix with approximately `nnz_per_row` off-diagonal
/// entries per row in [-1, 1). If `diagonally_dominant`, the diagonal is set
/// to 1 + sum of |off-diagonals| in the row (and the matrix is symmetrized
/// when `symmetric`), which makes a symmetric result SPD.
[[nodiscard]] CsrMatrix random_sparse(std::size_t n, std::size_t nnz_per_row, std::uint64_t seed,
                                      bool symmetric = false, bool diagonally_dominant = true);

/// Dense matrix with entries uniform in [-1, 1).
[[nodiscard]] Matrix random_dense(std::size_t rows, std::size_t cols, std::uint64_t seed);

/// Vector with entries uniform in [-1, 1).
[[nodiscard]] Vector random_vector(std::size_t n, std::uint64_t seed);

}  // namespace atlas::compute
