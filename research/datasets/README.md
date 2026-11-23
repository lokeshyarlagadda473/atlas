# Datasets

Atlas research currently uses **generated inputs only**:

| Generator | Module | Determinism |
|---|---|---|
| `research.irregular_loop` cost arrays | AtlasBench | `atlas::Rng`, seed 2026 |
| R-MAT, Erdős–Rényi, grid, path, cycle, star graphs | `atlas::graph` | `atlas::Rng`, explicit seed |
| Poisson 1-D/2-D, convection–diffusion, random sparse/dense matrices | `atlas::compute` | `atlas::Rng`, explicit seed |

`atlas::Rng` (xoshiro256**) uses its own bounded integer and floating-point conversions instead of `std::*_distribution`, so a seed produces identical data on every compiler and standard library.

## Using third-party datasets

No third-party datasets are stored or redistributed in this repository. To use one (for example from SuiteSparse or SNAP), check its license and terms of use. Then add a download script in `experiment_scripts/` that fetches it from the original source and verifies a checksum, and record the source, version, license and checksum in this file. Do not commit the data itself.
