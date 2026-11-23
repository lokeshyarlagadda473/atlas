#include "atlas/compute/matrix_market.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>

namespace atlas::compute {
namespace {

std::string lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(),
                 [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
  return s;
}

Error parse_error(std::size_t line, const std::string& what) {
  return {ErrorCode::parse_error, "Matrix Market line " + std::to_string(line) + ": " + what};
}

}  // namespace

Result<CooMatrix> read_matrix_market(std::istream& in) {
  std::string line;
  std::size_t line_no = 0;
  if (!std::getline(in, line)) {
    return Error{ErrorCode::parse_error, "Matrix Market: empty input"};
  }
  ++line_no;
  std::istringstream header(line);
  std::string banner, object, format, field, symmetry;
  header >> banner >> object >> format >> field >> symmetry;
  if (banner != "%%MatrixMarket" || lower(object) != "matrix") {
    return parse_error(line_no, "missing '%%MatrixMarket matrix' banner");
  }
  format = lower(format);
  field = lower(field);
  symmetry = lower(symmetry);
  if (format != "coordinate") {
    return Error{ErrorCode::unsupported, "Matrix Market: only 'coordinate' format is supported"};
  }
  if (field != "real" && field != "integer" && field != "pattern" && field != "double") {
    return Error{ErrorCode::unsupported, "Matrix Market: unsupported field '" + field + "'"};
  }
  if (symmetry != "general" && symmetry != "symmetric" && symmetry != "skew-symmetric") {
    return Error{ErrorCode::unsupported, "Matrix Market: unsupported symmetry '" + symmetry + "'"};
  }
  const bool pattern = field == "pattern";

  // Skip comments, read size line.
  std::size_t rows = 0, cols = 0, entries = 0;
  for (;;) {
    if (!std::getline(in, line)) {
      return parse_error(line_no, "missing size line");
    }
    ++line_no;
    if (line.empty() || line[0] == '%') {
      continue;
    }
    std::istringstream size_line(line);
    if (!(size_line >> rows >> cols >> entries)) {
      return parse_error(line_no, "malformed size line");
    }
    break;
  }
  if (symmetry != "general" && rows != cols) {
    return parse_error(line_no, "symmetric matrix must be square");
  }

  CooMatrix coo(rows, cols);
  // The header is untrusted: never reserve based on it beyond a modest cap,
  // so a crafted size line cannot trigger a huge allocation or a
  // length_error. Storage grows normally as real entries are read.
  constexpr std::size_t max_reserve = std::size_t{1} << 22;
  coo.reserve(std::min(entries, max_reserve));
  std::size_t read = 0;
  while (read < entries && std::getline(in, line)) {
    ++line_no;
    if (line.empty() || line[0] == '%') {
      continue;
    }
    std::istringstream entry(line);
    std::size_t i = 0, j = 0;
    double v = 1.0;
    if (!(entry >> i >> j) || (!pattern && !(entry >> v))) {
      return parse_error(line_no, "malformed entry");
    }
    if (i == 0 || j == 0 || i > rows || j > cols) {
      return parse_error(line_no, "index out of range (indices are 1-based)");
    }
    coo.add(i - 1, j - 1, v);
    if (symmetry != "general" && i != j) {
      coo.add(j - 1, i - 1, symmetry == "skew-symmetric" ? -v : v);
    }
    ++read;
  }
  if (read != entries) {
    return parse_error(
        line_no, "expected " + std::to_string(entries) + " entries, found " + std::to_string(read));
  }
  return coo;
}

Result<CooMatrix> read_matrix_market(const std::filesystem::path& path) {
  std::ifstream in(path);
  if (!in) {
    return Error{ErrorCode::io_error, "cannot open '" + path.string() + "'"};
  }
  return read_matrix_market(in);
}

Status write_matrix_market(std::ostream& out, const CooMatrix& matrix) {
  out << "%%MatrixMarket matrix coordinate real general\n";
  out << "% written by Atlas\n";
  out << matrix.rows() << ' ' << matrix.cols() << ' ' << matrix.nnz() << '\n';
  out << std::setprecision(std::numeric_limits<double>::max_digits10);
  for (const Triplet& t : matrix.entries()) {
    out << (t.row + 1) << ' ' << (t.col + 1) << ' ' << t.value << '\n';
  }
  if (!out) {
    return Error{ErrorCode::io_error, "write_matrix_market: stream error"};
  }
  return {};
}

Status write_matrix_market(const std::filesystem::path& path, const CooMatrix& matrix) {
  std::ofstream out(path);
  if (!out) {
    return Error{ErrorCode::io_error, "cannot open '" + path.string() + "' for writing"};
  }
  return write_matrix_market(out, matrix);
}

}  // namespace atlas::compute
