def basis(i, p, M, h, etype):
    '''
    Inputs
    i: int, the index of element
    p: array of arbitrary size 1,2, or 3, the coordinates
    M: int, the total number of the nodal dofs
    h: int, the element size
    etype: int, basis function type; When type equals to 1, 
    it returns omega^1(x), when the type equals to 2, it returns the value of function omega^2(x).
    Outputs
    v: array of size 1,2, or 3, value of basis function
    '''
    # ASSUMPTION mesh origin at x=0: The mesh is assumed to start at node 0 at x=0.
    # Node spacing is uniform h. -- cite: [task], [S-001#p2]
    x_i = i * h                                # coordinate of node i
    h_im1 = h                                  # h_{i-1} = x_i - x_{i-1} -- cite: [S-001#p2]
    h_i_val = h                                # h_i = x_{i+1} - x_i -- cite: [S-001#p2]

    # epsilon to avoid floating point issues near boundaries
    eps = 1e-12

    if etype == 1:
        # Rising branch omega^1(x): (x - x_{i-1}) / h_{i-1} for x in [x_{i-1}, x_i] -- cite: [S-001#p1]
        x_im1 = x_i - h_im1
        cond = (p >= x_im1 - eps) & (p <= x_i + eps)
        v = np.where(cond, (p - x_im1) / h_im1, 0.0)
    elif etype == 2:
        # Falling branch omega^2(x): (x_{i+1} - x) / h_i for x in [x_i, x_{i+1}] -- cite: [S-001#p1]
        x_ip1 = x_i + h_i_val
        cond = (p >= x_i - eps) & (p <= x_ip1 + eps)
        v = np.where(cond, (x_ip1 - p) / h_i_val, 0.0)
    else:
        # Outside the support the value is zero -- cite: [S-001#p3]
        v = np.zeros_like(p)

    return v
