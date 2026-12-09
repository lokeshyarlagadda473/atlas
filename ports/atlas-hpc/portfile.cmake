vcpkg_from_github(
  OUT_SOURCE_PATH SOURCE_PATH
  REPO lokeshyarlagadda473/atlas
  REF "v${VERSION}"
  SHA512 bc02394db67ba84696874c7f598d2315df627e93561d10da710d4c020b9c34b5d329c03adb441dc90c11e1853c4e2728edf2784266e28d0c5f3e500f3518608e
  HEAD_REF main
)

vcpkg_check_linkage(ONLY_STATIC_LIBRARY)

vcpkg_cmake_configure(
  SOURCE_PATH "${SOURCE_PATH}"
  OPTIONS
    -DATLAS_BUILD_TESTS=OFF
    -DATLAS_BUILD_EXAMPLES=OFF
    -DATLAS_BUILD_BENCHMARKS=OFF
    -DATLAS_ENABLE_INSTALL=ON
    -DATLAS_MARCH_NATIVE=OFF
)
vcpkg_cmake_install()
vcpkg_cmake_config_fixup(PACKAGE_NAME Atlas CONFIG_PATH lib/cmake/Atlas)

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include" "${CURRENT_PACKAGES_DIR}/debug/share")
vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE")
file(WRITE "${CURRENT_PACKAGES_DIR}/share/${PORT}/usage" [=[
atlas-hpc provides CMake targets:

  find_package(Atlas CONFIG REQUIRED)
  target_link_libraries(main PRIVATE Atlas::atlas)
]=])
