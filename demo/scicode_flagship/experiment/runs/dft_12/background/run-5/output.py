def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    Z = 1.0
    # f(r) = l(l+1)/r^2 - 2Z/r - energy
    # Here r is dimensionless x, energy is dimensionless epsilon
    with np.errstate(divide='ignore', invalid='ignore'):
        f_r = l * (l + 1) / (r_grid ** 2) - 2.0 * Z / r_grid - energy
    # Handle r=0: for l>0 the term dominates, for l=0 we need to set limit
    # At r=0, f(r) diverges for l>0; for l=0, it's -2Z/r - energy -> -inf
    # We'll just let it be inf as appropriate for numerical integration
    return f_r
