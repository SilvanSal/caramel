import numpy as np

def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    # Cite: [S-001#p3, S-002#p5] -- f(r) = l(l+1)/r^2 - 2*energy - 2/r (Z=1 in atomic units)
    # Compute element-wise, handle r=0 by returning an array (np.inf will naturally arise from division)
    f_r = l * (l + 1) / r_grid**2 - 2.0 * energy - 2.0 / r_grid
    return f_r
