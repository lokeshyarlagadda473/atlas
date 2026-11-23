# Numerical subsystem

Source: `include/atlas/compute/*.hpp`, `src/compute/*.cpp`. Precision: `double` only in v0.1.0.

## Data structures

| Type | Layout | Notes |
|---|---|---|
| `Vector` | `aligned_vector<double>` | 64-byte aligned |
| `Matrix` | row-major, aligned storage | unchecked `operator()`, checked `at()` |
| `CooMatrix` | vector of (row, col, value) | builder; bounds-checked `add` |
| `CsrMatrix` | `row_ptr` (n+1), `col_idx`, `values`; `size_t` indices | validated on construction from raw arrays |
| `CscMatrix` | `col_ptr`, `row_idx`, `values` | built from COO or CSR |

COO→CSR/CSC conversion is a counting sort by major index, followed by a stable sort per row/column and summation of duplicates: O(nnz log k), where k is the longest row.

## Kernels and complexity

| Function | Work | Parallelization |
|---|---|---|
| `dot`, `norm2`, `sum`, `norm_inf` | O(n) | `parallel_reduce`, min grain 4096; deterministic |
| `axpy`, `xpby`, `scale`, `fill`, `copy` | O(n) | `parallel_for_range`, min grain 4096 |
| `gemv` | O(mn) | rows |
| `gemm` | O(mnk) | 32-row blocks of C; k and n blocked by 256 |
| `spmv` (CSR) | O(nnz + m) | rows (min 512 per task); each y[i] by one thread |
| `spmv` (CSC) | O(nnz + n) | sequential |
| `solve_dense` | O(n³) | sequential LU with partial pivoting |

## Solvers

**Conjugate Gradient** (preconditioned, standard Hestenes–Stiefel form) for SPD A. Per iteration: one operator application, one preconditioner application, two dot products, one norm, three vector updates. It stops with `breakdown` if pᵀAp ≤ 0 or is non-finite. After the loop the **true** residual is recomputed. If the recurrence claimed convergence but the true residual misses the target, the status is downgraded to `max_iterations_reached`, so drift in the recurrence is never reported as success.

**GMRES(m)**: Arnoldi with modified Gram–Schmidt, Givens rotations on the Hessenberg matrix, back-substitution at the end of each cycle, and right preconditioning (A M⁻¹ u = b, x = M⁻¹ u). With right preconditioning the Givens residual estimate equals the unpreconditioned residual in exact arithmetic. The true residual is recomputed after every restart cycle. `restart` is clamped to n. A tiny subdiagonal (≤ 1e-14·max(1, |h_jj|)) counts as a "happy breakdown": the cycle ends and the restart check decides.

**Jacobi preconditioner**: z = D⁻¹ r. Construction fails if any diagonal entry is zero.

## Numerical stability notes

- Reductions sum each partition left-to-right and combine partitions in a fixed order. They do not use compensated summation, so accuracy is that of ordinary recursive summation within each partition and pairwise-like across partitions.
- MGS orthogonalization can lose orthogonality on ill-conditioned problems. Restarting mitigates this; reorthogonalization is not implemented.
- `solve_dense` reports a singular matrix when a pivot is ≤ n·ε·max|aᵢⱼ|.

## Validation

`tests/numerical/` checks:

- CG on 1-D Poisson converges within n iterations to the LU solution (error < 1e-8).
- An analytic solution (x = 1) is recovered to 1e-9.
- Parallel CG iterates are bitwise equal to the sequential ones, and Jacobi never needs more iterations.
- An indefinite matrix gives `breakdown`.
- GMRES at three restart lengths converges on a nonsymmetric system, and full GMRES matches the LU solution to 1e-10.
- Matrix Market round-trips, symmetric expansion and error paths.
