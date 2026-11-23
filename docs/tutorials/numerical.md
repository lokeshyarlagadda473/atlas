# Numerical computing tutorial

All functions live in `atlas::compute` and take an `ExecutionPolicy` first (`seq` or a pool). Errors in shapes throw `AtlasError(dimension_mismatch)`.

## Vectors

```cpp
using namespace atlas::compute;
Vector x(n, 1.0), y(n, 2.0);     // cache-line-aligned std::vector<double>
double d = dot(par, x, y);
axpy(par, 0.5, x, y);            // y += 0.5 x
double r = norm2(par, y);
```

## Dense matrices

```cpp
Matrix a = random_dense(384, 384, /*seed=*/1), b = random_dense(384, 384, 2);
Matrix c(384, 384);
gemm(par, a, b, c);                    // C = A B, cache-blocked, parallel over row blocks
gemm_reference(a, b, ref);             // naive triple loop, for validation
double err = max_abs_diff(c, ref);

auto x = solve_dense(Matrix::from_rows({{2, 1}, {1, 3}}), std::vector<double>{3, 5});  // LU
```

`gemm` is a readable blocked implementation. It is not a tuned BLAS.

## Sparse matrices

```cpp
CooMatrix coo(3, 3);
coo.add(0, 0, 4.0);
coo.add(0, 1, -1.0);  // duplicates are allowed and summed
// ...
CsrMatrix a = CsrMatrix::from_coo(coo);     // sorted columns, duplicates summed
CscMatrix c = CscMatrix::from_csr(a);
spmv(par, a, x, y);                         // y = A x, parallel over rows

auto m = read_matrix_market("matrix.mtx");  // Result<CooMatrix>
if (!m) { std::cerr << m.error().describe(); }
```

Generators: `poisson_1d(n)`, `poisson_2d(nx, ny)` (SPD), `convection_diffusion_1d(n, peclet)` (nonsymmetric), `random_sparse(n, nnz_per_row, seed, symmetric, diagonally_dominant)`.

## Iterative solvers

```cpp
CsrMatrix a = poisson_2d(128, 128);
Vector b(a.rows(), 1.0), x(a.rows(), 0.0);           // x = initial guess

SolverReport r = conjugate_gradient(par, CsrOperator(a), b, x,
                                    {.relative_tolerance = 1e-10});
if (r.converged()) { /* r.iterations, r.relative_residual(), r.history */ }

JacobiPreconditioner jacobi(a);
r = conjugate_gradient(par, CsrOperator(a), b, x, {}, &jacobi);   // PCG

r = gmres(par, CsrOperator(a), b, x, {.max_iterations = 5000, .restart = 50});  // general A
```

Convergence test: ‖b − Ax‖₂ ≤ max(relative_tolerance·‖b‖₂, absolute_tolerance). `SolverReport::residual_norm` is the **true** residual recomputed at exit, not the recurrence estimate. Non-convergence is reported through `status` and is never thrown:

| `SolverStatus` | Meaning |
|---|---|
| `converged` | tolerance met (verified with the true residual) |
| `max_iterations_reached` | iteration limit hit |
| `breakdown` | CG found pᵀAp ≤ 0 (A not SPD), or GMRES hit a zero Givens pivot |

Because all reductions are deterministic, `conjugate_gradient(seq, …)` and `conjugate_gradient(par, …)` produce bitwise-identical iterates.

The `poisson_cg` example solves a 16,384-unknown 2-D Poisson system with CG, Jacobi-PCG and GMRES(50).

## Custom operators

Implement `LinearOperator` (rows, cols, apply) to use the solvers with a matrix-free operator, and `Preconditioner` for custom preconditioners.
