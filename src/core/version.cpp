#include "atlas/core/version.hpp"

#include "atlas/core/platform.hpp"

#ifndef ATLAS_GIT_COMMIT
#define ATLAS_GIT_COMMIT "unknown"
#endif
#ifndef ATLAS_BUILD_TYPE
#define ATLAS_BUILD_TYPE "unknown"
#endif
#ifndef ATLAS_SANITIZER_NAME
#define ATLAS_SANITIZER_NAME ""
#endif

namespace atlas {

std::string_view version_string() noexcept {
  return ATLAS_VERSION_STRING;
}

BuildInfo build_info() {
  BuildInfo info;
  info.version = ATLAS_VERSION_STRING;
  info.git_commit = ATLAS_GIT_COMMIT;
  info.build_type = ATLAS_BUILD_TYPE;
  info.compiler = compiler_id();
  info.sanitizer = ATLAS_SANITIZER_NAME;
  info.cxx_standard = static_cast<long>(__cplusplus);
  return info;
}

}  // namespace atlas
