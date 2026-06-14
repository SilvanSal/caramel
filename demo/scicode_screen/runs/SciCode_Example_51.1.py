def f_ij(sigma, epsilon, r):
    '''This function computes the force between two particles interacting through Lennard Jones Potantial
    Inputs:
    sigma: the distance at which potential reaches zero, float
    epsilon: potential well depth, float
    r: 3D displacement between two particles, 1d array of float with shape (3,)
    Outputs:
    f: force, 1d array of float with shape (3,)
    '''
    r_mag = np.linalg.norm(r)
    if r_mag == 0:
        f = np.zeros(3)
    else:
        f = 24 * epsilon * (2 * (sigma / r_mag)**12 - (sigma / r_mag)**6) * r / r_mag**2
    return f
