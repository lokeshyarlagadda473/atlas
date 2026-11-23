// Known-answer tests: expected values were computed independently of Atlas
// (published RNG test vectors; NumPy/LAPACK; an exact linear-system PageRank;
// an independent R-MAT port). See tests/data/refgen/generate_references.py.

#include <array>
#include <cmath>
#include <vector>

#include <gtest/gtest.h>

#include "atlas/atlas.hpp"

#include "reference_data.hpp"

using namespace atlas;

namespace {
template <class Container, std::size_t N>
void expect_close(const Container& got, const double (&want)[N], double tol, const char* what) {
  ASSERT_EQ(got.size(), N) << what;
  for (std::size_t i = 0; i < N; ++i) {
    EXPECT_NEAR(got[i], want[i], tol) << what << " index " << i;
  }
}
}  // namespace

TEST(Reference, SplitMix64MatchesPublishedVectors) {
  // rand_xoshiro crate test suite, seed 1234567.
  SplitMix64 sm(1234567);
  const std::uint64_t want[] = {6457827717110365317ULL, 3203168211198807973ULL,
                                9817491932198370423ULL, 4593380528125082431ULL,
                                16408922859458223821ULL};
  for (const std::uint64_t w : want) {
    EXPECT_EQ(sm.next(), w);
  }
}

TEST(Reference, Xoshiro256StarStarMatchesPublishedVectors) {
  // rand_xoshiro crate test suite, state {1, 2, 3, 4}.
  Rng rng = Rng::from_state({1, 2, 3, 4});
  const std::uint64_t want[] = {11520ULL,
                                0ULL,
                                1509978240ULL,
                                1215971899390074240ULL,
                                1216172134540287360ULL,
                                607988272756665600ULL,
                                16172922978634559625ULL,
                                8476171486693032832ULL,
                                10595114339597558777ULL,
                                2904607092377533576ULL};
  for (const std::uint64_t w : want) {
    EXPECT_EQ(rng.next(), w);
  }
}

TEST(Reference, SeededStreamsMatchIndependentPort) {
  const auto check = [](std::uint64_t seed, const std::uint64_t(&want)[6]) {
    Rng rng(seed);
    for (const std::uint64_t w : want) {
      EXPECT_EQ(rng.next(), w) << "seed " << seed;
    }
  };
  check(0x5EED, atlas_ref::rng_next_seed_24301);
  check(1, atlas_ref::rng_next_seed_1);
  check(42, atlas_ref::rng_next_seed_42);
  Rng d(42);
  for (const double w : atlas_ref::rng_uniform_double_seed_42) {
    EXPECT_EQ(d.uniform_double(), w);  // exact: both are (x >> 11) * 2^-53
  }
  Rng b(42);
  for (const std::uint64_t w : atlas_ref::rng_uniform_below_1000_seed_42) {
    EXPECT_EQ(b.uniform_below(1000), w);
  }
}

TEST(Reference, GemmMatchesNumPy) {
  using namespace compute;
  const Matrix a = random_dense(7, 5, 11), b = random_dense(5, 6, 12);
  Matrix c(7, 6);
  runtime::ThreadPool pool({.num_threads = 3});
  gemm(runtime::ExecutionPolicy(pool), a, b, c);
  std::vector<double> flat(c.values().begin(), c.values().end());
  expect_close(flat, atlas_ref::gemm_7x5x6_c, 1e-13, "gemm");
}

TEST(Reference, DenseSolveMatchesLapack) {
  using namespace compute;
  Matrix m = random_dense(6, 6, 21);
  for (std::size_t i = 0; i < 6; ++i) {
    m(i, i) += 6.0;
  }
  const auto x = solve_dense(m, random_vector(6, 22));
  expect_close(x, atlas_ref::solve6_x, 1e-12, "solve_dense");
}

TEST(Reference, ConjugateGradientMatchesDirectSolve) {
  using namespace compute;
  const CsrMatrix a = poisson_2d(8, 8);
  const Vector b = random_vector(64, 31);
  Vector x(64, 0.0);
  runtime::ThreadPool pool({.num_threads = 4});
  const auto r = conjugate_gradient(runtime::ExecutionPolicy(pool), CsrOperator(a), b, x,
                                    {.relative_tolerance = 1e-14});
  ASSERT_TRUE(r.converged());
  expect_close(x, atlas_ref::cg_poisson8x8_x, 1e-11, "cg");
}

TEST(Reference, GmresMatchesDirectSolve) {
  using namespace compute;
  const CsrMatrix a = convection_diffusion_1d(40, 2.0);
  const Vector b = random_vector(40, 32);
  Vector x(40, 0.0);
  const auto r = gmres(runtime::seq, CsrOperator(a), b, x,
                       {.relative_tolerance = 1e-14, .max_iterations = 2000, .restart = 40});
  ASSERT_TRUE(r.converged());
  expect_close(x, atlas_ref::gmres_convdiff40_x, 1e-10, "gmres");
}

TEST(Reference, PageRankMatchesExactLinearSolve) {
  graph::EdgeList edges{static_cast<graph::vertex_t>(atlas_ref::pagerank_n), {}};
  for (const auto& e : atlas_ref::pagerank_edges) {
    edges.edges.emplace_back(static_cast<graph::vertex_t>(e[0]),
                             static_cast<graph::vertex_t>(e[1]));
  }
  const auto g = graph::CsrGraph::from_edge_list(edges);
  runtime::ThreadPool pool({.num_threads = 3});
  const auto r = graph::pagerank(runtime::ExecutionPolicy(pool), g,
                                 {.damping = 0.85, .tolerance = 1e-15, .max_iterations = 5000});
  ASSERT_TRUE(r.converged);
  expect_close(r.ranks, atlas_ref::pagerank_ranks, 1e-12, "pagerank");
}

TEST(Reference, RmatMatchesIndependentPort) {
  // Guards cross-platform reproducibility of generated workloads: the same
  // checksum must come out on every compiler and standard library.
  const graph::EdgeList e = graph::make_rmat(8, 4, 7);
  ASSERT_EQ(e.edges.size(), atlas_ref::rmat_8_4_7_count);
  std::uint64_t checksum = 0;
  for (const auto& [u, v] : e.edges) {
    checksum += static_cast<std::uint64_t>(u) * 1000003ULL + v;
  }
  EXPECT_EQ(checksum, atlas_ref::rmat_8_4_7_checksum);
  for (std::size_t i = 0; i < std::size(atlas_ref::rmat_8_4_7_first); ++i) {
    EXPECT_EQ(e.edges[i].first, atlas_ref::rmat_8_4_7_first[i][0]) << i;
    EXPECT_EQ(e.edges[i].second, atlas_ref::rmat_8_4_7_first[i][1]) << i;
  }
}
