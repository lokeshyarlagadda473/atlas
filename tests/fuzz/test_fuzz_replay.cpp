// Corpus replay for the fuzz targets. Runs on every compiler as a normal test:
// (1) every file in tests/fuzz/corpus/<target>/ is fed to its target, and
// (2) a fixed-seed, bounded set of byte mutations of each seed is fed too.
// This is regression protection, not fuzzing: coverage-guided fuzzing needs
// the libFuzzer build (ATLAS_BUILD_FUZZERS=ON, Clang) and the `fuzz` workflow.
// A target aborts (failing the test process) if an invariant is violated.

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "fuzz_targets.hpp"

namespace {

namespace fs = std::filesystem;
using Target = bool (*)(std::string_view);

std::vector<std::string> load_corpus(const char* name) {
  std::vector<std::string> out;
  const fs::path dir = fs::path(ATLAS_FUZZ_CORPUS_DIR) / name;
  for (const auto& entry : fs::directory_iterator(dir)) {
    if (!entry.is_regular_file())
      continue;
    std::ifstream f(entry.path(), std::ios::binary);
    out.emplace_back(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
  }
  return out;
}

// SplitMix64: fixed sequence on every platform.
std::uint64_t next(std::uint64_t& s) {
  std::uint64_t z = (s += 0x9e3779b97f4a7c15ULL);
  z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
  z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
  return z ^ (z >> 31);
}

std::string mutate(std::string s, std::uint64_t& rng) {
  static constexpr char interesting[] = {'0',  '9',  '-', '+', '.', 'e', 'E', 'x', ' ',  '\n',
                                         '\r', '\t', '%', '#', '=', '[', ']', ',', '\0', '\xff'};
  const int edits = 1 + static_cast<int>(next(rng) % 4);
  for (int k = 0; k < edits; ++k) {
    const std::uint64_t op = next(rng) % 4;
    const std::size_t pos = s.empty() ? 0 : static_cast<std::size_t>(next(rng) % s.size());
    const char c = interesting[next(rng) % sizeof(interesting)];
    if (op == 0 && !s.empty()) {
      s[pos] = c;
    } else if (op == 1) {
      s.insert(s.begin() + static_cast<std::ptrdiff_t>(pos), c);
    } else if (op == 2 && !s.empty()) {
      s.erase(pos, 1);
    } else {
      s.insert(pos, std::to_string(next(rng)));  // long numbers probe overflow paths
    }
  }
  return s;
}

void replay(const char* name, Target target) {
  const auto corpus = load_corpus(name);
  ASSERT_FALSE(corpus.empty()) << "no seed files for " << name;
  std::uint64_t rng = 20261126;
  std::size_t accepted = 0;
  std::size_t total = 0;
  for (const auto& seed : corpus) {
    accepted += target(seed) ? 1U : 0U;
    ++total;
    for (int i = 0; i < 2000; ++i, ++total)
      accepted += target(mutate(seed, rng)) ? 1U : 0U;
  }
  // Both outcomes must occur, or the replay is not exercising the parser.
  EXPECT_GT(accepted, 0U) << name;
  EXPECT_LT(accepted, total) << name;
  std::printf("%s: %zu inputs, %zu accepted\n", name, total, accepted);
}

}  // namespace

TEST(FuzzReplay, MatrixMarket) {
  replay("matrix_market", atlas_fuzz::matrix_market);
}
TEST(FuzzReplay, EdgeList) {
  replay("edge_list", atlas_fuzz::edge_list);
}
TEST(FuzzReplay, Config) {
  replay("config", atlas_fuzz::config);
}
