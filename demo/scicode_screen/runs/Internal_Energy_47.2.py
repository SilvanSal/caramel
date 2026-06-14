def U_i(r_i, i, positions, sigma, epsilon):
    '''Total energy on a single atom
    Inputs:
    ri: atom position, 1d array of floats with x,y,z coordinate
    i: atom index, int
    positions: all atom positions, 2D array of floats with shape (N,3), where N is the number of atoms, 3 is x,y,z coordinate
    sigma: the distance at which Lennard Jones potential reaches zero, float
    epsilon: potential well depth of Lennard Jones potential, float 
    Outputs:
    U_i: Aggregated energy on particle i, float
    '''
    U_i = 0.0
    for j in range(positions.shape[0]):
        if j != i:
            r_ij = np.linalg.norm(r_i - positions[j])
            U_i += U_ij(r_ij, sigma, epsilon)
    return U_i
