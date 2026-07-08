def basis(i, p, M, h, etype):
    '''Inputs
    i: int, the index of element
    p: array of arbitrary size 1,2, or 3, the coordinates
    M: int, the total number of the nodal dofs
    h: int, the element size
    etype: int, basis function type; When type equals to 1, 
    it returns $\omega^1(x)$, when the type equals to 2, it returns the value of function $\omega^2(x)$.
    Outputs
    v: array of size 1,2, or 3, value of basis function
    '''
    p = np.atleast_1d(p)
    x_i_minus_1 = (i - 1) * h
    x_i = i * h
    x_i_plus_1 = (i + 1) * h
    
    if etype == 1:
        v = np.where((p >= x_i_minus_1) & (p <= x_i), (p - x_i_minus_1) / h, 0.0)
    elif etype == 2:
        v = np.where((p >= x_i) & (p <= x_i_plus_1), (x_i_plus_1 - p) / h, 0.0)
    else:
        raise ValueError("etype must be 1 or 2")
    
    return v
