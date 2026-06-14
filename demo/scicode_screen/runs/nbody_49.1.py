def Nbody_Fij(xin, mass):
    '''This function computes the forces between particles subject to gravity.
    Inputs:
    xin: 2D array of locations for the N particles, N,3 elements where 3 is x,y,z coordinates
    mass: 1D array of particle masses, N elements
    Outputs:
    f: 2D array of forces, on each particle, N,3 elements where 3 is x,y,z coordinates
    '''
    G = 6.67430e-11
    N = len(mass)
    f = np.zeros((N, 3))
    
    for i in range(N):
        for j in range(N):
            if i != j:
                r_diff = xin[j] - xin[i]
                r_mag = np.linalg.norm(r_diff)
                f[i] += G * mass[i] * mass[j] * r_diff / (r_mag ** 3)
    
    return f
