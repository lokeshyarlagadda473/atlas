# Compiler warnings, hardening, and sanitizer configuration shared by every
# Atlas target. Call atlas_configure_target(<target>) on each target.

include_guard(GLOBAL)

function(atlas_configure_target target)
  if(ATLAS_MARCH_NATIVE)
    if(MSVC)
      target_compile_options(${target} PRIVATE /arch:AVX2)
    else()
      target_compile_options(${target} PRIVATE -march=native)
    endif()
  endif()
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8 /Zc:__cplusplus /EHsc
      # C4324: "structure was padded due to alignment specifier" - the padding
      # is the purpose of alignas(cache_line_size) (false-sharing avoidance).
      /wd4324)
    if(ATLAS_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE /WX)
    endif()
    if(ATLAS_ENABLE_HARDENING)
      target_compile_options(${target} PRIVATE /GS /guard:cf)
      get_target_property(_type ${target} TYPE)
      if(_type STREQUAL "EXECUTABLE" OR _type STREQUAL "SHARED_LIBRARY")
        target_link_options(${target} PRIVATE /guard:cf)
      endif()
    endif()
  else()
    target_compile_options(${target} PRIVATE
      -Wall -Wextra -Wpedantic -Wshadow -Wnon-virtual-dtor -Wold-style-cast
      -Wcast-align -Woverloaded-virtual -Wconversion -Wsign-conversion -Wdouble-promotion
      -Wformat=2 -Wimplicit-fallthrough
      # Designated initializers intentionally omit defaulted members.
      -Wno-missing-field-initializers)
    if(ATLAS_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
    if(ATLAS_ENABLE_HARDENING AND NOT WIN32)
      target_compile_options(${target} PRIVATE -fstack-protector-strong)
      # _FORTIFY_SOURCE requires optimization; only enable it for optimized configs.
      target_compile_definitions(${target} PRIVATE
        $<$<CONFIG:Release,RelWithDebInfo,MinSizeRel>:_FORTIFY_SOURCE=2>)
    endif()
  endif()

  if(ATLAS_SANITIZER)
    if(MSVC)
      if(ATLAS_SANITIZER STREQUAL "address")
        target_compile_options(${target} PRIVATE /fsanitize=address)
      else()
        message(FATAL_ERROR "MSVC supports only ATLAS_SANITIZER=address")
      endif()
    else()
      target_compile_options(${target} PRIVATE -fsanitize=${ATLAS_SANITIZER} -fno-omit-frame-pointer -g)
      target_link_options(${target} PRIVATE -fsanitize=${ATLAS_SANITIZER})
      if(ATLAS_SANITIZER MATCHES "undefined")
        target_compile_options(${target} PRIVATE -fno-sanitize-recover=undefined)
      endif()
    endif()
  endif()
endfunction()

# Helper used by src/*/CMakeLists.txt to declare an Atlas component library.
#   atlas_add_component(<name> SOURCES ... DEPENDS ...)
# creates target atlas_<name>, alias Atlas::<name>, and export name <name>.
function(atlas_add_component name)
  cmake_parse_arguments(ARG "" "" "SOURCES;DEPENDS" ${ARGN})
  set(target atlas_${name})
  add_library(${target} ${ARG_SOURCES})
  add_library(Atlas::${name} ALIAS ${target})
  set_target_properties(${target} PROPERTIES
    EXPORT_NAME ${name}
    OUTPUT_NAME atlas_${name}
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    POSITION_INDEPENDENT_CODE ON)
  target_compile_features(${target} PUBLIC cxx_std_20)
  target_include_directories(${target} PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
  if(ARG_DEPENDS)
    target_link_libraries(${target} PUBLIC ${ARG_DEPENDS})
  endif()
  atlas_configure_target(${target})
  set_property(GLOBAL APPEND PROPERTY ATLAS_COMPONENT_TARGETS ${target})
endfunction()
