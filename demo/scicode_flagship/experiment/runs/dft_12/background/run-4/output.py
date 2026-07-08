def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    Z = 1
    # Avoid division by zero at r=0 if present in r_grid
    # The term l(l+1)/r^2 diverges, but for numerical purposes we handle it
    with np.errstate(divide='ignore', invalid='ignore'):
        f_r = l * (l + 1) / (r_grid ** 2) - 2 * Z / r_grid - energy
        # If r_grid contains 0.0, set f_r to np.inf or a large number; 
        # the user should handle boundary conditions separately.
        if r_grid[0] == 0.0:
            f_r[0] = np.inf
    return f_r
