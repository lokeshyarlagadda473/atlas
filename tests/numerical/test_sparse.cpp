#include <sstream>

#include <gtest/gtest.h>

#include "atlas/compute.hpp"
#include "atlas/core/error.hpp"

using namespace atlas;
using namespace atlas::compute;
using runtime::ThreadPool;

namespace {
CooMatrix small_coo() {
  // [[1, 0, 2],
  //  [0, 0, 3],
  //  [4, 5, 0]]  with a duplicate (0,0) split as 0.5 + 0.5
  CooMatrix coo(3, 3);
  coo.add(2, 1, 5);
  coo.add(0, 2, 2);
  coo.add(0, 0, 0.5);
  coo.add(1, 2, 3);
  coo.add(2, 0, 4);
  coo.add(0, 0, 0.5);
  return coo;
}
}  // namespace

TEST(Coo, BoundsChecked) {
  CooMatrix coo(2, 2);
  EXPECT_THROW(coo.add(2, 0, 1.0), AtlasError);
}

TEST(Csr, FromCooSortsAndSumsDuplicates) {
  const CsrMatrix a = CsrMatrix::from_coo(small_coo());
  EXPECT_EQ(a.nnz(), 5u);
  EXPECT_EQ(std::vector<std::size_t>(a.row_ptr().begin(), a.row_ptr().end()),
            (std::vector<std::size_t>{0, 2, 3, 5}));
  EXPECT_EQ(std::vector<std::size_t>(a.col_idx().begin(), a.col_idx().end()),
            (std::vector<std::size_t>{0, 2, 2, 0, 1}));
  EXPECT_DOUBLE_EQ(a.values()[0], 1.0);
  const Matrix d = a.to_dense();
  EXPECT_DOUBLE_EQ(d(2, 1), 5.0);
  EXPECT_DOUBLE_EQ(d(1, 1), 0.0);
  EXPECT_EQ(a.diagonal(), (std::vector<double>{1, 0, 0}));
}

TEST(Csr, ValidatesRawArrays) {
  EXPECT_NO_THROW(CsrMatrix(2, 2, {0, 1, 2}, {0, 1}, {1, 1}));
  EXPECT_THROW(CsrMatrix(2, 2, {0, 1}, {0}, {1}), AtlasError);           // short row_ptr
  EXPECT_THROW(CsrMatrix(2, 2, {0, 2, 1}, {0, 1}, {1, 1}), AtlasError);  // not monotone
  EXPECT_THROW(CsrMatrix(2, 2, {0, 1, 2}, {0, 5}, {1, 1}), AtlasError);  // bad column
}

TEST(Csr, TransposeAndCscAgreeWithDense) {
  const CooMatrix coo = small_coo();
  const CsrMatrix a = CsrMatrix::from_coo(coo);
  EXPECT_EQ(a.transpose().to_dense(), transpose(a.to_dense()));
  EXPECT_EQ(CscMatrix::from_coo(coo).to_dense(), a.to_dense());
  EXPECT_EQ(CscMatrix::from_csr(a).to_dense(), a.to_dense());
  EXPECT_FALSE(a.is_symmetric());
  EXPECT_TRUE(poisson_2d(5, 4).is_symmetric());
}

TEST(Spmv, AllFormatsMatchDenseGemv) {
  ThreadPool pool({.num_threads = 4});
  const CsrMatrix a = random_sparse(500, 7, 3, false, false);
  const CscMatrix c = CscMatrix::from_csr(a);
  const Matrix d = a.to_dense();
  const Vector x = random_vector(500, 4);
  Vector y_dense(500), y_csr(500), y_par(500), y_csc(500);
  gemv(seq, d, x, y_dense);
  spmv(seq, a, x, y_csr);
  spmv(ExecutionPolicy(pool), a, x, y_par);
  spmv(c, x, y_csc);
  for (std::size_t i = 0; i < 500; ++i) {
    EXPECT_NEAR(y_csr[i], y_dense[i], 1e-12);
    EXPECT_EQ(y_par[i], y_csr[i]);  // same per-row summation order
    EXPECT_NEAR(y_csc[i], y_dense[i], 1e-12);
  }
}

TEST(Spmv, AlphaBetaAndShapeChecks) {
  const CsrMatrix a = poisson_1d(3);
  const Vector x{1, 1, 1};
  Vector y{10, 10, 10};
  spmv(seq, a, x, y, 2.0, 1.0);  // A*1 = [1, 0, 1]
  EXPECT_EQ(y, (Vector{12, 10, 12}));
  Vector wrong(2);
  EXPECT_THROW(spmv(seq, a, x, wrong), AtlasError);
}

TEST(Generators, PoissonStructure) {
  const CsrMatrix p = poisson_2d(3, 3);
  EXPECT_EQ(p.rows(), 9u);
  EXPECT_EQ(p.nnz(), 9u + 2u * 12u);  // 12 grid edges, each two entries
  EXPECT_EQ(p.diagonal(), std::vector<double>(9, 4.0));
  // Row sums: interior 0, boundary positive.
  Vector ones(9, 1.0), r(9);
  spmv(seq, p, ones, r);
  EXPECT_DOUBLE_EQ(r[4], 0.0);
  EXPECT_DOUBLE_EQ(r[0], 2.0);
  EXPECT_TRUE(random_sparse(50, 4, 9, true, true).is_symmetric());
  EXPECT_FALSE(convection_diffusion_1d(10, 1.0).is_symmetric());
}

TEST(MatrixMarket, RoundTripAndSymmetricExpansion) {
  const CooMatrix original = small_coo();
  std::stringstream buffer;
  ASSERT_TRUE(write_matrix_market(buffer, original).ok());
  auto read = read_matrix_market(buffer);
  ASSERT_TRUE(read) << read.error().describe();
  EXPECT_EQ(CsrMatrix::from_coo(read.value()).to_dense(), CsrMatrix::from_coo(original).to_dense());

  std::istringstream sym(
      "%%MatrixMarket matrix coordinate real symmetric\n% comment\n3 3 3\n1 1 2\n2 1 -1\n3 3 5\n");
  auto s = read_matrix_market(sym);
  ASSERT_TRUE(s);
  const Matrix d = CsrMatrix::from_coo(s.value()).to_dense();
  EXPECT_DOUBLE_EQ(d(0, 1), -1.0);
  EXPECT_DOUBLE_EQ(d(1, 0), -1.0);

  std::istringstream pattern("%%MatrixMarket matrix coordinate pattern general\n2 2 1\n2 1\n");
  EXPECT_DOUBLE_EQ(CsrMatrix::from_coo(read_matrix_market(pattern).value()).to_dense()(1, 0), 1.0);
}

TEST(MatrixMarket, ReportsErrors) {
  std::istringstream bad_banner("hello\n");
  EXPECT_EQ(read_matrix_market(bad_banner).error().code(), ErrorCode::parse_error);
  std::istringstream dense("%%MatrixMarket matrix array real general\n2 2\n1\n2\n3\n4\n");
  EXPECT_EQ(read_matrix_market(dense).error().code(), ErrorCode::unsupported);
  std::istringstream out_of_range(
      "%%MatrixMarket matrix coordinate real general\n2 2 1\n3 1 1.0\n");
  EXPECT_EQ(read_matrix_market(out_of_range).error().code(), ErrorCode::parse_error);
  std::istringstream truncated("%%MatrixMarket matrix coordinate real general\n2 2 2\n1 1 1.0\n");
  EXPECT_EQ(read_matrix_market(truncated).error().code(), ErrorCode::parse_error);
  EXPECT_EQ(read_matrix_market(std::filesystem::path("missing.mtx")).error().code(),
            ErrorCode::io_error);
}

TEST(MatrixMarket, ReadsCheckedInFile) {
  auto m = read_matrix_market(std::filesystem::path(ATLAS_TEST_DATA_DIR) / "poisson1d_4.mtx");
  ASSERT_TRUE(m) << m.error().describe();
  EXPECT_EQ(CsrMatrix::from_coo(m.value()).to_dense(), poisson_1d(4).to_dense());
}
