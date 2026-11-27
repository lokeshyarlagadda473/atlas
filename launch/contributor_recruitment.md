# DRAFT — Call for contributors

*Draft for owner review. Not posted.*

---

**Atlas is looking for its first contributors**

Atlas (https://github.com/lokeshyarlagadda473/atlas) is a young C++20 parallel-computing library (v0.1.0). It is tested on Linux, macOS and Windows with sanitizers and fuzzing, and it publishes its benchmark data, including where it is slower than oneTBB, Eigen and OpenBLAS.

We are looking for people who enjoy one of these:

- **Performance detective work.** Atlas's task-spawn and fork–join times grow with the thread count; oneTBB is 2–6× faster on these micro-benchmarks. Why? Profiling, a hypothesis and a measured fix would be a great first contribution.
- **Platforms.** Build and test on systems CI does not cover (ARM Linux, FreeBSD, older compilers) and report or fix what breaks.
- **Numerical kernels.** A faster GEMM micro-kernel; more preconditioners; float support.
- **Documentation and examples.** Make the tutorials clearer for someone who has never seen Atlas.
- **Benchmark replication.** Run the comparison suite or the E2 experiment on your machine and share the raw results.

How to start: <link to docs/community/first_contributions.md>. Every pull request gets a review; CI runs the full matrix; contributions keep their authorship.

What we cannot offer: payment, or a large existing community — you would be among the first.
