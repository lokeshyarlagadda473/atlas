# Security Policy

## Supported versions

| Version | Supported |
|---|---|
| 0.1.x | Yes (latest patch release) |
| < 0.1 | No |

After a new minor release, the previous minor line receives security fixes for 3 months. See the [support policy](docs/policies/support.md).

## Reporting a vulnerability

**Do not open a public issue for security problems.**

Report privately through GitHub's *Private vulnerability reporting* ("Security" tab → "Report a vulnerability") on the Atlas repository. If that is unavailable, open a public issue that says only that you need a private channel (no details), and the maintainer (@lokeshyarlagadda473) will arrange one.

Please include: affected version/commit, platform and compiler, a minimal reproducer, and the impact you observed. We aim to acknowledge reports within 7 days and to agree on a disclosure timeline (normally ≤ 90 days) with the reporter.

## Scope

Atlas is a library that runs inside the host application's process with the application's privileges. Issues of particular interest:

- Memory-safety bugs (out-of-bounds access, use-after-free, data races) reachable through the public API with valid or invalid inputs.
- Parsers handling untrusted files: Matrix Market (`compute::read_matrix_market`), edge lists (`graph::read_edge_list`) and configuration files (`atlas::Config`).
- Denial of service through crafted inputs (e.g. size fields causing huge allocations).

Out of scope: performance differences, and misuse that violates documented preconditions in ways the library cannot detect (e.g. passing dangling pointers).

## Hardening in the build

- Warnings: `-Wall -Wextra -Wpedantic -Wconversion -Wshadow` (GCC/Clang), `/W4` (MSVC); CI builds with warnings as errors.
- `-fstack-protector-strong` and `_FORTIFY_SOURCE=2` (optimized builds) on non-Windows; `/GS /guard:cf` on MSVC. Controlled by `ATLAS_ENABLE_HARDENING`.
- Sanitizer configurations (ASan, UBSan, TSan) are part of CI.

## Data and privacy

Atlas collects no telemetry and makes no network connections at runtime. Benchmark result files record hardware and compiler metadata (CPU model, core count, memory size, OS) but not host names or user names. Review result files before publishing them.
