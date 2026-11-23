# ADR-0004: Error model

- Status: Accepted
- Date: 2026-11-22

## Context

Atlas has three kinds of failure: programming errors (wrong dimensions, bad options), environmental failures (missing files, malformed input, unavailable backends), and numerical outcomes (a solver that does not converge).

## Decision

| Failure kind | Mechanism |
|---|---|
| Precondition violation | throw `AtlasError` carrying an `ErrorCode` (`invalid_argument`, `dimension_mismatch`, `out_of_range`, …) |
| Environmental failure | return `Result<T>` / `Status` (`io_error`, `parse_error`, `unsupported`) |
| Numerical non-convergence | a status field in the result struct (`SolverStatus`, `PageRankResult::converged`) |
| Runtime lifecycle misuse | throw `AtlasError` (`shutdown`, `cancelled`, `cycle_detected`) |

`Result<T>::value()` throws `AtlasError` when it holds an error, so callers that prefer exceptions can opt in.

## Consequences

- Hot numerical loops contain no error-handling branches beyond the validation at function entry.
- Parsing untrusted input never throws for malformed content.
- Users must check solver status. Examples and tutorials show this.

## Alternatives considered

- Exceptions everywhere: forces exception handling for routine outcomes such as a missing file.
- `std::expected` (C++23): would require C++23. `Result<T>` can become an alias of it later.
