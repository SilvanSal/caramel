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
    # Initialize Q to store Lanczos vectors; will have m+1 columns (C-001#p4)
    Q = np.zeros((M, m + 1))
    
    # Step 1: Normalize starting vector b to obtain q_1 (C-001#p3)
    # q_0 = 0 is assumed as convention (C-001#p2)
    beta = 0.0
    q_prev = np.zeros(M)  # q_0
    
    # q_1 = b / ||b||_2 (C-001#p3)
    q_curr = b / np.linalg.norm(b)
    Q[:, 0] = q_curr
    
    # Steps 3-7: Lanczos iteration for j = 1, ..., m (C-001#p1)
    for j in range(m):
        # Step 4: v = A q_j (C-001#p1)
        v = A @ q_curr
        
        # Step 5: alpha_j = q_j^T v (C-001#p5)
        alpha = np.dot(q_curr, v)
        
        # Step 6: v = v - alpha_j q_j - beta_j q_{j-1} (C-001#p2)
        # beta_1 q_0 = 0 on first step by convention
        v = v - alpha * q_curr - beta * q_prev
        
        # Step 7: If j < m, compute beta_{j+1} and q_{j+1} (C-001#p2, C-001#p5)
        if j < m:
            beta_new = np.linalg.norm(v)
            if beta_new != 0:
                q_next = v / beta_new
            else:
                # Early termination if invariant subspace found
                # Truncate Q and return
                return Q[:, :j+1]
            
            # Store q_{j+1} as the next column of Q (C-001#p4)
            Q[:, j + 1] = q_next
            
            # Update for next iteration
            q_prev = q_curr
            q_curr = q_next
            beta = beta_new
    
    # Step 9: Return Q as M x (m+1) with orthonormal columns (C-001#p3, C-001#p4)
    return Q
