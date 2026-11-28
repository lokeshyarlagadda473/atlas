# Support policy

Atlas is maintained by one volunteer (`AUTHORS.md`). This page states what that realistically means.

## Supported releases

| Release line | Bug fixes | Security fixes |
|---|---|---|
| Latest minor (currently 0.1.x) | Yes | Yes |
| Previous minor (after 0.2.0 ships: 0.1.x) | No | For 3 months after the newer minor release |
| Older | No | No |

## Platforms and compilers

**Tested in CI on every push** (a failure blocks a release):

| OS | Compiler |
|---|---|
| Linux x86-64 (Ubuntu 24.04) | GCC 13, Clang 18 (plus ASan/UBSan/TSan builds) |
| macOS arm64 (macOS 15) | Apple Clang |
| Windows x86-64 | MSVC 2022 |
| Windows x86-64 (maintainer's machine, not CI) | GCC 14 (MSYS2 UCRT64) |

**Expected to work, not tested:** GCC 11–12, Clang 15–17 and other C++20 compilers listed in the [installation requirements](../installation/index.md). Reports for these are welcome and are treated as normal bugs, but may not be fixed quickly.

**Not supported:** 32-bit targets, big-endian systems, compilers without C++20, CMake older than 3.21.

## What to expect

| | Target |
|---|---|
| First response to an issue | within 7 days (2 days for install-blocking problems on a tested platform) |
| Security reports | see [SECURITY.md](https://github.com/lokeshyarlagadda473/atlas/blob/main/SECURITY.md); acknowledgement within 7 days |
| Questions | GitHub Discussions or issues; there is no paid or private support |

These are goals, not guarantees. If maintainer time runs short, the project will say so publicly and restrict work to security and install problems.
