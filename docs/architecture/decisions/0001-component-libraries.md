# ADR-0001: Component libraries with an acyclic dependency graph

- Status: Accepted
- Date: 2026-11-22

## Context

Atlas spans unrelated concerns: runtime, memory, numerics, graphs and profiling. Users often need only part of it, and contributors need clear module boundaries.

## Decision

Build one static (or shared) library per module: `atlas_core`, `atlas_memory`, `atlas_runtime`, `atlas_profiling`, `atlas_compute`, `atlas_graph`, `atlas_backend`. Each library links only its declared dependencies. Export them as `Atlas::<module>`, plus an umbrella interface target `Atlas::atlas`. Public headers live under `include/atlas/<module>/`.

## Consequences

- An undeclared cross-module dependency produces link errors, so boundaries are enforced mechanically.
- Users can link `Atlas::runtime` without pulling in compute or graph.
- Adding a module means adding one `atlas_add_component(...)` call.
- Mutual dependencies are impossible; shared types must move down into `core`.

## Alternatives considered

- A single monolithic library: simpler, but boundaries erode silently.
- Header-only: long compile times for numerical code, and the private implementation details (thread-pool internals) would be exposed.
