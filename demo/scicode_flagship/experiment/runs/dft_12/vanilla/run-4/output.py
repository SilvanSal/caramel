def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    # Constants: Z=1, and we work in atomic units where 
    # hbar^2/(2m) = 1/2, e^2/(4*pi*epsilon_0) = 1
    # The radial equation for u(r) = r*R(r) is:
    # -1/2 u'' + l(l+1)/(2r^2) u - (1/r) u = E u
    # => u'' = [l(l+1)/r^2 - 2/r - 2E] u
    # So f(r) = l(l+1)/r^2 - 2/r - 2E
    
    # Avoid division by zero by handling r=0 separately
    # For r>0, compute f(r) normally
    # At r=0, use a large finite value or set to inf; 
    # typically the centrifugal barrier diverges, so we set to a large number
    
    with np.errstate(divide='ignore', invalid='ignore'):
        f_r = np.where(r_grid > 0, 
                       l*(l+1) / (r_grid**2) - 2.0 / r_grid - 2.0 * energy,
                       np.inf)
    
    return f_r
