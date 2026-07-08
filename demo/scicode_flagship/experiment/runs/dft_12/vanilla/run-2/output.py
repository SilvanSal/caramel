def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    # Constants in atomic units (hbar = 1, m = 1, e = 1, 4*pi*epsilon0 = 1)
    Z = 1.0
    
    # Effective potential: V_eff(r) = -Z/r + l*(l+1)/(2*r^2)
    # The radial equation: u''(r) = 2*(V_eff(r) - energy)*u(r)
    # Therefore f(r) = 2*(V_eff(r) - energy) = 2*(-Z/r + l*(l+1)/(2*r^2) - energy)
    
    # Avoid division by zero at r=0 by using a small epsilon or handling separately
    with np.errstate(divide='ignore', invalid='ignore'):
        centrifugal = l * (l + 1) / (r_grid ** 2)
        potential = -Z / r_grid
        f_r = 2.0 * (potential + 0.5 * centrifugal - energy)
    
    # Set the value at r=0 to a finite number (e.g., the limit or just a large value)
    # For numerical stability, replace inf/nan at r=0 with a large finite number
    f_r = np.nan_to_num(f_r, nan=0.0, posinf=1e10, neginf=-1e10)
    
    return f_r
