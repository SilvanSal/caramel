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
    
    # Initialize first vector
    q = b / np.linalg.norm(b)
    Q[:, 0] = q
    
    # Initialize beta_0 = 0
    beta_prev = 0.0
    
    for j in range(m):
        # Compute w = A * q_j
        w = A @ Q[:, j]
        
        # Orthogonalize against q_{j-1} if j > 0
        if j > 0:
            w = w - beta_prev * Q[:, j - 1]
        
        # Compute alpha_j
        alpha = np.dot(Q[:, j], w)
        w = w - alpha * Q[:, j]
        
        # Full reorthogonalization against all previous vectors
        for k in range(j + 1):
            coef = np.dot(Q[:, k], w)
            w = w - coef * Q[:, k]
        
        # Compute beta_j
        beta = np.linalg.norm(w)
        
        # Store next vector if beta is not too small
        if beta > 1e-14:
            Q[:, j + 1] = w / beta
        else:
            # If beta is zero, fill remaining columns with zeros
            break
        
        beta_prev = beta
    
    return Q
