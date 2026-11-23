# Install rules and CMake package export (find_package(Atlas)).

include_guard(GLOBAL)
include(CMakePackageConfigHelpers)

get_property(_atlas_targets GLOBAL PROPERTY ATLAS_COMPONENT_TARGETS)

install(TARGETS ${_atlas_targets} atlas
  EXPORT AtlasTargets
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(DIRECTORY "${PROJECT_SOURCE_DIR}/include/atlas"
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  FILES_MATCHING PATTERN "*.hpp")

install(FILES "${PROJECT_BINARY_DIR}/include/atlas/core/version.hpp"
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/atlas/core)

set(ATLAS_CMAKE_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/Atlas)

install(EXPORT AtlasTargets
  FILE AtlasTargets.cmake
  NAMESPACE Atlas::
  DESTINATION ${ATLAS_CMAKE_INSTALL_DIR})

configure_package_config_file(
  "${PROJECT_SOURCE_DIR}/cmake/AtlasConfig.cmake.in"
  "${PROJECT_BINARY_DIR}/AtlasConfig.cmake"
  INSTALL_DESTINATION ${ATLAS_CMAKE_INSTALL_DIR})

# 0.x releases make no compatibility promise across minor versions.
write_basic_package_version_file(
  "${PROJECT_BINARY_DIR}/AtlasConfigVersion.cmake"
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMinorVersion)

install(FILES
  "${PROJECT_BINARY_DIR}/AtlasConfig.cmake"
  "${PROJECT_BINARY_DIR}/AtlasConfigVersion.cmake"
  DESTINATION ${ATLAS_CMAKE_INSTALL_DIR})

install(FILES LICENSE README.md CHANGELOG.md
  DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/atlas)
