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
    
    q_prev = np.zeros(M)
    
    for j in range(m):
        q = Q[:, j]
        v = A @ q
        
        if j > 0:
            v = v - beta * q_prev
        
        alpha = np.dot(q, v)
        v = v - alpha * q
        
        # Full reorthogonalization
        for i in range(j + 1):
            v = v - np.dot(Q[:, i], v) * Q[:, i]
        
        beta = np.linalg.norm(v)
        
        if beta < 1e-12:
            break
        
        Q[:, j + 1] = v / beta
        q_prev = q
    
    return Q
