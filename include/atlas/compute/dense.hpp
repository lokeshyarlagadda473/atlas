#pragma once

/// @file dense.hpp
/// Row-major dense matrices and level-2/3 operations.
///
/// These are straightforward, cache-blocked implementations intended to be
/// correct, readable, and reasonably efficient. They are not a substitute
/// for a tuned BLAS (OpenBLAS, MKL, BLIS), which will typically be much
/// faster for large GEMM; no comparison has been made in Atlas v0.1.

#include <cstddef>
#include <initializer_list>
#include <span>
#include <vector>

#include "atlas/compute/vector_ops.hpp"

namespace atlas::compute {

/// Row-major matrix of doubles with cache-line aligned storage.
class Matrix {
 public:
  Matrix() = default;
  Matrix(std::size_t rows, std::size_t cols, double value = 0.0);

  /// Builds a matrix from nested initializer lists; rows must be equal length.
  static Matrix from_rows(std::initializer_list<std::initializer_list<double>> rows);
  static Matrix identity(std::size_t n);

  [[nodiscard]] std::size_t rows() const noexcept { return rows_; }
  [[nodiscard]] std::size_t cols() const noexcept { return cols_; }
  [[nodiscard]] std::size_t size() const noexcept { return data_.size(); }

  /// Unchecked element access.
  double& operator()(std::size_t i, std::size_t j) noexcept { return data_[i * cols_ + j]; }
  double operator()(std::size_t i, std::size_t j) const noexcept { return data_[i * cols_ + j]; }
  /// Bounds-checked element access (throws AtlasError(out_of_range)).
  [[nodiscard]] double at(std::size_t i, std::size_t j) const;

  [[nodiscard]] double* data() noexcept { return data_.data(); }
  [[nodiscard]] const double* data() const noexcept { return data_.data(); }
  [[nodiscard]] std::span<double> row(std::size_t i) noexcept {
    return {data_.data() + i * cols_, cols_};
  }
  [[nodiscard]] std::span<const double> row(std::size_t i) const noexcept {
    return {data_.data() + i * cols_, cols_};
  }
  [[nodiscard]] std::span<double> values() noexcept { return {data_.data(), data_.size()}; }
  [[nodiscard]] std::span<const double> values() const noexcept {
    return {data_.data(), data_.size()};
  }

  bool operator==(const Matrix& other) const;

 private:
  std::size_t rows_ = 0;
  std::size_t cols_ = 0;
  Vector data_;
};

/// y = alpha*A*x + beta*y. Parallel over rows.          O(rows*cols)
void gemv(const ExecutionPolicy& policy, const Matrix& a, std::span<const double> x,
          std::span<double> y, double alpha = 1.0, double beta = 0.0);

/// C = alpha*A*B + beta*C. Cache-blocked; parallel over blocks of rows of C.
/// C must already have shape rows(A) x cols(B).          O(m*n*k)
void gemm(const ExecutionPolicy& policy, const Matrix& a, const Matrix& b, Matrix& c,
          double alpha = 1.0, double beta = 0.0);

/// Reference triple-loop GEMM used to validate gemm(). Sequential.
void gemm_reference(const Matrix& a, const Matrix& b, Matrix& c, double alpha = 1.0,
                    double beta = 0.0);

[[nodiscard]] Matrix transpose(const Matrix& a);

/// max_ij |A(i,j) - B(i,j)|; throws on shape mismatch.
[[nodiscard]] double max_abs_diff(const Matrix& a, const Matrix& b);

/// Solves A x = b by LU factorization with partial pivoting (sequential).
/// Throws AtlasError(invalid_argument) if A is not square or is singular to
/// working precision.                                    O(n^3)
[[nodiscard]] std::vector<double> solve_dense(Matrix a, std::span<const double> b);

}  // namespace atlas::compute
