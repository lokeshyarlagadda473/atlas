# Atlas evaluation task (about 60–90 minutes)

Thank you for trying Atlas. **We want to learn where it is confusing or broken**, so please do this on your own, without help from the Atlas maintainer. If you get stuck, write down exactly where, try for up to 30 more minutes, then stop and report. Getting stuck is a useful result.

Please note the clock time at the start of each step.

## What you need

| | Requirement |
|---|---|
| Compiler | A C++20 compiler. Tested in CI: GCC 13, Clang 18, Apple Clang (macOS 15), MSVC 2022. Expected to work: GCC 11+, Clang 15+ |
| Build tool | CMake ≥ 3.21, plus Ninja, Make or Visual Studio |
| Other | git and an internet connection (CMake downloads Atlas) |

Quick install hints, if you don't have these yet:

- **Windows:** Visual Studio 2022 with "Desktop development with C++" (includes CMake), or MSYS2 UCRT64 (`pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja`).
- **Linux:** e.g. `sudo apt install g++ cmake ninja-build git` (Ubuntu 22.04 or newer).
- **macOS:** `xcode-select --install`, then `brew install cmake ninja`.

## Step 1: Find Atlas

Open https://github.com/lokeshyarlagadda473/atlas, or search for it if you prefer. Skim the README for at most 5 minutes. **Record:** how you found it, and in one sentence, what you think Atlas is for.

## Step 2: Create a project that uses Atlas

Make an empty folder `atlas-eval/` containing two files.

`CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.21)
project(atlas_eval LANGUAGES CXX)
include(FetchContent)
FetchContent_Declare(atlas
  GIT_REPOSITORY https://github.com/lokeshyarlagadda473/atlas.git
  GIT_TAG        v0.1.0
  GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(atlas)
add_executable(eval main.cpp)
target_link_libraries(eval PRIVATE Atlas::atlas)
target_compile_features(eval PRIVATE cxx_std_20)
```

`main.cpp`: copy the contents of [`examples/consumer/main.cpp`](https://github.com/lokeshyarlagadda473/atlas/blob/v0.1.0/examples/consumer/main.cpp) from the repository.

(If you'd rather build and install Atlas first and use `find_package(Atlas)`, that is fine; follow the installation guide in the docs and record that you did.)

## Step 3: Build and run

From inside `atlas-eval/`:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Then run the program:

- **Windows (Visual Studio):** `build\Release\eval.exe`
- **Windows (MSYS2 / Ninja):** `build\eval.exe`
- **Linux / macOS:** `./build/eval`

You should see one line starting with `Atlas 0.1.0:`, and the program should exit with status 0. **Record:** minutes from the start of step 2 to this point (*time to first successful build*), and every error you hit, copied exactly.

## Step 4: Make it do something of your own

Pick **one** task. Use the documentation at https://lokeshyarlagadda473.github.io/atlas/ and the headers; don't ask the maintainer.

- **(a) Parallel reduction.** Compute the sum of `i*i` for `i` in `[0, 10'000'000)` with `atlas::runtime::parallel_reduce`, using a pool with 1, 2 and 4 threads. Print the three results and the time for each. Are the results identical? Is it faster than a plain loop?
- **(b) Sparse solve.** Solve the 2-D Poisson system from `atlas::compute::poisson_2d(n, n)` for `n = 64, 128, 256` with conjugate gradients. Print iterations, convergence and the time. Does the solution change when you change the thread count?
- **(c) Graph search.** Build a graph from `atlas::graph::make_rmat(...)` (scale 14–16) and run `atlas::graph::bfs` from vertex 0. Print how many vertices are reachable and the time.

**Record:** minutes from the start of step 4 until your program printed a result you believe (*time to first useful output*), and what you had to look up.

## Step 5: Report

Fill in the feedback form (`evaluator_feedback.md`, or the "Evaluator report" issue form on GitHub). Honest criticism is the most useful thing you can send.

Your report is kept private unless you choose to file it as a public issue. Nothing you write is published with your name unless you explicitly agree.
