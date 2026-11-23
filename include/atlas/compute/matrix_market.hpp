#pragma once

/// @file matrix_market.hpp
/// Reading and writing Matrix Market coordinate files (.mtx).
///
/// Supported: "%%MatrixMarket matrix coordinate {real|integer|pattern}
/// {general|symmetric|skew-symmetric}". Dense ("array") and complex formats
/// return ErrorCode::unsupported. Symmetric files are expanded to both
/// triangles. Pattern entries get value 1.0.

#include <filesystem>
#include <istream>
#include <ostream>

#include "atlas/compute/sparse.hpp"
#include "atlas/core/result.hpp"

namespace atlas::compute {

[[nodiscard]] Result<CooMatrix> read_matrix_market(std::istream& in);
[[nodiscard]] Result<CooMatrix> read_matrix_market(const std::filesystem::path& path);

/// Writes a general real coordinate file with 17 significant digits.
[[nodiscard]] Status write_matrix_market(std::ostream& out, const CooMatrix& matrix);
[[nodiscard]] Status write_matrix_market(const std::filesystem::path& path,
                                         const CooMatrix& matrix);

}  // namespace atlas::compute
