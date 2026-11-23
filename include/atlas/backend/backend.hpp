#pragma once

/// @file backend.hpp
/// Execution backend abstraction. Atlas v0.1 implements only the CPU
/// backend; requesting any other device kind returns ErrorCode::unsupported.
/// The interface is deliberately small so a future CUDA/HIP backend can map
/// allocate/deallocate to device memory and parallel_for to kernel launches.

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "atlas/core/result.hpp"
#include "atlas/runtime/thread_pool.hpp"

namespace atlas::backend {

enum class DeviceKind { cpu, cuda, hip };

[[nodiscard]] std::string_view to_string(DeviceKind kind) noexcept;

struct DeviceInfo {
  DeviceKind kind = DeviceKind::cpu;
  std::string name;
  std::size_t compute_units = 0;
  std::uint64_t memory_bytes = 0;
};

class Backend {
 public:
  virtual ~Backend() = default;
  [[nodiscard]] virtual DeviceInfo device_info() const = 0;
  [[nodiscard]] virtual void* allocate(std::size_t bytes, std::size_t alignment) = 0;
  virtual void deallocate(void* p) noexcept = 0;
  /// Executes body(b, e) over disjoint chunks covering [0, n); returns
  /// after all chunks complete (synchronous in v0.1).
  virtual void parallel_for(std::size_t n,
                            const std::function<void(std::size_t, std::size_t)>& body) = 0;
  virtual void synchronize() = 0;
};

/// CPU backend running on an owned ThreadPool.
class CpuBackend final : public Backend {
 public:
  explicit CpuBackend(runtime::ThreadPoolOptions options = {});
  [[nodiscard]] DeviceInfo device_info() const override;
  [[nodiscard]] void* allocate(std::size_t bytes, std::size_t alignment) override;
  void deallocate(void* p) noexcept override;
  void parallel_for(std::size_t n,
                    const std::function<void(std::size_t, std::size_t)>& body) override;
  void synchronize() override {}
  [[nodiscard]] runtime::ThreadPool& pool() noexcept { return pool_; }

 private:
  runtime::ThreadPool pool_;
};

/// Device kinds compiled into this build ({cpu} in v0.1).
[[nodiscard]] std::vector<DeviceKind> available_backends();

/// Creates a backend, or ErrorCode::unsupported for unavailable kinds.
[[nodiscard]] Result<std::unique_ptr<Backend>> create_backend(DeviceKind kind);

}  // namespace atlas::backend
