# Frequently asked questions

For build and runtime problems, see the existing [troubleshooting guide](troubleshooting.md).

## What problem does Atlas solve?

Atlas is a C++20 and Python library for parallel computing where sums and dot products should give the same result regardless of how many threads are used. That makes results easier to reproduce and test.

## Which languages can I use?

The core library is C++20, with Python bindings in the `python/` directory. Check the installation documentation for the supported compiler and Python versions for the release you use.

## How do I add Atlas to a CMake project?

Use CMake FetchContent or an installed package, as shown in the README and installation documentation. Pin a release tag or commit in your project so builds stay reproducible.

## Why do results differ between thread counts in my own code?

Floating point addition is not associative, so changing the order of partial sums can change the final result. Use the deterministic Atlas operations for reductions where repeatability matters, and avoid mixing them with unordered reductions in the same calculation.

## How should I report a reproducibility problem?

Include a minimal example, the input size, thread counts tested, compiler and version, operating system, CPU model and the differing results. Note whether the difference appears in C++, Python or both.

## Where should I ask questions?

Search existing issues and the documentation first. If you open a new issue, include the Atlas version or commit, your environment, steps to reproduce, expected behaviour and actual behaviour.
