# Consuming an installed Atlas

```sh
# 1. Install Atlas somewhere (from the Atlas source tree):
cmake --preset release && cmake --build --preset release
cmake --install build/release --prefix /path/to/atlas-install

# 2. Build this project against it:
cmake -S examples/consumer -B build-consumer -DCMAKE_PREFIX_PATH=/path/to/atlas-install
cmake --build build-consumer
./build-consumer/consumer      # exit status 0 = all results correct
```

`find_package(Atlas 0.1 REQUIRED COMPONENTS runtime compute graph)` provides the
imported target `Atlas::atlas` (and per-module targets). CI builds and runs this
exact directory against a fresh install (`scripts/test/install_test.py`).
