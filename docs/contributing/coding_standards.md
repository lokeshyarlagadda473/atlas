# Coding standards

## Language

- C++20; no compiler extensions (`CMAKE_CXX_EXTENSIONS OFF`).
- Standard library first. New third-party dependencies need an issue that justifies them and names their license.
- No C-style casts (`-Wold-style-cast`); make narrowing conversions explicit with `static_cast` (`-Wconversion`).

## Formatting

`.clang-format`: Google style with 100 columns. Run `python scripts/build/format.py` before committing; CI checks it.

## Naming

| Entity | Style | Example |
|---|---|---|
| namespaces | `snake_case` | `atlas::runtime` |
| types, concepts | `PascalCase` | `ThreadPool`, `GraphView` |
| functions, variables | `snake_case` | `parallel_reduce`, `num_workers` |
| private members | trailing `_` | `queue_` |
| constants | `snake_case` (`inline constexpr`) | `cache_line_size` |
| enumerators | `snake_case` | `Schedule::static_block` |
| macros (avoid) | `ATLAS_UPPER_CASE` | `ATLAS_OS_LINUX` |

## Resource management

- RAII for every resource; no owning raw pointers in public APIs.
- Prefer value types and `std::span` views for array arguments.
- Mark functions `[[nodiscard]]` when ignoring their result is almost certainly a bug.

## Concurrency

- Document thread-safety for every public type, either in its header comment or in the module's architecture page.
- Use `std::mutex` and `std::atomic` with the weakest memory order that is clearly correct. Comment every non-`seq_cst` order that synchronizes data.
- Every new concurrent component needs tests in `tests/concurrency/` that pass at least 50 consecutive repetitions (`ctest --repeat until-fail:50`) and under TSan in CI.

## Comments

Headers explain *what* and *guarantees* (complexity, thread-safety, errors). Source comments explain *why*. Do not leave commented-out code.
