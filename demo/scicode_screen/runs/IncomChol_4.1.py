def ichol(A):
    '''Inputs:
    A : Matrix, 2d array M * M
    Outputs:
    A : Matrix, 2d array M * M
    '''
    import numpy as np
    M = A.shape[0]
    L = np.zeros_like(A)
    
    for i in range(M):
        for j in range(i + 1):
            if A[i, j] != 0:
                if i == j:
                    s = A[i, i] - np.sum(L[i, :i] ** 2)
                    if s > 0:
                        L[i, i] = np.sqrt(s)
                    else:
                        L[i, i] = 0.0
                else:
                    if L[j, j] != 0:
                        s = A[i, j] - np.sum(L[i, :j] * L[j, :j])
                        L[i, j] = s / L[j, j]
    
    return L
