# Determines the git commit (if building from a git checkout) and generates
# the public version header.

include_guard(GLOBAL)

set(ATLAS_GIT_COMMIT "unknown")
find_package(Git QUIET)
if(GIT_FOUND AND EXISTS "${PROJECT_SOURCE_DIR}/.git")
  execute_process(
    COMMAND "${GIT_EXECUTABLE}" rev-parse --short=12 HEAD
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    OUTPUT_VARIABLE _atlas_commit
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
    RESULT_VARIABLE _atlas_git_result)
  if(_atlas_git_result EQUAL 0 AND _atlas_commit)
    set(ATLAS_GIT_COMMIT "${_atlas_commit}")
  endif()
endif()

configure_file(
  "${PROJECT_SOURCE_DIR}/include/atlas/core/version.hpp.in"
  "${PROJECT_BINARY_DIR}/include/atlas/core/version.hpp"
  @ONLY)
