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
    # ASSUMPTION mesh origin at x=0: node coordinates x_k = k * h, for k = 0, ..., M-1
    # cite: [task] uniform mesh, h element size
    
    # Compute node coordinates
    x_i = i * h             # coordinate of node i  -- cite: [task, S-001#p2]
    x_im1 = (i - 1) * h     # coordinate of node i-1  -- cite: [S-001#p2]
    x_ip1 = (i + 1) * h     # coordinate of node i+1  -- cite: [S-001#p2]
    
    # Element sizes (both equal h under uniform spacing assumption)
    h_im1 = x_i - x_im1     # h_{i-1}  -- cite: [S-001#p2]
    h_i = x_ip1 - x_i       # h_i      -- cite: [S-001#p2]
    
    # Initialize output array
    v = np.zeros_like(p, dtype=float)
    
    if etype == 1:
        # rising branch omega^1(x) = (x - x_{i-1}) / h_{i-1} for x in [x_{i-1}, x_i]  -- cite: [S-001#p1]
        mask = (p >= x_im1) & (p <= x_i)
        v[mask] = (p[mask] - x_im1) / h_im1
        # outside [x_{i-1}, x_i], value is zero  -- cite: [S-001#p3]
        
    elif etype == 2:
        # falling branch omega^2(x) = (x_{i+1} - x) / h_i for x in [x_i, x_{i+1}]  -- cite: [S-001#p1]
        mask = (p >= x_i) & (p <= x_ip1)
        v[mask] = (x_ip1 - p[mask]) / h_i
        # outside [x_i, x_{i+1}], value is zero  -- cite: [S-001#p3]
        
    return v
