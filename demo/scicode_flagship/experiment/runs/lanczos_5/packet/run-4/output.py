import numpy as np

def lanczos(A, b, m):
    '''Inputs:
    A : Matrix, 2d array of arbitrary size M * M
    b : Vector, 1d array of arbitrary size M * 1
    m : integer, m < M
    Outputs:
    Q : Matrix, 2d array of size M*(m+1)
    '''
    M = A.shape[0]
    # Initialize Q to store the Lanczos vectors; we will have m+1 columns (q_1 ... q_{m+1})
    Q = np.zeros((M, m + 1))
    
    # Step 1: q_0 = 0 (zero vector) is assumed as convention.
    # Normalize the starting vector b to obtain q_1.
    # cite: [task, S-001#p3]
    beta_1 = np.linalg.norm(b)
    if beta_1 == 0:
        # Degenerate case: b is the zero vector; cannot normalize.
        # Return Q with zero columns (or raise) but following recipe we return the zero-initialized Q.
        return Q
    q_prev = np.zeros(M)           # q_0 = 0
    q_curr = b / beta_1            # q_1, unit norm
    Q[:, 0] = q_curr
    
    # Step 2: Initialize beta_1 = 0 for the recurrence convention.
    # cite: [S-001#p2]
    beta = 0.0  # This is beta_j; for j=1, beta_1 = 0, so beta_1 * q_0 = 0.
    
    # Step 3: Iterate for j = 1, 2, ..., m.
    # cite: [task, S-001#p1]
    for j in range(1, m + 1):
        # Step 4: Compute v = A @ q_j
        # cite: [S-001#p1]
        v = A @ q_curr
        
        # Step 5: Compute alpha_j = q_j^T v
        # cite: [S-001#p5]
        alpha = np.dot(q_curr, v)
        
        # Step 6: Update v = v - alpha_j * q_j - beta_j * q_{j-1}
        # cite: [S-001#p2]
        v = v - alpha * q_curr - beta * q_prev
        
        # Step 7: If j < m, compute beta_{j+1} = ||v||_2 and then q_{j+1} = v / beta_{j+1}
        # If beta_{j+1} == 0, early termination; fill remaining columns with zeros.
        # cite: [S-001#p2, S-001#p5]
        if j < m:
            beta = np.linalg.norm(v)
            if beta == 0:
                # Early termination: cannot generate more orthogonal vectors.
                # Keep remaining columns as zeros (already initialized).
                break
            q_next = v / beta
            Q[:, j] = q_next
            # Update for next iteration
            q_prev = q_curr
            q_curr = q_next
        else:
            # For j == m, we still compute the last column q_{m+1}
            # But beta_{m+1} is not needed for further iterations.
            # We just need to store q_{m+1} if possible.
            beta = np.linalg.norm(v)
            if beta != 0:
                q_next = v / beta
                Q[:, j] = q_next
            # If beta == 0, the column remains zero.
            # No further update needed since loop ends.
    
    # Step 8 and 9: Q now has m+1 columns, orthonormal by construction.
    # cite: [S-001#p4, S-001#p3]
    return Q
