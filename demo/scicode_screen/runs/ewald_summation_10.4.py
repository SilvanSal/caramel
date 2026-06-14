def real_cij(distances, lattice_coords, alpha):
    """Calculate the real-space terms for the Ewald summation over particle pairs.
    Parameters:
        distances (np.ndarray): An array of shape (natoms, npairs, 1, 3) representing the distance vectors between pairs of particles where npairs = (nparticles choose 2).
        lattice_coords (np.ndarray): An array of shape (natoms, 1, ncells, 3) representing the lattice coordinates.
        alpha (float): The alpha value used for the Ewald summation.
    Returns:
        np.ndarray: An array of shape (npairs,) representing the real-space sum for each particle pair.
    """
    # distances: (natoms, npairs, 1, 3)
    # lattice_coords: (natoms, 1, ncells, 3)
    # Compute r_ij + n*L by broadcasting
    # Result shape: (natoms, npairs, ncells, 3)
    r_plus_nL = distances + lattice_coords
    
    # Compute distances |r_ij + n*L|
    # Shape: (natoms, npairs, ncells)
    r_norm = np.linalg.norm(r_plus_nL, axis=-1)
    
    # Compute erfc(alpha * |r_ij + n*L|) / |r_ij + n*L|
    # Handle the r_norm=0 case to avoid division by zero
    with np.errstate(divide='ignore', invalid='ignore'):
        cij_per_n = np.where(r_norm > 0, erfc(alpha * r_norm) / r_norm, 0.0)
    
    # Sum over lattice cells (ncells dimension) and natoms
    # Shape: (npairs,)
    cij = np.sum(cij_per_n, axis=(0, 2))
    
    return cij
