# vcpkg overlay port

`ports/atlas-hpc/` is a vcpkg **overlay port** for Atlas (port name `atlas-hpc`, chosen to avoid clashing with other projects called Atlas). It is not yet in the official vcpkg registry; submission is planned after v0.2.0.

```
vcpkg install atlas-hpc --overlay-ports=path/to/atlas/ports
```

Then, in a CMake project configured with the vcpkg toolchain:

```cmake
find_package(Atlas CONFIG REQUIRED)
target_link_libraries(main PRIVATE Atlas::atlas)
```

CI installs the port on Linux and Windows and builds `examples/consumer` against it.
