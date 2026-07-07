# CARAMEL Context

_Rendered by the SciCode apply pass (build_apply.py): the bound claims and their verbatim evidence, synthesized once into a worked, cited implementation recipe. No finding ids._

## Coverage

coverage: complete

coverage_note: The bound claims determine the computation; no unsourced value was needed.

## Worked Recipe

Compute the first m+1 orthonormal Lanczos vectors (as columns of Q) via the Lanczos iteration for a symmetric matrix A and starting vector b.

1. Normalize the starting vector b to obtain the first Lanczos vector: q_0 = 0 (zero vector) is assumed as a convention, and q_1 = b / ||b||_2, so that q_1 has unit norm (q_1^T q_1 = 1), satisfying Claim S-001#p3 orthonormality.  -- cite: [task, S-001#p3]
2. Initialize an empty list or array Q to store the Lanczos vectors; set beta_1 = 0, which is consistent with the convention in Claim S-001#p2 that beta_1 q_0 = 0 on the first step.  -- cite: [S-001#p2]
3. For j = 1, 2, ..., m, perform the following sub-steps to generate q_{j+1} from q_j and q_{j-1} (when j > 1).  -- cite: [task, S-001#p1]
4. Compute v = A q_j, as specified in Claim S-001#p1.  -- cite: [S-001#p1]
5. Compute alpha_j = q_j^T v (this extracts the diagonal entry of the tridiagonal projection of A, as stated in Claim S-001#p5).  -- cite: [S-001#p5]
6. Update v = v - alpha_j q_j - beta_j q_{j-1} (with beta_1 q_0 = 0 on the first step), as given in Claim S-001#p2.  -- cite: [S-001#p2]
7. If j < m, compute beta_{j+1} = ||v||_2 (the norm of the updated v) to serve as the off-diagonal entry for the next iteration, consistent with the tridiagonal projection in Claim S-001#p5. Then compute the next Lanczos vector q_{j+1} = v / beta_{j+1} (if beta_{j+1} != 0; otherwise the iteration terminates early). Set q_j as the stored vector for the next iteration.  -- cite: [S-001#p2, S-001#p5]
8. Append the computed vector q_j (for j=1,...,m) to Q, and also append q_{m+1} (computed in the final iteration) so that Q has m+1 orthonormal columns as columns of the output matrix, per Claim S-001#p4.  -- cite: [S-001#p4]
9. Return Q as a 2D array of size M × (m+1) with orthonormal columns (ensured by the normalization steps and the orthogonality property in exact arithmetic), satisfying Claim S-001#p3.  -- cite: [task, S-001#p3, S-001#p4]

## Delivered Evidence Spans

### S-001#p3

```
The vectors q_1, q_2, ..., q_{m+1} are orthonormal: q_i^T q_k = 0 for i != k and q_i^T q_i = 1.
```

### S-001#p5

```
the coefficients alpha_j and beta_j are the
diagonal and off-diagonal entries of the tridiagonal projection of A.
```

### S-001#p1

```
for j = 1, 2, ..., m the iteration computes

    v      = A q_j
```

### S-001#p2

```
v      = v - alpha_j q_j - beta_j q_{j-1}      (with beta_1 q_0 = 0 on the first step)
```

### S-001#p4

```
They
are assembled as the columns of the output matrix Q, so Q has orthonormal columns.
```

## Cite or Flag

Every formula, convention, and numeric constant in the recipe above is either cited to a reference locator or flagged as an explicit ASSUMPTION. Keep those citations in your code comments. Any value not supplied by a cited claim, the delivered evidence spans, or the task is flagged above -- do not silently choose one.
