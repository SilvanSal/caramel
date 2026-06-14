def GS(A, b, eps, x_true, x0):
    '''Solve a given linear system Ax=b Gauss-Seidel iteration
    Input
    A:      N by N matrix, 2D array
    b:      N by 1 right hand side vector, 1D array
    eps:    Float number indicating error tolerance
    x_true: N by 1 true solution vector, 1D array
    x0:     N by 1 zero vector, 1D array
    Output
    residual: Float number shows L2 norm of residual (||Ax - b||_2)
    errors:   Float number shows L2 norm of error vector (||x-x_true||_2) 
    '''
    N = A.shape[0]
    D = np.diag(np.diag(A))
    L = -np.tril(A, k=-1)
    M = D - L
    
    x_old = x0.copy()
    
    while True:
        x_new = np.zeros(N)
        for i in range(N):
            sum1 = np.dot(A[i, :i], x_new[:i])
            sum2 = np.dot(A[i, i+1:], x_old[i+1:])
            x_new[i] = (b[i] - sum1 - sum2) / A[i, i]
        
        increment_norm = np.linalg.norm(x_new - x_old, 2)
        
        if increment_norm < eps:
            break
            
        x_old = x_new.copy()
    
    residual = np.linalg.norm(A @ x_new - b, 2)
    error = np.linalg.norm(x_new - x_true, 2)
    
    return residual, error
