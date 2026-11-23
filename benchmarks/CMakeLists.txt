# AtlasBench: framework library, workloads, and the atlas-bench driver.

add_library(atlasbench STATIC
  framework/src/runner.cpp
  framework/src/cli.cpp
  runtime/runtime_benchmarks.cpp
  memory/memory_benchmarks.cpp
  numerical/numerical_benchmarks.cpp
  graph/graph_benchmarks.cpp)
target_include_directories(atlasbench PUBLIC framework/include)
target_link_libraries(atlasbench PUBLIC Atlas::atlas)

# Record how the benchmarks were built, so results are interpretable. A
# generated header is used instead of -D definitions: flag strings contain
# spaces and semicolons, which do not survive command-line quoting.
string(TOUPPER "${CMAKE_BUILD_TYPE}" _atlas_bt)
set(ATLAS_BENCH_FLAGS "${CMAKE_CXX_FLAGS} ${CMAKE_CXX_FLAGS_${_atlas_bt}}")
string(STRIP "${ATLAS_BENCH_FLAGS}" ATLAS_BENCH_FLAGS)
set(ATLAS_BENCH_NOTES
  "build_type=${CMAKE_BUILD_TYPE}, march_native=${ATLAS_MARCH_NATIVE}, hardening=${ATLAS_ENABLE_HARDENING}, sanitizer=${ATLAS_SANITIZER}")
foreach(_var ATLAS_BENCH_FLAGS ATLAS_BENCH_NOTES)
  string(REPLACE "\\" "\\\\" ${_var} "${${_var}}")
  string(REPLACE "\"" "\\\"" ${_var} "${${_var}}")
endforeach()
configure_file(framework/include/atlasbench/build_config.hpp.in
  ${CMAKE_CURRENT_BINARY_DIR}/generated/atlasbench/build_config.hpp @ONLY)
target_include_directories(atlasbench PUBLIC ${CMAKE_CURRENT_BINARY_DIR}/generated)
atlas_configure_target(atlasbench)

add_executable(atlas-bench framework/src/main.cpp)
target_link_libraries(atlas-bench PRIVATE atlasbench)
atlas_configure_target(atlas-bench)

if(ATLAS_BUILD_COMPARE)
  add_subdirectory(compare)
endif()

if(ATLAS_BUILD_TESTS)
  # Smoke test: every benchmark runs once at the smallest size and verifies.
  add_test(NAME benchmark.smoke
    COMMAND atlas-bench --sizes small --threads 2 --warmup 0 --repetitions 1 --quiet
            --out ${CMAKE_CURRENT_BINARY_DIR}/smoke_results)
  set_tests_properties(benchmark.smoke PROPERTIES LABELS benchmarks TIMEOUT 600)
  add_test(NAME benchmark.list COMMAND atlas-bench --list)
  set_tests_properties(benchmark.list PROPERTIES LABELS benchmarks)
endif()
