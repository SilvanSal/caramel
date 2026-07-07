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
    
    # Initialize the first vector
    q0 = np.zeros(M)
    beta0 = np.linalg.norm(b)
    q1 = b / beta0
    
    Q[:, 0] = q1
    
    for j in range(m):
        # Apply the matrix A
        v = A @ Q[:, j]
        
        # Orthogonalize against previous vectors
        if j > 0:
            v = v - beta0 * Q[:, j-1]
        
        alpha = np.dot(Q[:, j], v)
        v = v - alpha * Q[:, j]
        
        # Reorthogonalize (optional but improves stability)
        for k in range(j+1):
            v = v - np.dot(Q[:, k], v) * Q[:, k]
        
        beta = np.linalg.norm(v)
        
        if j < m:
            if beta < 1e-12:
                # If beta is zero, fill remaining columns with random orthogonal vectors
                # but this is a simplified approach
                break
            
            Q[:, j+1] = v / beta
            beta0 = beta
    
    return Q
