#include "atlas/compute/sparse.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>

#include "atlas/core/error.hpp"

namespace atlas::compute {

void CooMatrix::add(std::size_t row, std::size_t col, double value) {
  require(row < rows_ && col < cols_, ErrorCode::out_of_range,
          "CooMatrix::add: (" + std::to_string(row) + ", " + std::to_string(col) + ") outside " +
              std::to_string(rows_) + "x" + std::to_string(cols_));
  entries_.push_back({row, col, value});
}

namespace {

/// Shared compression routine: groups entries by `major` index (rows for
/// CSR, columns for CSC), sorts each group by `minor`, sums duplicates.
template <class Major, class Minor>
void compress(std::size_t n_major, std::span<const Triplet> entries, Major major, Minor minor,
              std::vector<std::size_t>& ptr, std::vector<std::size_t>& idx,
              std::vector<double>& val) {
  std::vector<std::size_t> count(n_major + 1, 0);
  for (const Triplet& t : entries) {
    ++count[major(t) + 1];
  }
  std::partial_sum(count.begin(), count.end(), count.begin());
  std::vector<std::size_t> tmp_idx(entries.size());
  std::vector<double> tmp_val(entries.size());
  std::vector<std::size_t> cursor(count.begin(), count.end() - 1);
  for (const Triplet& t : entries) {
    const std::size_t pos = cursor[major(t)]++;
    tmp_idx[pos] = minor(t);
    tmp_val[pos] = t.value;
  }
  ptr.assign(n_major + 1, 0);
  idx.clear();
  val.clear();
  idx.reserve(entries.size());
  val.reserve(entries.size());
  std::vector<std::size_t> order;
  for (std::size_t r = 0; r < n_major; ++r) {
    const std::size_t b = count[r];
    const std::size_t e = count[r + 1];
    order.resize(e - b);
    std::iota(order.begin(), order.end(), b);
    std::stable_sort(order.begin(), order.end(),
                     [&](std::size_t x, std::size_t y) { return tmp_idx[x] < tmp_idx[y]; });
    for (const std::size_t k : order) {
      if (idx.size() > ptr[r] && idx.back() == tmp_idx[k]) {
        val.back() += tmp_val[k];
      } else {
        idx.push_back(tmp_idx[k]);
        val.push_back(tmp_val[k]);
      }
    }
    ptr[r + 1] = idx.size();
  }
}

}  // namespace

CsrMatrix::CsrMatrix(std::size_t rows, std::size_t cols, std::vector<std::size_t> row_ptr,
                     std::vector<std::size_t> col_idx, std::vector<double> values)
    : rows_(rows),
      cols_(cols),
      row_ptr_(std::move(row_ptr)),
      col_idx_(std::move(col_idx)),
      values_(std::move(values)) {
  require(row_ptr_.size() == rows_ + 1, ErrorCode::invalid_argument,
          "CsrMatrix: row_ptr must have rows+1 entries");
  require(row_ptr_.front() == 0 && row_ptr_.back() == col_idx_.size(), ErrorCode::invalid_argument,
          "CsrMatrix: row_ptr must start at 0 and end at nnz");
  require(col_idx_.size() == values_.size(), ErrorCode::invalid_argument,
          "CsrMatrix: col_idx and values differ in length");
  for (std::size_t i = 0; i < rows_; ++i) {
    require(row_ptr_[i] <= row_ptr_[i + 1], ErrorCode::invalid_argument,
            "CsrMatrix: row_ptr is not monotone");
  }
  for (const std::size_t c : col_idx_) {
    require(c < cols_, ErrorCode::invalid_argument, "CsrMatrix: column index out of range");
  }
}

CsrMatrix CsrMatrix::from_coo(const CooMatrix& coo) {
  CsrMatrix m;
  m.rows_ = coo.rows();
  m.cols_ = coo.cols();
  compress(
      coo.rows(), coo.entries(), [](const Triplet& t) { return t.row; },
      [](const Triplet& t) { return t.col; }, m.row_ptr_, m.col_idx_, m.values_);
  return m;
}

CsrMatrix CsrMatrix::from_dense(const Matrix& dense, double drop_tolerance) {
  CooMatrix coo(dense.rows(), dense.cols());
  for (std::size_t i = 0; i < dense.rows(); ++i) {
    for (std::size_t j = 0; j < dense.cols(); ++j) {
      if (std::abs(dense(i, j)) > drop_tolerance) {
        coo.add(i, j, dense(i, j));
      }
    }
  }
  return from_coo(coo);
}

Matrix CsrMatrix::to_dense() const {
  Matrix d(rows_, cols_);
  for (std::size_t i = 0; i < rows_; ++i) {
    for (std::size_t k = row_ptr_[i]; k < row_ptr_[i + 1]; ++k) {
      d(i, col_idx_[k]) += values_[k];
    }
  }
  return d;
}

CsrMatrix CsrMatrix::transpose() const {
  CsrMatrix t;
  t.rows_ = cols_;
  t.cols_ = rows_;
  t.row_ptr_.assign(cols_ + 1, 0);
  for (const std::size_t c : col_idx_) {
    ++t.row_ptr_[c + 1];
  }
  std::partial_sum(t.row_ptr_.begin(), t.row_ptr_.end(), t.row_ptr_.begin());
  t.col_idx_.resize(nnz());
  t.values_.resize(nnz());
  std::vector<std::size_t> cursor(t.row_ptr_.begin(), t.row_ptr_.end() - 1);
  // Rows are visited in increasing order, so each transposed row is sorted.
  for (std::size_t i = 0; i < rows_; ++i) {
    for (std::size_t k = row_ptr_[i]; k < row_ptr_[i + 1]; ++k) {
      const std::size_t pos = cursor[col_idx_[k]]++;
      t.col_idx_[pos] = i;
      t.values_[pos] = values_[k];
    }
  }
  return t;
}

std::vector<double> CsrMatrix::diagonal() const {
  std::vector<double> d(std::min(rows_, cols_), 0.0);
  for (std::size_t i = 0; i < d.size(); ++i) {
    for (std::size_t k = row_ptr_[i]; k < row_ptr_[i + 1]; ++k) {
      if (col_idx_[k] == i) {
        d[i] += values_[k];
      }
    }
  }
  return d;
}

bool CsrMatrix::is_symmetric(double tol) const {
  if (rows_ != cols_) {
    return false;
  }
  const CsrMatrix t = transpose();
  // Both are sorted with duplicates summed only if built via from_coo; compare densely per row.
  if (t.row_ptr_ != row_ptr_ || t.col_idx_ != col_idx_) {
    return false;
  }
  for (std::size_t k = 0; k < values_.size(); ++k) {
    if (std::abs(values_[k] - t.values_[k]) > tol) {
      return false;
    }
  }
  return true;
}

CscMatrix CscMatrix::from_coo(const CooMatrix& coo) {
  CscMatrix m;
  m.rows_ = coo.rows();
  m.cols_ = coo.cols();
  compress(
      coo.cols(), coo.entries(), [](const Triplet& t) { return t.col; },
      [](const Triplet& t) { return t.row; }, m.col_ptr_, m.row_idx_, m.values_);
  return m;
}

CscMatrix CscMatrix::from_csr(const CsrMatrix& csr) {
  // The CSC arrays of A are exactly the CSR arrays of A^T.
  const CsrMatrix t = csr.transpose();
  CscMatrix m;
  m.rows_ = csr.rows();
  m.cols_ = csr.cols();
  m.col_ptr_.assign(t.row_ptr().begin(), t.row_ptr().end());
  m.row_idx_.assign(t.col_idx().begin(), t.col_idx().end());
  m.values_.assign(t.values().begin(), t.values().end());
  return m;
}

Matrix CscMatrix::to_dense() const {
  Matrix d(rows_, cols_);
  for (std::size_t j = 0; j < cols_; ++j) {
    for (std::size_t k = col_ptr_[j]; k < col_ptr_[j + 1]; ++k) {
      d(row_idx_[k], j) += values_[k];
    }
  }
  return d;
}

void spmv(const ExecutionPolicy& policy, const CsrMatrix& a, std::span<const double> x,
          std::span<double> y, double alpha, double beta) {
  require(x.size() == a.cols() && y.size() == a.rows(), ErrorCode::dimension_mismatch,
          "spmv: shapes do not match");
  const std::size_t* rp = a.row_ptr().data();
  const std::size_t* ci = a.col_idx().data();
  const double* v = a.values().data();
  // At least 512 rows per task; typical sparse rows are short.
  runtime::parallel_for_range(with_min_grain(policy, 512), 0, a.rows(),
                              [&](std::size_t b, std::size_t e) {
                                for (std::size_t i = b; i < e; ++i) {
                                  double acc = 0.0;
                                  for (std::size_t k = rp[i]; k < rp[i + 1]; ++k) {
                                    acc += v[k] * x[ci[k]];
                                  }
                                  y[i] = alpha * acc + (beta == 0.0 ? 0.0 : beta * y[i]);
                                }
                              });
}

void spmv(const CscMatrix& a, std::span<const double> x, std::span<double> y, double alpha,
          double beta) {
  require(x.size() == a.cols() && y.size() == a.rows(), ErrorCode::dimension_mismatch,
          "spmv: shapes do not match");
  for (double& yi : y) {
    yi = beta == 0.0 ? 0.0 : beta * yi;
  }
  const auto cp = a.col_ptr();
  const auto ri = a.row_idx();
  const auto v = a.values();
  for (std::size_t j = 0; j < a.cols(); ++j) {
    const double xj = alpha * x[j];
    for (std::size_t k = cp[j]; k < cp[j + 1]; ++k) {
      y[ri[k]] += v[k] * xj;
    }
  }
}

}  // namespace atlas::compute
