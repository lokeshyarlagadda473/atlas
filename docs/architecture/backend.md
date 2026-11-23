# Backend architecture

Source: `include/atlas/backend/backend.hpp`, `src/backend/backend.cpp`.

## Current state (v0.1.0)

- `Backend` is an abstract interface: `device_info()`, `allocate(bytes, alignment)`, `deallocate(p)`, `parallel_for(n, body(b, e))`, `synchronize()`.
- `CpuBackend` implements it on an owned `ThreadPool` and aligned host memory.
- `available_backends()` returns `{cpu}`. `create_backend(DeviceKind::cuda | hip)` returns `ErrorCode::unsupported`; this is tested.

**No GPU backend exists.** `DeviceKind::cuda` and `DeviceKind::hip` are enumerated so that calling code can ask for them and handle `unsupported` today.

## Requirements for a future GPU backend

| Requirement | Reason |
|---|---|
| Separate host and device memory spaces | `allocate` would return device pointers. Kernels taking `std::span` over host memory cannot run on them, so device-aware containers or explicit copies (`copy_to_device`/`copy_to_host`) must be added. |
| Asynchronous execution | `parallel_for` would enqueue on a stream. `synchronize()` already exists as the completion point. |
| Kernel bodies compiled for the device | `std::function` cannot be launched on a GPU. The device path needs template entry points (CUDA `__device__` lambdas, HIP, or SYCL) behind the interface. |
| Build integration | an `ATLAS_ENABLE_CUDA` option with `enable_language(CUDA)`, kept optional so CPU-only builds need no GPU toolchain |
| Testing | CI runners with GPUs, or emulation; until then a GPU backend must not be advertised as supported |

## Proposed path

1. Add a device buffer type with explicit transfers, implemented for CPU first, plus tests.
2. Add templated launch functions (`backend::launch<Kernel>`) alongside the type-erased interface.
3. Implement a CUDA backend for a small set of kernels (axpy, dot, CSR SpMV) and validate against the CPU results.
4. Extend AtlasBench with device timings, including transfer costs.

None of these steps has been started.
