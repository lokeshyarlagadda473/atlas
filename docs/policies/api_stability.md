# API stability and compatibility policy

*Applies from v0.1.0. Pre-1.0 rules; this page will be revised before 1.0.*

## What is the public API

- Everything declared in headers under `include/atlas/` **except** names in a `detail` namespace (for example `atlas::runtime::detail` in `runtime/parallel.hpp`) and anything documented as "internal".
- The CMake package: `find_package(Atlas)`, the imported targets `Atlas::atlas`, `Atlas::core`, `Atlas::memory`, `Atlas::runtime`, `Atlas::profiling`, `Atlas::compute`, `Atlas::graph`, `Atlas::backend`, and the documented `ATLAS_*` build options.
- File formats Atlas reads and writes (Matrix Market subset, edge lists, configuration files, AtlasBench JSON output).

Not covered: the source layout under `src/`, test and benchmark code, script command lines under `scripts/`, exact log text, and **ABI** (Atlas is built from source with your project; there is no binary compatibility promise between any two versions).

## Rules before 1.0 (0.x)

Atlas follows [Semantic Versioning](https://semver.org/) with the usual pre-1.0 meaning:

| Release | May contain |
|---|---|
| Patch (0.1.**z**) | Bug fixes, documentation, performance work. **No** intentional breaking change to the public API or file formats |
| Minor (0.**y**.0) | Breaking changes, each listed under **Changed** in `CHANGELOG.md` with migration notes |

The CMake package uses `SameMinorVersion` compatibility: `find_package(Atlas 0.1)` accepts any 0.1.z but not 0.2.

## Deprecation

When practical, a public API is **deprecated for one minor release before removal**: it is marked `[[deprecated("use X instead")]]`, listed under **Deprecated** in the changelog, and removed in the next minor release. Changes needed to fix a security problem or a wrong result may skip this.

## Behaviour guarantees we treat as API

- **Deterministic reductions:** `parallel_reduce`, `dot`, `norm2`, CG, GMRES and PageRank give bitwise-identical results for `seq` and any pool size, on the same build (same compiler, flags and platform). Results across different compilers or flags are **not** guaranteed to be identical.
- Error reporting via `Status` / `Result<T>` (no exceptions from APIs documented as non-throwing).
- Changing either is a breaking change.

## After 1.0 (intent)

Breaking changes only in major releases; deprecations kept for at least one minor release. The 1.0 API review starts no earlier than late 2027 (`strategy/ROADMAP_2028.md`).
