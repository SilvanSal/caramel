def total_energy(latvec, atom_charges, atom_coords, configs, gmax):
    '''Calculate the total energy using the Ewald summation method.
    Parameters:
        latvec (np.ndarray): A 3x3 array representing the lattice vectors.
        atom_charges (np.ndarray): An array of shape (natoms,) representing the charges of the atoms.
        atom_coords (np.ndarray): An array of shape (natoms, 3) representing the coordinates of the atoms.
        configs (np.ndarray): An array of shape (nelectrons, 3) representing the configurations of the electrons.
        gmax (int): The maximum integer number of lattice points to include in one positive direction.
    Returns:
        float: The total energy from the Ewald summation.
    '''
    # Get reciprocal lattice vectors
    recvec = 2 * np.pi * np.linalg.inv(latvec).T
    
    # Calculate alpha
    alpha = get_alpha(recvec)
    
    # Generate lattice coordinates for real-space sum
    lattice_coords = get_lattice_coords(latvec, nlatvec=1)
    
    # Calculate cell volume
    cell_volume = np.abs(np.linalg.det(latvec))
    
    # Number of electrons
    nelec = configs.shape[0]
    
    # Generate g-points and weights
    gpoints_all = generate_gpoints(recvec, gmax)
    gpoints, gweights = select_big_weights(gpoints_all, cell_volume, alpha)
    
    # Calculate all contributions
    real_cross = sum_real_cross(atom_charges, atom_coords, configs, lattice_coords, alpha)
    real_self = sum_real_self(atom_charges, nelec, alpha)
    recip = sum_recip(atom_charges, atom_coords, configs, gweights, gpoints)
    charge = sum_charge(atom_charges, nelec, cell_volume, alpha)
    
    # Total energy
    energy = real_cross + real_self + recip + charge
    
    return energy
