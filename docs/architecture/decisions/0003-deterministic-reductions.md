# ADR-0003: Thread-count-independent reduction partitioning

- Status: Accepted
- Date: 2026-11-22

## Context

Floating-point addition is not associative. If the reduction tree depends on the number of threads, or on which thread finishes first, results change between runs and machines. That complicates debugging, testing and scientific reproducibility.

## Decision

`parallel_reduce` splits `[begin, end)` into partitions whose size depends only on the range length (`default_reduce_grain(n) = max(1024, ⌈n/256⌉)`) or on an explicit grain. It stores each partition's result in its own slot and folds the slots left-to-right on the calling thread. The sequential policy uses the same partitioning. Library kernels raise the grain to a fixed minimum (4096 for vector kernels) and never derive it from the thread count.

## Consequences

- `dot`, `norm2`, CG, GMRES and PageRank give bitwise-identical results for `seq` and any pool size. Tests assert this, and AtlasBench uses it as the correctness check for CG.
- Changing the partition rule changes the low-order bits of results, so it is a behavioural change that must appear in the changelog.
- The partial-results vector costs one allocation of up to 256 values per call.

## Alternatives considered

- Thread-local accumulators combined at the end: faster, but nondeterministic.
- Compensated (Kahan) summation: improves accuracy, not determinism. It may be added as an option later.
