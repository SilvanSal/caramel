def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    # Compute the coefficient function f(r) in atomic units for Z=1
    # Formula: f(r) = l(l+1)/r^2 - 2*energy - 2/r
    # Derived from S-001#p3 and S-002#p5:
    #   f(r) = l(l+1)/r^2 - 2*(E - V(r))
    #   V(r) = -Z/r, with Z=1 => V(r) = -1/r (S-002#p6)
    #   => f(r) = l(l+1)/r^2 - 2*E - 2/r
    f_r = l * (l + 1) / r_grid**2 - 2.0 * energy - 2.0 / r_grid
    return f_r
