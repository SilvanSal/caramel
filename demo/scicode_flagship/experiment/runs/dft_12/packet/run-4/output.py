def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    # Per the worked recipe and evidence:
    # S-001#p3: f(r) = l(l+1)/r^2 - (2m/hbar^2)*(E - V(r))
    # S-002#p2: 2m/hbar^2 -> 2 in atomic units
    # S-002#p4: V(r) = -Z/r in atomic units
    # S-002#p6, task: Z=1, so V(r) = -1/r
    # S-002#p5: f(r) = l(l+1)/r^2 - 2*E - 2*Z/r
    # With Z=1: f(r) = l(l+1)/r^2 - 2*energy - 2/r
    f_r = l * (l + 1) / r_grid**2 - 2.0 * energy - 2.0 / r_grid
    return f_r
