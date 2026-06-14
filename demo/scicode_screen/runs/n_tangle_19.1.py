def tensor(*args):
    '''Takes the tensor product of an arbitrary number of matrices/vectors.
    Input:
    args: any number of arrays, corresponding to input matrices
    Output:
    M: the tensor product (kronecker product) of input matrices
    '''
    if len(args) == 0:
        return np.array([[]])
    
    M = args[0]
    for A in args[1:]:
        M = np.kron(M, A)
    return M
