def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    # The radial Schrödinger equation for hydrogen-like atom (Z=1) in atomic units:
    # u''(r) = [l(l+1)/r^2 - 2/r - 2*energy] * u(r)
    # where we have set hbar = 1, m = 1, e = 1, 4*pi*epsilon0 = 1
    # so hbar^2/(2m) = 1/2 and Z*e^2/(4*pi*epsilon0) = 1
    
    f_r = l * (l + 1) / r_grid**2 - 2.0 / r_grid - 2.0 * energy
    
    return f_r
