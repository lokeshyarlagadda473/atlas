# A minimal external project that uses an INSTALLED Atlas.
#
#   cmake -S . -B build -DCMAKE_PREFIX_PATH=<atlas install prefix>
#   cmake --build build && ./build/consumer
#
# This directory is deliberately NOT part of Atlas's own build (it is not added
# from the top-level CMakeLists): it must work as a stand-alone project.
cmake_minimum_required(VERSION 3.21)
project(atlas_consumer LANGUAGES CXX)

find_package(Atlas 0.1 REQUIRED COMPONENTS runtime compute graph)

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE Atlas::atlas)
target_compile_features(consumer PRIVATE cxx_std_20)
