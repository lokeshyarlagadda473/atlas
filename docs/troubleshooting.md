# Troubleshooting

## Build problems

**`Could not find a package configuration file provided by "Atlas"`**
: Pass the install prefix: `-DCMAKE_PREFIX_PATH=/path/to/install`. The package lives in `<prefix>/lib/cmake/Atlas`.

**GoogleTest download fails (offline build)**
: Disable tests (`-DATLAS_BUILD_TESTS=OFF`) or install GoogleTest and use `-DATLAS_USE_SYSTEM_GTEST=ON`.

**`error: 'designated initializers' …` or missing `<span>` / `<memory_resource>`**
: Your compiler or standard library is too old for C++20. Use GCC ≥ 11, Clang ≥ 15 or MSVC from VS 2022. On macOS, `<memory_resource>` requires Xcode 15 or newer.

**Windows/MSYS2: linker exits with status 116 and no message**
: Another MinGW installation (e.g. Git for Windows' `mingw64/bin`) appears earlier on `PATH` than the compiler's own `bin` directory, and the linker loads the wrong DLLs. Put the compiler's directory first, e.g. `export PATH=/c/msys64/ucrt64/bin:$PATH`.

**Windows: executables exit with status 127 / "DLL not found" outside the build shell**
: MinGW builds depend on `libstdc++-6.dll` and friends. Run them from a shell whose `PATH` contains the compiler's `bin` directory, or link statically (`-static-libstdc++ -static-libgcc`).

**MSVC: `rc.exe` / `kernel32.lib` not found**
: The Windows SDK component of Visual Studio is not installed. Install it with the Visual Studio Installer ("Desktop development with C++").

## Runtime errors

**`AtlasError: shutdown: ThreadPool: submission after shutdown`**
: Work was submitted from outside the pool after `shutdown()` or during destruction. Keep the pool alive for as long as anything may submit to it.

**`AtlasError: invalid_argument: ThreadPool::wait_idle called from a task of the same pool`**
: `wait_idle()` waits for *all* tasks, including the caller, so calling it from inside a task would deadlock. Use a `TaskGroup` to wait for specific tasks.

**`AtlasError: dimension_mismatch: …`**
: Vector or matrix sizes do not agree. The message names the operation and the sizes.

**`AtlasError: cancelled: parallel operation cancelled`**
: The `CancellationToken` in the policy's options was cancelled. This is the documented way that cancellation reports itself.

**CG returns `SolverStatus::breakdown`**
: The matrix is not symmetric positive definite (CG requires SPD). Use `gmres` for general matrices.

## Performance surprises

**Parallel code is slower than sequential for small inputs**
: Each parallel operation pays a fork/join cost of tens of microseconds; see [measured results](performance/results.md). Use larger inputs or a coarser `grain`, or the sequential policy.

**High CPU usage right after parallel work finishes**
: Idle workers spin briefly before sleeping to reduce wake-up latency (`ThreadPoolOptions::spin_iterations`, default 4096). Set it to 0 for minimum idle CPU use.

**Timings vary a lot between runs**
: Check the coefficient of variation (CV) in AtlasBench output. Close other applications, fix CPU frequency scaling where possible, and increase repetitions.
