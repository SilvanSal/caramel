---
id: S-001
citation: "The Lanczos iteration (symmetric Lanczos algorithm) — standard numerical-linear-algebra result (G. H. Golub & C. F. Van Loan, Matrix Computations, 4th ed., ch. 10; Trefethen & Bau, Numerical Linear Algebra, Lecture 36). Faithful transcription."
integrity: green
source_format: html
extraction_confidence: high
locator_ambiguity: false
human_checked: true
human_check_reason: "Standard Lanczos algorithm transcribed and checked by hand."
---

# The symmetric Lanczos iteration

Given a real symmetric matrix A and a starting vector b, the Lanczos iteration builds an orthonormal
basis of the Krylov subspace by a three-term recurrence. The first basis vector is the normalized
starting vector,

    q_1 = b / ||b||.

Then for j = 1, 2, ..., m the iteration computes

    v      = A q_j
    alpha_j = q_j^T v
    v      = v - alpha_j q_j - beta_j q_{j-1}      (with beta_1 q_0 = 0 on the first step)
    beta_{j+1} = ||v||
    q_{j+1}    = v / beta_{j+1}.

The vectors q_1, q_2, ..., q_{m+1} are orthonormal: q_i^T q_k = 0 for i != k and q_i^T q_i = 1. They
are assembled as the columns of the output matrix Q, so Q has orthonormal columns. In exact
arithmetic the recurrence is self-orthogonalizing; the coefficients alpha_j and beta_j are the
diagonal and off-diagonal entries of the tridiagonal projection of A.
