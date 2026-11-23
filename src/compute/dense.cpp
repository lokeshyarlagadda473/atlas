#include "atlas/compute/dense.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

#include "atlas/core/error.hpp"

namespace atlas::compute {

namespace {

/// rows * cols, rejecting products that overflow or exceed what a vector of
/// doubles can hold, so that every failure is an AtlasError(invalid_argument)
/// raised before any allocation is attempted.
std::size_t checked_element_count(std::size_t rows, std::size_t cols) {
  std::size_t count = 0;
  require(checked_mul(rows, cols, count), ErrorCode::invalid_argument,
          "Matrix: dimensions overflow");
  require(count <=
              static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()) / sizeof(double),
          ErrorCode::invalid_argument, "Matrix: dimensions too large");
  return count;
}

}  // namespace

Matrix::Matrix(std::size_t rows, std::size_t cols, double value)
    : rows_(rows), cols_(cols), data_(checked_element_count(rows, cols), value) {}

Matrix Matrix::from_rows(std::initializer_list<std::initializer_list<double>> rows) {
  const std::size_t r = rows.size();
  const std::size_t c = r == 0 ? 0 : rows.begin()->size();
  Matrix m(r, c);
  std::size_t i = 0;
  for (const auto& row : rows) {
    require(row.size() == c, ErrorCode::invalid_argument, "Matrix::from_rows: ragged rows");
    std::size_t j = 0;
    for (const double v : row) {
      m(i, j++) = v;
    }
    ++i;
  }
  return m;
}

Matrix Matrix::identity(std::size_t n) {
  Matrix m(n, n);
  for (std::size_t i = 0; i < n; ++i) {
    m(i, i) = 1.0;
  }
  return m;
}

double Matrix::at(std::size_t i, std::size_t j) const {
  require(i < rows_ && j < cols_, ErrorCode::out_of_range, "Matrix::at: index out of range");
  return (*this)(i, j);
}

bool Matrix::operator==(const Matrix& other) const {
  return rows_ == other.rows_ && cols_ == other.cols_ &&
         std::equal(data_.begin(), data_.end(), other.data_.begin());
}

void gemv(const ExecutionPolicy& policy, const Matrix& a, std::span<const double> x,
          std::span<double> y, double alpha, double beta) {
  require(x.size() == a.cols() && y.size() == a.rows(), ErrorCode::dimension_mismatch,
          "gemv: shapes do not match");
  runtime::parallel_for_range(policy, 0, a.rows(), [&](std::size_t b, std::size_t e) {
    for (std::size_t i = b; i < e; ++i) {
      const double* row = a.data() + i * a.cols();
      double acc = 0.0;
      for (std::size_t j = 0; j < a.cols(); ++j) {
        acc += row[j] * x[j];
      }
      y[i] = alpha * acc + (beta == 0.0 ? 0.0 : beta * y[i]);
    }
  });
}

void gemm_reference(const Matrix& a, const Matrix& b, Matrix& c, double alpha, double beta) {
  require(a.cols() == b.rows() && c.rows() == a.rows() && c.cols() == b.cols(),
          ErrorCode::dimension_mismatch, "gemm_reference: shapes do not match");
  for (std::size_t i = 0; i < a.rows(); ++i) {
    for (std::size_t j = 0; j < b.cols(); ++j) {
      double acc = 0.0;
      for (std::size_t k = 0; k < a.cols(); ++k) {
        acc += a(i, k) * b(k, j);
      }
      c(i, j) = alpha * acc + (beta == 0.0 ? 0.0 : beta * c(i, j));
    }
  }
}

void gemm(const ExecutionPolicy& policy, const Matrix& a, const Matrix& b, Matrix& c, double alpha,
          double beta) {
  require(a.cols() == b.rows() && c.rows() == a.rows() && c.cols() == b.cols(),
          ErrorCode::dimension_mismatch, "gemm: shapes do not match");
  require(&c != &a && &c != &b, ErrorCode::invalid_argument, "gemm: C must not alias A or B");
  const std::size_t m = a.rows();
  const std::size_t n = b.cols();
  const std::size_t k = a.cols();
  // Block sizes chosen so that a KC x NC panel of B (256*256*8 = 512 KiB)
  // roughly fits a typical L2 cache, and MC rows of C are a task unit.
  constexpr std::size_t mc = 32;
  constexpr std::size_t kc = 256;
  constexpr std::size_t nc = 256;
  const std::size_t row_blocks = ceil_div(m, mc);

  runtime::parallel_for(policy, 0, row_blocks, [&](std::size_t block) {
    const std::size_t i0 = block * mc;
    const std::size_t i1 = std::min(i0 + mc, m);
    // Scale (or clear) this block of C first.
    for (std::size_t i = i0; i < i1; ++i) {
      double* crow = c.data() + i * n;
      for (std::size_t j = 0; j < n; ++j) {
        crow[j] = beta == 0.0 ? 0.0 : beta * crow[j];
      }
    }
    for (std::size_t j0 = 0; j0 < n; j0 += nc) {
      const std::size_t j1 = std::min(j0 + nc, n);
      for (std::size_t k0 = 0; k0 < k; k0 += kc) {
        const std::size_t k1 = std::min(k0 + kc, k);
        for (std::size_t i = i0; i < i1; ++i) {
          double* crow = c.data() + i * n;
          const double* arow = a.data() + i * k;
          for (std::size_t p = k0; p < k1; ++p) {
            const double aip = alpha * arow[p];
            const double* brow = b.data() + p * n;
            // Unit-stride inner loop over j: vectorizable by the compiler.
            for (std::size_t j = j0; j < j1; ++j) {
              crow[j] += aip * brow[j];
            }
          }
        }
      }
    }
  });
}

Matrix transpose(const Matrix& a) {
  Matrix t(a.cols(), a.rows());
  for (std::size_t i = 0; i < a.rows(); ++i) {
    for (std::size_t j = 0; j < a.cols(); ++j) {
      t(j, i) = a(i, j);
    }
  }
  return t;
}

double max_abs_diff(const Matrix& a, const Matrix& b) {
  require(a.rows() == b.rows() && a.cols() == b.cols(), ErrorCode::dimension_mismatch,
          "max_abs_diff: shapes differ");
  double diff = 0.0;
  for (std::size_t i = 0; i < a.size(); ++i) {
    diff = std::max(diff, std::abs(a.data()[i] - b.data()[i]));
  }
  return diff;
}

std::vector<double> solve_dense(Matrix a, std::span<const double> b) {
  const std::size_t n = a.rows();
  require(a.cols() == n, ErrorCode::invalid_argument, "solve_dense: matrix is not square");
  require(b.size() == n, ErrorCode::dimension_mismatch, "solve_dense: rhs length mismatch");
  std::vector<double> x(b.begin(), b.end());
  double scale = 0.0;
  for (std::size_t i = 0; i < a.size(); ++i) {
    scale = std::max(scale, std::abs(a.data()[i]));
  }
  const double tiny = scale * static_cast<double>(n) * std::numeric_limits<double>::epsilon();
  for (std::size_t col = 0; col < n; ++col) {
    std::size_t pivot = col;
    for (std::size_t r = col + 1; r < n; ++r) {
      if (std::abs(a(r, col)) > std::abs(a(pivot, col))) {
        pivot = r;
      }
    }
    require(std::abs(a(pivot, col)) > tiny, ErrorCode::invalid_argument,
            "solve_dense: matrix is singular to working precision");
    if (pivot != col) {
      for (std::size_t j = 0; j < n; ++j) {
        std::swap(a(pivot, j), a(col, j));
      }
      std::swap(x[pivot], x[col]);
    }
    for (std::size_t r = col + 1; r < n; ++r) {
      const double factor = a(r, col) / a(col, col);
      a(r, col) = 0.0;
      for (std::size_t j = col + 1; j < n; ++j) {
        a(r, j) -= factor * a(col, j);
      }
      x[r] -= factor * x[col];
    }
  }
  for (std::size_t i = n; i-- > 0;) {
    double acc = x[i];
    for (std::size_t j = i + 1; j < n; ++j) {
      acc -= a(i, j) * x[j];
    }
    x[i] = acc / a(i, i);
  }
  return x;
}

}  // namespace atlas::compute
