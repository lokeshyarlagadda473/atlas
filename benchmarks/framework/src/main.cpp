// atlas-bench: command-line driver for the built-in AtlasBench workloads.

#include "atlasbench/benchmark.hpp"

int main(int argc, char** argv) {
  return atlasbench::cli_main(
      argc, argv, [](atlasbench::Registry& registry) { atlasbench::register_all(registry); });
}
