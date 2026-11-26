// Shared fuzz-target bodies for the input parsers. Each function must never
// crash, hang, or violate its invariants for ANY byte string. They are used by
// (1) libFuzzer entry points (fuzz_*.cpp, Clang only, `ATLAS_BUILD_FUZZERS`) and
// (2) the corpus-replay test, which runs on every compiler in normal CI.
#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <string>
#include <string_view>

#include "atlas/atlas.hpp"

namespace atlas_fuzz {

[[noreturn]] inline void invariant_failed(const char* what) {
  std::fprintf(stderr, "FUZZ INVARIANT VIOLATED: %s\n", what);
  std::abort();
}

/// Returns true if the input was accepted (and all invariants held).
inline bool matrix_market(std::string_view bytes) {
  std::istringstream in{std::string(bytes)};
  auto parsed = atlas::compute::read_matrix_market(in);
  if (!parsed)
    return false;  // rejecting malformed input is a valid outcome
  const auto& m = parsed.value();
  bool finite = true;
  for (const auto& t : m.entries()) {
    if (t.row >= m.rows() || t.col >= m.cols())
      invariant_failed("entry outside matrix bounds");
    finite = finite && std::isfinite(t.value);
  }
  if (!finite)
    return true;
  // Round trip: what the library writes, the library must read back identically.
  std::ostringstream out;
  if (!atlas::compute::write_matrix_market(out, m))
    invariant_failed("writer failed on a parsed matrix");
  std::istringstream back(out.str());
  auto again = atlas::compute::read_matrix_market(back);
  if (!again)
    invariant_failed("written matrix could not be re-read");
  const auto& r = again.value();
  if (r.rows() != m.rows() || r.cols() != m.cols() || r.nnz() != m.nnz())
    invariant_failed("round trip changed shape or entry count");
  for (std::size_t i = 0; i < m.nnz(); ++i) {
    const auto a = m.entries()[i];
    const auto b = r.entries()[i];
    if (a.row != b.row || a.col != b.col || a.value != b.value)
      invariant_failed("round trip changed an entry");
  }
  return true;
}

/// Returns true if the input was accepted (and all invariants held).
inline bool edge_list(std::string_view bytes) {
  std::istringstream in{std::string(bytes)};
  auto parsed = atlas::graph::read_edge_list(in);
  if (!parsed)
    return false;
  const auto& el = parsed.value();
  for (const auto& [u, v] : el.edges)
    if (u >= el.num_vertices || v >= el.num_vertices)
      invariant_failed("edge endpoint out of range");
  if (el.num_vertices <= (1u << 16)) {
    auto g = atlas::graph::CsrGraph::from_edge_list(el, {.symmetrize = true});
    if (g.num_vertices() != el.num_vertices)
      invariant_failed("graph vertex count mismatch");
  }
  std::ostringstream out;
  if (!atlas::graph::write_edge_list(out, el))
    invariant_failed("writer failed on a parsed edge list");
  std::istringstream back(out.str());
  auto again = atlas::graph::read_edge_list(back);
  if (!again || again.value().edges != el.edges)
    invariant_failed("edge list round trip changed edges");
  return true;
}

/// Returns true if the input was accepted (and all invariants held).
inline bool config(std::string_view bytes) {
  auto parsed = atlas::Config::parse(bytes);
  if (!parsed)
    return false;
  const auto& cfg = parsed.value();
  for (const auto& [key, value] : cfg.entries()) {
    (void)cfg.get_int(key);
    (void)cfg.get_double(key);
    (void)cfg.get_bool(key);
    (void)cfg.get_list(key);
    if (cfg.get_string(key) != value)
      invariant_failed("get_string disagrees with entries()");
  }
  return true;
}

}  // namespace atlas_fuzz
