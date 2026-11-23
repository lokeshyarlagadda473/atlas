# Component libraries, in dependency order.
#   core      <- (none)
#   memory    <- core
#   runtime   <- core
#   profiling <- core, runtime, memory
#   compute   <- core, runtime, memory
#   graph     <- core, runtime
#   backend   <- core, runtime, memory

atlas_add_component(core
  SOURCES
    core/error.cpp
    core/config.cpp
    core/logging.cpp
    core/platform.cpp
    core/version.cpp
    core/json.cpp
    core/parse.cpp
  DEPENDS Threads::Threads)
target_compile_definitions(atlas_core PRIVATE
  ATLAS_GIT_COMMIT="${ATLAS_GIT_COMMIT}"
  ATLAS_BUILD_TYPE="$<CONFIG>"
  ATLAS_SANITIZER_NAME="${ATLAS_SANITIZER}")

atlas_add_component(memory
  SOURCES
    memory/aligned.cpp
    memory/allocation_stats.cpp
    memory/tracking_resource.cpp
    memory/fixed_block_pool.cpp
    memory/arena.cpp
    memory/buffer_pool.cpp
  DEPENDS Atlas::core)

atlas_add_component(runtime
  SOURCES
    runtime/thread_pool.cpp
    runtime/task_group.cpp
    runtime/task_graph.cpp
  DEPENDS Atlas::core Threads::Threads)

atlas_add_component(profiling
  SOURCES
    profiling/profiler.cpp
    profiling/memory_usage.cpp
    profiling/reports.cpp
  DEPENDS Atlas::core Atlas::runtime Atlas::memory)
if(WIN32)
  target_link_libraries(atlas_profiling PRIVATE psapi)
endif()

atlas_add_component(compute
  SOURCES
    compute/vector_ops.cpp
    compute/dense.cpp
    compute/sparse.cpp
    compute/matrix_market.cpp
    compute/solvers.cpp
    compute/generators.cpp
  DEPENDS Atlas::core Atlas::runtime Atlas::memory)

atlas_add_component(graph
  SOURCES
    graph/graph.cpp
    graph/algorithms.cpp
    graph/generators.cpp
    graph/io.cpp
  DEPENDS Atlas::core Atlas::runtime)

atlas_add_component(backend
  SOURCES
    backend/backend.cpp
  DEPENDS Atlas::core Atlas::runtime Atlas::memory)

# Umbrella target: link Atlas::atlas to get every component.
add_library(atlas INTERFACE)
add_library(Atlas::atlas ALIAS atlas)
set_target_properties(atlas PROPERTIES EXPORT_NAME atlas)
target_link_libraries(atlas INTERFACE
  Atlas::core Atlas::memory Atlas::runtime Atlas::profiling
  Atlas::compute Atlas::graph Atlas::backend)
