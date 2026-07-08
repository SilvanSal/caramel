def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    # S-001#p3: f(r) = l(l+1)/r^2 - (2m/hbar^2)*(E - V(r))
    # S-002#p2: 2m/hbar^2 -> 2 in atomic units
    # S-002#p4, S-002#p6: V(r) = -Z/r, with Z=1 -> V(r) = -1/r
    # S-002#p5: f(r) = l(l+1)/r^2 - 2*E - 2*Z/r
    # task: use Z=1
    f_r = l*(l+1)/r_grid**2 - 2*energy - 2/r_grid
    return f_r
