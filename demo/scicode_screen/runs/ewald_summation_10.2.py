def get_lattice_coords(latvec, nlatvec=1):
    '''Generate lattice coordinates based on the provided lattice vectors.
    Parameters:
        latvec (np.ndarray): A 3x3 array representing the lattice vectors.
        nlatvec (int): The number of lattice coordinates to generate in each direction.
    Returns:
        np.ndarray: An array of shape ((2 * nlatvec + 1)^3, 3) containing the lattice coordinates.
    '''
    # Generate 1D indices from -nlatvec to nlatvec
    indices = np.arange(-nlatvec, nlatvec + 1)
    
    # Create 3D meshgrid of indices
    i, j, k = np.meshgrid(indices, indices, indices, indexing='ij')
    
    # Stack and reshape to get combinations of (n_i, n_j, n_k)
    n_vectors = np.column_stack([i.ravel(), j.ravel(), k.ravel()])
    
    # Compute lattice coordinates as linear combination of lattice vectors
    lattice_coords = n_vectors @ latvec
    
    return lattice_coords
