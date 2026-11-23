#include "atlas/compute/matrix_market.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>

#include "atlas/core/parse.hpp"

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
  std::string_view tok[8];
  std::size_t ntok = split_tokens(line, tok, 8);
  const auto word = [&](std::size_t k) { return k < ntok ? std::string(tok[k]) : std::string(); };
  if (word(0) != "%%MatrixMarket" || lower(word(1)) != "matrix") {
    return parse_error(line_no, "missing '%%MatrixMarket matrix' banner");
  }
  const std::string format = lower(word(2));
  const std::string field = lower(word(3));
  const std::string symmetry = lower(word(4));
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

  // Skip comments and blank lines, then read the size line: exactly three
  // non-negative decimal integers (parsed without regard to the locale).
  std::size_t rows = 0, cols = 0, entries = 0;
  for (;;) {
    if (!std::getline(in, line)) {
      return parse_error(line_no, "missing size line");
    }
    ++line_no;
    if (is_blank(line) || line[0] == '%') {
      continue;
    }
    ntok = split_tokens(line, tok, 8);
    const auto r = ntok == 3 ? parse_u64(tok[0]) : std::nullopt;
    const auto c = ntok == 3 ? parse_u64(tok[1]) : std::nullopt;
    const auto e = ntok == 3 ? parse_u64(tok[2]) : std::nullopt;
    if (!r || !c || !e) {
      return parse_error(line_no, "malformed size line");
    }
    rows = static_cast<std::size_t>(*r);
    cols = static_cast<std::size_t>(*c);
    entries = static_cast<std::size_t>(*e);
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
  const std::size_t expected_tokens = pattern ? 2 : 3;
  std::size_t read = 0;
  while (read < entries && std::getline(in, line)) {
    ++line_no;
    if (is_blank(line) || line[0] == '%') {
      continue;
    }
    ntok = split_tokens(line, tok, 8);
    if (ntok != expected_tokens) {
      return parse_error(line_no, "malformed entry");
    }
    const auto pi = parse_u64(tok[0]);
    const auto pj = parse_u64(tok[1]);
    const auto pv = pattern ? std::optional<double>(1.0) : parse_double(tok[2]);
    if (!pi || !pj || !pv) {
      return parse_error(line_no, "malformed entry (non-numeric, non-finite or out of range)");
    }
    const std::uint64_t i = *pi, j = *pj;
    const double v = *pv;
    if (i == 0 || j == 0 || i > rows || j > cols) {
      return parse_error(line_no, "index out of range (indices are 1-based)");
    }
    coo.add(static_cast<std::size_t>(i - 1), static_cast<std::size_t>(j - 1), v);
    if (symmetry != "general" && i != j) {
      coo.add(static_cast<std::size_t>(j - 1), static_cast<std::size_t>(i - 1),
              symmetry == "skew-symmetric" ? -v : v);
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
  // The format is locale-independent; keep the caller's stream state intact.
  const ClassicLocaleGuard locale_guard(out);
  const auto old_precision = out.precision();
  out << "%%MatrixMarket matrix coordinate real general\n";
  out << "% written by Atlas\n";
  out << matrix.rows() << ' ' << matrix.cols() << ' ' << matrix.nnz() << '\n';
  out << std::setprecision(std::numeric_limits<double>::max_digits10);
  for (const Triplet& t : matrix.entries()) {
    out << (t.row + 1) << ' ' << (t.col + 1) << ' ' << t.value << '\n';
  }
  out.precision(old_precision);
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
