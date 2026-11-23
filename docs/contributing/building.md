# Building

## Presets

| Preset | Purpose |
|---|---|
| `release` | optimized build with tests, examples and benchmarks |
| `debug` | development |
| `relwithdebinfo` | profiling with symbols |
| `asan` | AddressSanitizer + UndefinedBehaviorSanitizer (GCC/Clang) |
| `tsan` | ThreadSanitizer (GCC/Clang on Linux/macOS) |
| `ci` | release build with warnings as errors |
| `msvc` | Visual Studio 2022 multi-config (Windows) |

```sh
cmake --preset debug && cmake --build --preset debug && ctest --preset debug
```

Copy `CMakeUserPresets.json.example` to `CMakeUserPresets.json` for personal presets (git-ignored).

## Compiler warnings and hardening

`cmake/AtlasCompilerOptions.cmake` applies the following to every Atlas target:

- GCC/Clang: `-Wall -Wextra -Wpedantic -Wshadow -Wnon-virtual-dtor -Wold-style-cast -Wcast-align -Woverloaded-virtual -Wconversion -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough`.
- MSVC: `/W4 /permissive-`.
- With `ATLAS_ENABLE_HARDENING`: `-fstack-protector-strong`, plus `_FORTIFY_SOURCE=2` in optimized builds (non-Windows); `/GS /guard:cf` on MSVC.

## Sanitizers

`-DATLAS_SANITIZER=address,undefined` or `thread` (GCC/Clang), or `address` (MSVC). ThreadSanitizer is not available for MinGW or MSVC on Windows; run the `tsan` preset on Linux or macOS.

## Static analysis

```sh
cmake --preset debug                         # writes compile_commands.json
python scripts/build/tidy.py --build-dir build/debug
python scripts/build/format.py --check   # CI pins clang-format 19.1.5: pip install clang-format==19.1.5
```

## Documentation

```sh
pip install -r docs/requirements.txt
mkdocs serve                                 # http://127.0.0.1:8000
doxygen docs/api/Doxyfile                    # API reference -> docs/api/generated/html
python website/build.py                      # website -> website/_site
python scripts/documentation/check_links.py  # internal link check (docs + website)
```

## Windows notes (MSYS2/MinGW)

Put the compiler's `bin` directory first on `PATH` (e.g. `/c/msys64/ucrt64/bin`). Otherwise other MinGW installations can shadow its DLLs and the linker fails with status 116 and no message. See [Troubleshooting](../troubleshooting.md).
