// Command-line driver shared by atlas-bench and atlas-compare.

#include <filesystem>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "atlas/core/config.hpp"
#include "atlas/core/error.hpp"
#include "atlasbench/benchmark.hpp"

namespace {

void usage() {
  std::cout <<
      R"(Usage: atlas-bench [options]

  --list                 List benchmarks with descriptions and exit
  --config FILE          Read settings from a config file (CLI overrides it)
  --filter TEXT          Only run benchmarks whose name contains TEXT
  --sizes a,b            Size labels: small, medium, large (default: medium)
  --threads 1,2,4        Thread counts for parallel benchmarks
                         (default: powers of two up to hardware concurrency)
  --schedulers ws,central  Thread-pool schedulers (default: ws)
  --warmup N             Unmeasured runs per instance (default: 2)
  --repetitions N        Measured runs per instance (default: 10)
  --out DIR              Output directory (default: benchmark_results)
  --label TEXT           Label stored in result metadata
  --no-csv / --no-json   Disable an output format
  --quiet                Do not print per-instance lines

Exit status: 0 on success, 2 if any benchmark failed verification or threw.
)";
}

}  // namespace

int atlasbench::cli_main(int argc, char** argv, void (*registrar)(Registry&)) {
  using namespace atlasbench;
  try {
    Registry registry;
    registrar(registry);
    Settings settings;
    std::vector<std::string> args(argv + 1, argv + argc);

    // Config file first, so that command-line flags override it.
    for (std::size_t i = 0; i + 1 < args.size(); ++i) {
      if (args[i] == "--config") {
        auto cfg = atlas::Config::load_file(args[i + 1]);
        if (!cfg) {
          std::cerr << "atlas-bench: " << cfg.error().describe() << '\n';
          return 1;
        }
        settings.apply(cfg.value());
      }
    }

    atlas::Config cli;
    bool list = false;
    for (std::size_t i = 0; i < args.size(); ++i) {
      const std::string& a = args[i];
      auto next = [&]() -> std::string {
        if (i + 1 >= args.size()) {
          throw atlas::AtlasError(atlas::ErrorCode::invalid_argument, "missing value for " + a);
        }
        return args[++i];
      };
      if (a == "--help" || a == "-h") {
        usage();
        return 0;
      } else if (a == "--list") {
        list = true;
      } else if (a == "--config") {
        ++i;
      } else if (a == "--filter") {
        cli.set("filter", next());
      } else if (a == "--sizes") {
        cli.set("sizes", next());
      } else if (a == "--threads") {
        cli.set("threads", next());
      } else if (a == "--schedulers") {
        cli.set("schedulers", next());
      } else if (a == "--warmup") {
        cli.set("warmup", next());
      } else if (a == "--repetitions") {
        cli.set("repetitions", next());
      } else if (a == "--out") {
        cli.set("output_dir", next());
      } else if (a == "--label") {
        cli.set("label", next());
      } else if (a == "--no-csv") {
        settings.write_csv = false;
      } else if (a == "--no-json") {
        settings.write_json = false;
      } else if (a == "--quiet") {
        settings.quiet = true;
      } else {
        std::cerr << "atlas-bench: unknown option '" << a << "'\n";
        usage();
        return 1;
      }
    }
    settings.apply(cli);

    if (list) {
      for (const Spec& s : registry.specs()) {
        std::cout << s.name << "  [" << s.group << (s.parallel ? ", parallel" : ", sequential")
                  << "]\n"
                  << "    measures:    " << s.description << "\n"
                  << "    methodology: " << s.methodology << "\n"
                  << "    baseline:    " << s.baseline << "\n"
                  << "    limitations: " << s.limitations << "\n    sizes:      ";
        for (const auto& [label, n] : s.sizes)
          std::cout << ' ' << label << '=' << n;
        std::cout << "\n\n";
      }
      for (const auto& u : unavailable()) {
        std::cout << "NOT AVAILABLE: " << u.what << " - " << u.reason << "\n";
      }
      return 0;
    }

    const auto results = run(registry, settings);
    if (results.empty()) {
      std::cerr << "atlas-bench: no benchmark matched the selection\n";
      return 1;
    }
    std::filesystem::create_directories(settings.output_dir);
    const std::filesystem::path dir(settings.output_dir);
    if (settings.write_csv)
      write_csv((dir / "results.csv").string(), results);
    if (settings.write_json)
      write_json((dir / "results.json").string(), settings, results);
    std::cout << "wrote " << results.size() << " results to " << dir.string() << '\n';
    for (const auto& r : results) {
      if (!r.verified) {
        std::cerr << "atlas-bench: " << r.name << " failed verification"
                  << (r.error.empty() ? "" : ": " + r.error) << '\n';
        return 2;
      }
    }
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "atlas-bench: " << e.what() << '\n';
    return 1;
  }
}
