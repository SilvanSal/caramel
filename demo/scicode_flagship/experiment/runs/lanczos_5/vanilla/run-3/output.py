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
    
    # Initialize first Lanczos vector
    beta = np.linalg.norm(b)
    if beta == 0:
        # If starting vector is zero, return zero Q
        return Q
    
    Q[:, 0] = b / beta
    
    # Arrays to store diagonal and subdiagonal elements (useful for tridiagonal matrix)
    alpha = np.zeros(m + 1)
    beta_vec = np.zeros(m + 1)
    beta_vec[0] = beta
    
    for j in range(m):
        # Compute w = A * q_j
        w = A @ Q[:, j]
        
        # Orthogonalize against previous vector
        if j > 0:
            w = w - beta_vec[j] * Q[:, j - 1]
        
        # Compute diagonal element
        alpha[j] = Q[:, j] @ w
        w = w - alpha[j] * Q[:, j]
        
        # Full reorthogonalization for numerical stability
        for i in range(j + 1):
            w = w - (Q[:, i] @ w) * Q[:, i]
        
        # Compute subdiagonal element
        beta = np.linalg.norm(w)
        beta_vec[j + 1] = beta
        
        if beta < 1e-15:
            # Early termination if invariant subspace is found
            break
        
        # Compute next Lanczos vector
        Q[:, j + 1] = w / beta
    
    return Q
