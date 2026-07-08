def f_Schrod(energy, l, r_grid):
    '''Input 
    energy: a float
    l: angular momentum quantum number; an int
    r_grid: the radial grid; a 1D array of float
    Output
    f_r: a 1D array of float 
    '''
    # For radial Schrödinger equation with u(r) = r*R(r):
    # u''(r) = [2m/ħ² * (V(r) - E) + l(l+1)/r²] * u(r)
    # = f(r) * u(r)
    # With Z=1, V(r) = -e²/(4πε₀r) = -1/r (in atomic units)
    # In atomic units: ħ = m = e = 4πε₀ = 1
    # So f(r) = 2*(V(r) - energy) + l(l+1)/r²
    # f(r) = 2*(-1/r - energy) + l(l+1)/r²
    
    # Handle r=0 to avoid division by zero
    f_r = np.zeros_like(r_grid)
    
    # For r > 0
    mask = r_grid > 0
    r_nonzero = r_grid[mask]
    
    # Coulomb potential with Z=1: V(r) = -1/r (atomic units)
    V = -1.0 / r_nonzero
    
    # Centrifugal term: l(l+1)/r²
    centrifugal = l * (l + 1) / (r_nonzero ** 2)
    
    # f(r) = 2*(V - E) + l(l+1)/r²
    f_r[mask] = 2.0 * (V - energy) + centrifugal
    
    # For r=0, f(r) is infinite due to centrifugal term (for l>0) 
    # and Coulomb potential. Set to a large value or handle as needed.
    # Setting to NaN or inf to indicate singularity
    if r_grid[0] == 0:
        f_r[0] = np.inf if l > 0 else -np.inf
    
    return f_r
