def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    # Constants (using atomic units where hbar = 1, m_e = 1, e = 1, 4*pi*epsilon_0 = 1)
    hbar = 1.0
    m = 1.0
    Z = 1.0
    
    # For the radial Schrödinger equation with u(r) = r * R(r):
    # u''(r) = [2m/hbar^2 * (V(r) - E) + l(l+1)/r^2] * u(r)
    # V(r) = -Z * e^2 / (4*pi*epsilon_0 * r) = -Z / r (in atomic units)
    
    # Handle r=0 case to avoid division by zero
    with np.errstate(divide='ignore', invalid='ignore'):
        # Centrifugal term: l*(l+1)/r^2
        centrifugal = l * (l + 1) / (r_grid * r_grid)
        # Potential term: -Z/r
        potential = -Z / r_grid
    
    # Set infinite values at r=0 to a large number
    centrifugal = np.where(np.isinf(centrifugal) | np.isnan(centrifugal), 0.0, centrifugal)
    potential = np.where(np.isinf(potential) | np.isnan(potential), 0.0, potential)
    
    # f(r) = 2m/hbar^2 * (V(r) - E) + l(l+1)/r^2
    f_r = (2.0 * m / (hbar * hbar)) * (potential - energy) + centrifugal
    
    return f_r
