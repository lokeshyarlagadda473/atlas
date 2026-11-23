# AtlasBench: framework library, workloads, and the atlas-bench driver.

add_library(atlasbench STATIC
  framework/src/runner.cpp
  runtime/runtime_benchmarks.cpp
  memory/memory_benchmarks.cpp
  numerical/numerical_benchmarks.cpp
  graph/graph_benchmarks.cpp)
target_include_directories(atlasbench PUBLIC framework/include)
target_link_libraries(atlasbench PUBLIC Atlas::atlas)
atlas_configure_target(atlasbench)

add_executable(atlas-bench framework/src/main.cpp)
target_link_libraries(atlas-bench PRIVATE atlasbench)
atlas_configure_target(atlas-bench)

if(ATLAS_BUILD_TESTS)
  # Smoke test: every benchmark runs once at the smallest size and verifies.
  add_test(NAME benchmark.smoke
    COMMAND atlas-bench --sizes small --threads 2 --warmup 0 --repetitions 1 --quiet
            --out ${CMAKE_CURRENT_BINARY_DIR}/smoke_results)
  set_tests_properties(benchmark.smoke PROPERTIES LABELS benchmarks TIMEOUT 600)
  add_test(NAME benchmark.list COMMAND atlas-bench --list)
  set_tests_properties(benchmark.list PROPERTIES LABELS benchmarks)
endif()
