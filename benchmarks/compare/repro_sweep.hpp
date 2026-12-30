#pragma once

// Sum and dot kernels shared by both atlas-repro modes, and the sweep mode
// that writes one CSV row per run (driven by
// scripts/benchmark/run_reproducibility.py).

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace atlasrepro {

using Vec = std::vector<double>;

/// One way of computing a sum and a dot product. The loop bodies are the same
/// plain loops for every library; only the parallel reduction differs.
struct Kernel {
  std::string library;
  std::string method;
  std::string schedule;
  std::function<double(const Vec& x, std::size_t threads)> sum;
  std::function<double(const Vec& x, const Vec& y, std::size_t threads)> dot;
  /// Runs a sum that calls the argument once per element, to count the threads
  /// that took part. Empty for the serial loop.
  std::function<void(const Vec& x, std::size_t threads, void (*mark)())> probe;
  bool parallel = true;
};

struct Skipped {
  std::string library;
  std::string reason;
};

/// Every kernel in this build. Libraries missing from the build are listed in
/// `skipped`.
std::vector<Kernel> sum_dot_kernels(std::vector<Skipped>& skipped);

/// Values spanning ~16 orders of magnitude with mixed signs: the case where
/// summation order changes the last bits most visibly.
Vec make_wide_range(std::size_t n, std::uint64_t seed);

/// Runs every kernel on every data set, size and thread count, and writes
/// runs.csv, build.json and the input vectors (raw doubles) to `out_dir`.
/// Returns 1 if any Atlas result varied for the same input, otherwise 0.
int run_sweep(const std::string& out_dir, const std::vector<std::size_t>& sizes,
              const std::vector<std::size_t>& threads, int runs);

}  // namespace atlasrepro
