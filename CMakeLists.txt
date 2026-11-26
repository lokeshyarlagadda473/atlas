cmake_minimum_required(VERSION 3.21)

project(Atlas
  VERSION 0.1.0
  DESCRIPTION "Atlas Open High-Performance Computing Infrastructure"
  LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
option(ATLAS_BUILD_TESTS "Build the Atlas test suite" ${PROJECT_IS_TOP_LEVEL})
option(ATLAS_BUILD_STRESS_TESTS "Build the long-running stress tests (opt-in)" OFF)
option(ATLAS_BUILD_COMPARE "Build atlas-compare, the benchmark comparison against external libraries" OFF)
option(ATLAS_MARCH_NATIVE "Compile for the build machine's CPU (-march=native / /arch:AVX2). Binaries are not portable." OFF)
option(ATLAS_BUILD_FUZZERS "Build libFuzzer targets for the parsers (Clang only, opt-in)" OFF)
option(ATLAS_BUILD_EXAMPLES "Build the Atlas examples" ${PROJECT_IS_TOP_LEVEL})
option(ATLAS_BUILD_BENCHMARKS "Build AtlasBench and the benchmark workloads" ${PROJECT_IS_TOP_LEVEL})
option(ATLAS_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(ATLAS_ENABLE_HARDENING "Enable compiler/linker hardening flags where supported" ON)
option(ATLAS_USE_SYSTEM_GTEST "Use an installed GoogleTest instead of fetching a pinned copy" OFF)
option(ATLAS_ENABLE_INSTALL "Generate install rules and the CMake package" ${PROJECT_IS_TOP_LEVEL})
set(ATLAS_SANITIZER "" CACHE STRING
  "Sanitizer instrumentation: empty, address, undefined, address,undefined, or thread")

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(WIN32 AND BUILD_SHARED_LIBS)
  set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(GNUInstallDirs)
include(AtlasCompilerOptions)
include(AtlasVersion)

find_package(Threads REQUIRED)

if(ATLAS_BUILD_FUZZERS)
  # Instrument the library for coverage feedback and memory/UB checking; the
  # fuzz executables add the libFuzzer main (tests/fuzz/CMakeLists.txt).
  add_compile_options(-fsanitize=fuzzer-no-link,address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

# ---------------------------------------------------------------------------
# Libraries
# ---------------------------------------------------------------------------
add_subdirectory(src)

# ---------------------------------------------------------------------------
# Tests, examples, benchmarks
# ---------------------------------------------------------------------------
if(ATLAS_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

if(ATLAS_BUILD_FUZZERS)
  add_subdirectory(tests/fuzz)
endif()

if(ATLAS_BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()

if(ATLAS_BUILD_BENCHMARKS)
  add_subdirectory(benchmarks)
endif()

# ---------------------------------------------------------------------------
# Installation and package export
# ---------------------------------------------------------------------------
if(ATLAS_ENABLE_INSTALL)
  include(AtlasInstall)
endif()

message(STATUS "Atlas ${PROJECT_VERSION} (commit ${ATLAS_GIT_COMMIT})")
message(STATUS "  tests=${ATLAS_BUILD_TESTS} examples=${ATLAS_BUILD_EXAMPLES} "
               "benchmarks=${ATLAS_BUILD_BENCHMARKS} sanitizer='${ATLAS_SANITIZER}'")
