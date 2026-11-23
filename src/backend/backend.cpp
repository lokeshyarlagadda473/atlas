#include "atlas/backend/backend.hpp"

#include "atlas/core/platform.hpp"
#include "atlas/core/version.hpp"
#include "atlas/memory/aligned.hpp"
#include "atlas/runtime/parallel.hpp"

namespace atlas::backend {

std::string_view to_string(DeviceKind kind) noexcept {
  switch (kind) {
    case DeviceKind::cpu:
      return "cpu";
    case DeviceKind::cuda:
      return "cuda";
    case DeviceKind::hip:
      return "hip";
  }
  return "unknown";
}

CpuBackend::CpuBackend(runtime::ThreadPoolOptions options) : pool_(options) {}

DeviceInfo CpuBackend::device_info() const {
  const PlatformInfo p = platform_info();
  DeviceInfo info;
  info.kind = DeviceKind::cpu;
  info.name = p.cpu_model;
  info.compute_units = pool_.num_workers();
  info.memory_bytes = p.total_memory_bytes;
  return info;
}

void* CpuBackend::allocate(std::size_t bytes, std::size_t alignment) {
  return memory::aligned_allocate(bytes, alignment);
}

void CpuBackend::deallocate(void* p) noexcept {
  memory::aligned_deallocate(p);
}

void CpuBackend::parallel_for(std::size_t n,
                              const std::function<void(std::size_t, std::size_t)>& body) {
  runtime::parallel_for_range(runtime::ExecutionPolicy(pool_), 0, n, body);
}

std::vector<DeviceKind> available_backends() {
  return {DeviceKind::cpu};
}

Result<std::unique_ptr<Backend>> create_backend(DeviceKind kind) {
  if (kind == DeviceKind::cpu) {
    return std::unique_ptr<Backend>(std::make_unique<CpuBackend>());
  }
  return Error{ErrorCode::unsupported, "backend '" + std::string(to_string(kind)) +
                                           "' is not implemented in Atlas " +
                                           std::string(ATLAS_VERSION_STRING)};
}

}  // namespace atlas::backend
