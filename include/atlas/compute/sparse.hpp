#pragma once

/// @file sparse.hpp
/// Sparse matrix formats (COO, CSR, CSC) and sparse matrix-vector products.
///
/// Conventions: indices are 0-based; CSR/CSC built from COO have entries
/// sorted by column (CSR) / row (CSC) within each row/column, with duplicate
/// coordinates summed. Explicit zeros are kept.

#include <cstddef>
#include <span>
#include <vector>

#include "atlas/compute/dense.hpp"
#include "atlas/compute/vector_ops.hpp"

namespace atlas::compute {

struct Triplet {
  std::size_t row;
  std::size_t col;
  double value;
};

/// Coordinate-format builder. Duplicates are allowed and summed on conversion.
class CooMatrix {
 public:
  CooMatrix() = default;
  CooMatrix(std::size_t rows, std::size_t cols) : rows_(rows), cols_(cols) {}

  /// Appends an entry. Throws AtlasError(out_of_range) for bad coordinates.
  void add(std::size_t row, std::size_t col, double value);
  void reserve(std::size_t nnz) { entries_.reserve(nnz); }

  [[nodiscard]] std::size_t rows() const noexcept { return rows_; }
  [[nodiscard]] std::size_t cols() const noexcept { return cols_; }
  [[nodiscard]] std::size_t nnz() const noexcept { return entries_.size(); }
  [[nodiscard]] std::span<const Triplet> entries() const noexcept { return entries_; }

 private:
  std::size_t rows_ = 0;
  std::size_t cols_ = 0;
  std::vector<Triplet> entries_;
};

/// Compressed sparse row matrix.
class CsrMatrix {
 public:
  CsrMatrix() = default;
  /// Takes ownership of raw CSR arrays and validates them (monotone row_ptr,
  /// row_ptr.size() == rows+1, column indices < cols). Throws
  /// AtlasError(invalid_argument) on malformed input.
  CsrMatrix(std::size_t rows, std::size_t cols, std::vector<std::size_t> row_ptr,
            std::vector<std::size_t> col_idx, std::vector<double> values);

  /// O(nnz log(max row length)).
  static CsrMatrix from_coo(const CooMatrix& coo);
  static CsrMatrix from_dense(const Matrix& dense, double drop_tolerance = 0.0);

  [[nodiscard]] std::size_t rows() const noexcept { return rows_; }
  [[nodiscard]] std::size_t cols() const noexcept { return cols_; }
  [[nodiscard]] std::size_t nnz() const noexcept { return values_.size(); }
  [[nodiscard]] std::span<const std::size_t> row_ptr() const noexcept { return row_ptr_; }
  [[nodiscard]] std::span<const std::size_t> col_idx() const noexcept { return col_idx_; }
  [[nodiscard]] std::span<const double> values() const noexcept { return values_; }
  [[nodiscard]] std::span<double> values() noexcept { return values_; }

  [[nodiscard]] Matrix to_dense() const;
  [[nodiscard]] CsrMatrix transpose() const;
  /// Diagonal entries (0 where absent). Length min(rows, cols).
  [[nodiscard]] std::vector<double> diagonal() const;
  /// True if A == A^T within absolute tolerance `tol`. Assumes sorted,
  /// duplicate-free column indices (as produced by from_coo/from_dense);
  /// matrices built from unsorted raw arrays may be reported asymmetric.
  [[nodiscard]] bool is_symmetric(double tol = 0.0) const;

 private:
  std::size_t rows_ = 0;
  std::size_t cols_ = 0;
  std::vector<std::size_t> row_ptr_{0};
  std::vector<std::size_t> col_idx_;
  std::vector<double> values_;
};

/// Compressed sparse column matrix.
class CscMatrix {
 public:
  CscMatrix() = default;
  static CscMatrix from_coo(const CooMatrix& coo);
  static CscMatrix from_csr(const CsrMatrix& csr);

  [[nodiscard]] std::size_t rows() const noexcept { return rows_; }
  [[nodiscard]] std::size_t cols() const noexcept { return cols_; }
  [[nodiscard]] std::size_t nnz() const noexcept { return values_.size(); }
  [[nodiscard]] std::span<const std::size_t> col_ptr() const noexcept { return col_ptr_; }
  [[nodiscard]] std::span<const std::size_t> row_idx() const noexcept { return row_idx_; }
  [[nodiscard]] std::span<const double> values() const noexcept { return values_; }

  [[nodiscard]] Matrix to_dense() const;

 private:
  std::size_t rows_ = 0;
  std::size_t cols_ = 0;
  std::vector<std::size_t> col_ptr_{0};
  std::vector<std::size_t> row_idx_;
  std::vector<double> values_;
};

/// y = alpha*A*x + beta*y for CSR A. Parallel over rows; each y[i] is
/// computed by one thread in a fixed order, so results are deterministic.
/// O(nnz + rows)
void spmv(const ExecutionPolicy& policy, const CsrMatrix& a, std::span<const double> x,
          std::span<double> y, double alpha = 1.0, double beta = 0.0);

/// y = alpha*A*x + beta*y for CSC A. Sequential (column scatter); a parallel
/// CSC product needs atomics or privatization and is future work.
void spmv(const CscMatrix& a, std::span<const double> x, std::span<double> y, double alpha = 1.0,
          double beta = 0.0);

}  // namespace atlas::compute
