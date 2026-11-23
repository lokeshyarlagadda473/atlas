# API conventions

1. **Namespaces**: `atlas` (core), `atlas::runtime`, `atlas::memory`, `atlas::compute`, `atlas::graph`, `atlas::profiling`, `atlas::backend`; AtlasBench uses `atlasbench`.
2. **Execution policy first**: data-parallel functions take `const runtime::ExecutionPolicy&` as their first parameter. `seq` is always valid.
3. **Inputs before outputs**: `spmv(policy, A, x, y)` writes `y`. Output spans must already have the right size; mismatches throw `dimension_mismatch`.
4. **Errors**: follow [ADR-0004](../architecture/decisions/0004-error-model.md). Error messages name the function and the offending values.
5. **Options structs**: configurable algorithms take a `struct XxxOptions` with defaulted members, designed for designated initializers: `{.relative_tolerance = 1e-10}`. Keep member order stable, since designated initializers must follow declaration order.
6. **Result structs**: return rich outcome structs (`SolverReport`, `PageRankResult`, `GraphRunReport`) rather than out-parameters.
7. **Indices**: `std::size_t` for array/matrix indices; `graph::vertex_t` (32-bit) for vertex ids.
8. **Ownership**: types named `*Operator`, `*View`, and `ExecutionPolicy` are non-owning; their documentation states what must outlive them.
9. **Determinism**: a parallel function that can be deterministic must be, and must document it. Otherwise it must state that it is not.
10. **Complexity**: every public algorithm states its work complexity in its header comment.
11. **Stability**: before 1.0, minor versions may break APIs, and every break is listed under *Changed* in `CHANGELOG.md`.
