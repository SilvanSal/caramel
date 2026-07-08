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
    Q = np.zeros((M, m + 1))
    
    # Step 1: Normalize starting vector b to obtain q_1 (cite: [task, S-001#p3])
    beta = np.linalg.norm(b)
    if beta == 0:
        return Q
    Q[:, 0] = b / beta
    
    # Step 2: Initialize q_prev (q_{j-1}) and beta_1 = 0 (cite: [S-001#p2])
    q_prev = np.zeros(M)
    beta = 0.0
    
    # Step 3: Iterate for j = 1, ..., m (cite: [task, S-001#p1])
    for j in range(m):
        q_j = Q[:, j]
        
        # Step 4: Compute v = A q_j (cite: [S-001#p1])
        v = A @ q_j
        
        # Step 5: Compute alpha_j = q_j^T v (cite: [S-001#p5])
        alpha = np.dot(q_j, v)
        
        # Step 6: Update v = v - alpha_j q_j - beta_j q_{j-1} (cite: [S-001#p2])
        v = v - alpha * q_j - beta * q_prev
        
        # Store current q_j as q_prev for next iteration
        q_prev = q_j
        
        # Step 7: If j < m, compute beta_{j+1} and q_{j+1} (cite: [S-001#p2, S-001#p5])
        # We need to compute q_{j+1} for j from 0 to m-1, filling columns 1 to m
        beta = np.linalg.norm(v)
        if beta == 0:
            # Early termination if beta is zero (invariant subspace)
            return Q[:, :j+1]
        
        Q[:, j + 1] = v / beta
    
    # Step 8 & 9: Return Q with m+1 orthonormal columns (cite: [task, S-001#p3, S-001#p4])
    return Q
