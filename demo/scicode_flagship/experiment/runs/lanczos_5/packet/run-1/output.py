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
    # Initialize Q to store the Lanczos vectors; we will have m+1 columns. -- cite: [task, S-001#p4]
    Q = np.zeros((M, m + 1))
    
    # Step 1: Normalize the starting vector b to obtain q_1 (first Lanczos vector). -- cite: [task, S-001#p3]
    # beta_1 = 0, q_0 = 0 as convention. -- cite: [S-001#p2]
    beta = 0.0
    q_prev = np.zeros(M)  # q_0 = 0
    
    # q_1 = b / ||b||_2, ensuring unit norm. -- cite: [S-001#p3]
    q_curr = b / np.linalg.norm(b)
    Q[:, 0] = q_curr
    
    # Step 2: For j = 1, 2, ..., m, generate q_{j+1}. -- cite: [task, S-001#p1]
    for j in range(1, m + 1):
        # Step 3: Compute v = A q_j. -- cite: [S-001#p1]
        v = A @ q_curr
        
        # Step 4: Compute alpha_j = q_j^T v (diagonal entry of tridiagonal projection). -- cite: [S-001#p5]
        alpha = np.dot(q_curr, v)
        
        # Step 5: Update v = v - alpha_j q_j - beta_j q_{j-1}. -- cite: [S-001#p2]
        v = v - alpha * q_curr - beta * q_prev
        
        # Step 6: If j < m, compute beta_{j+1} = ||v||_2 and next Lanczos vector q_{j+1}.
        if j < m:
            beta = np.linalg.norm(v)
            if beta == 0:
                # Early termination if beta is zero; fill remaining columns with zeros.
                # (The iteration cannot proceed further; already orthonormal up to this point.)
                break
            # q_{j+1} = v / beta_{j+1}. -- cite: [S-001#p2]
            q_next = v / beta
            Q[:, j] = q_next
            # Shift vectors for next iteration
            q_prev = q_curr
            q_curr = q_next
        else:
            # j == m, final iteration: we have computed v for q_{m+1}
            # Append q_{m+1} to Q (if beta != 0, it's v/beta; otherwise v is zero vector).
            # Since we broke above if beta==0 for j<m, here we handle j==m case.
            beta = np.linalg.norm(v)
            if beta != 0:
                q_next = v / beta
            else:
                q_next = v  # zero vector
            Q[:, j] = q_next
    
    # Q has m+1 orthonormal columns as required. -- cite: [task, S-001#p3, S-001#p4]
    return Q
