def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    Z = 1
    epsilon = energy
    with np.errstate(divide='ignore', invalid='ignore'):
        f_r = l * (l + 1) / r_grid**2 - 2 * Z / r_grid - epsilon
    return f_r
