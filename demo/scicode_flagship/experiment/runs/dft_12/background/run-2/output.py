def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    # Using Z=1 as specified
    Z = 1.0
    
    # The differential equation is:
    # u''(x) - [l(l+1)/x^2 - 2Z/x - epsilon] u(x) = 0
    # So u''(x) = [l(l+1)/x^2 - 2Z/x - epsilon] u(x)
    # Therefore f(r) = l(l+1)/r^2 - 2Z/r - energy
    # Here r_grid is in dimensionless units (x = r/r_B)
    # and energy is epsilon = E/E_0
    
    f_r = l * (l + 1) / (r_grid ** 2) - 2.0 * Z / r_grid - energy
    
    return f_r
