# libFuzzer targets for the input parsers (Clang only; opt-in).
#   cmake -S . -B build/fuzz -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DATLAS_BUILD_FUZZERS=ON \
#         -DATLAS_BUILD_TESTS=OFF -DATLAS_BUILD_EXAMPLES=OFF -DATLAS_BUILD_BENCHMARKS=OFF
#   ./build/fuzz/tests/fuzz/fuzz_matrix_market -max_total_time=300 tests/fuzz/corpus/matrix_market
# The `fuzz` workflow runs each target for a bounded time and uploads any crash.
if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  message(FATAL_ERROR "ATLAS_BUILD_FUZZERS requires Clang (libFuzzer)")
endif()
foreach(_t matrix_market edge_list config)
  add_executable(fuzz_${_t} fuzz_${_t}.cpp)
  target_link_libraries(fuzz_${_t} PRIVATE Atlas::atlas)
  atlas_configure_target(fuzz_${_t})
  target_compile_options(fuzz_${_t} PRIVATE -fsanitize=fuzzer,address,undefined -fno-sanitize-recover=all)
  target_link_options(fuzz_${_t} PRIVATE -fsanitize=fuzzer,address,undefined)
endforeach()
