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
    # Initialize Q to store m+1 Lanczos vectors
    Q = np.zeros((M, m + 1))
    
    # Step 1: Normalize the starting vector b to obtain q_1
    # cite: [task, S-001#p3]
    beta = np.linalg.norm(b)
    if beta == 0:
        # If b is the zero vector, we cannot proceed; return empty or zero Q
        return Q
    q_prev = np.zeros(M)  # q_0 = 0 (convention) -- cite: [S-001#p2]
    q_curr = b / beta     # q_1 with unit norm -- cite: [task, S-001#p3]
    Q[:, 0] = q_curr
    
    # Step 2: beta_1 = 0 (consistent with beta_1 q_0 = 0) -- cite: [S-001#p2]
    beta_j = 0.0
    
    # Step 3: Iterate for j = 1, ..., m -- cite: [task, S-001#p1]
    for j in range(m):
        # Step 4: v = A q_j -- cite: [S-001#p1]
        v = A @ q_curr
        
        # Step 5: alpha_j = q_j^T v -- cite: [S-001#p5]
        alpha_j = np.dot(q_curr, v)
        
        # Step 6: v = v - alpha_j q_j - beta_j q_{j-1} -- cite: [S-001#p2]
        v = v - alpha_j * q_curr - beta_j * q_prev
        
        # Step 7: If j < m, compute beta_{j+1} and q_{j+1}
        # The loop runs m times, computing q_{j+1} for j = 0,...,m-1
        # (which corresponds to original indices j = 1,...,m)
        beta_next = np.linalg.norm(v)
        
        if beta_next == 0:
            # Early termination if invariant subspace is exhausted
            # Fill remaining columns with zeros (or truncate Q)
            # For simplicity, we leave them as zeros.
            break
        
        q_next = v / beta_next  # q_{j+1} -- cite: [S-001#p2, S-001#p5]
        
        # Store q_{j+1} in Q at column j+1 -- cite: [S-001#p4]
        Q[:, j + 1] = q_next
        
        # Update for next iteration
        q_prev = q_curr
        q_curr = q_next
        beta_j = beta_next
    
    # Step 9: Return Q as M x (m+1) with orthonormal columns
    # cite: [task, S-001#p3, S-001#p4]
    return Q
