Z = int(np.sqrt(len(y)))
    d = y.reshape((Z, Z))
    
    # r_i: concentration of all chains ending with monomer i
    # r_i = c_i + sum_k d_{ki}
    r = c.copy()
    for k in range(Z):
        r += d[k, :]  # d_{ki} for all i
    
    # l_j: concentration of all chains starting with monomer j
    # l_j = c_j + sum_k d_{jk}
    l = c.copy()
    for k in range(Z):
        l += d[:, k]  # d_{jk} for all j
    
    dcomp = GetComp(d)
    
    # Broadcast multiplication: λ * r_i * l_j * dcomp
    rr = r.reshape((Z, 1))    # column vector r_i
    ll = l.reshape((1, Z))    # row vector l_j
    ddt = lig * rr * ll * dcomp - d
    
    ystep = ddt.flatten()
    return ystep
