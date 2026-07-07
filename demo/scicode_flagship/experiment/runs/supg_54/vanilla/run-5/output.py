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
    v = np.zeros_like(p, dtype=float)
    
    if etype == 1:
        # ω_i^1(x) = (x - x_{i-1}) / h_{i-1}  for x_{i-1} <= x <= x_i
        x_im1 = (i - 1) * h
        x_i = i * h
        mask = (p >= x_im1) & (p <= x_i)
        v[mask] = (p[mask] - x_im1) / h
    elif etype == 2:
        # ω_i^2(x) = (x_{i+1} - x) / h_i  for x_i <= x <= x_{i+1}
        x_i = i * h
        x_ip1 = (i + 1) * h
        mask = (p >= x_i) & (p <= x_ip1)
        v[mask] = (x_ip1 - p[mask]) / h
        
    return v
