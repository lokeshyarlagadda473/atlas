# A minimal external project that uses an INSTALLED Atlas.
#
#   cmake -S . -B build -DCMAKE_PREFIX_PATH=<atlas install prefix>
#   cmake --build build && ./build/consumer
#
# This directory is deliberately NOT part of Atlas's own build (it is not added
# from the top-level CMakeLists): it must work as a stand-alone project.
cmake_minimum_required(VERSION 3.21)
project(atlas_consumer LANGUAGES CXX)

# The minimum Atlas version this example expects. Atlas uses SameMinorVersion
# compatibility, so 0.2 accepts any 0.2.z. CI overrides it only while the
# vcpkg overlay port still packages an older release.
set(ATLAS_REQUIRED_VERSION "0.2" CACHE STRING "Atlas version requested by find_package")
find_package(Atlas ${ATLAS_REQUIRED_VERSION} REQUIRED COMPONENTS runtime compute graph)

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE Atlas::atlas)
target_compile_features(consumer PRIVATE cxx_std_20)
