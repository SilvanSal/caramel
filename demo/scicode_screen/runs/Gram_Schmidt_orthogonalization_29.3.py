def orthogonalize(A):
    '''Perform Gram-Schmidt orthogonalization on the input vectors to produce orthogonal and normalized vectors.
    Input:
    A (N*N numpy array): N linearly independent vectors in the N-dimension space.
    Output:
    B (N*N numpy array): The collection of the orthonomal vectors.
    '''
    N = A.shape[1]
    B = np.zeros_like(A)
    for i in range(N):
        v = A[:, i]
        u = v.copy()
        for j in range(i):
            u -= inner_product(B[:, j], v) * B[:, j]
        B[:, i] = normalize(u).flatten()
    return B
