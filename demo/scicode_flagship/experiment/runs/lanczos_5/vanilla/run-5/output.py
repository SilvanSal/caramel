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
    
    # Initialize
    beta = np.linalg.norm(b)
    Q[:, 0] = b / beta
    
    # Previous vector for recurrence
    q_prev = np.zeros(M)
    q_curr = Q[:, 0].copy()
    
    for j in range(m):
        # Compute A * q_j
        v = A @ q_curr
        
        # Orthogonalize against previous vector
        if j > 0:
            v = v - beta * q_prev
        
        # Compute alpha
        alpha = np.dot(q_curr, v)
        v = v - alpha * q_curr
        
        # Full reorthogonalization for numerical stability
        for i in range(j + 1):
            v = v - np.dot(Q[:, i], v) * Q[:, i]
        
        beta = np.linalg.norm(v)
        
        if beta < 1e-14:
            # Breakdown: fill remaining columns with zeros and return
            break
        
        q_prev = q_curr.copy()
        q_curr = v / beta
        Q[:, j + 1] = q_curr
    
    return Q
