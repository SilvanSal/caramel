def sum_real_cross(atom_charges, atom_coords, configs, lattice_coords, alpha):
    '''Calculate the sum of real-space cross terms for the Ewald summation.
    Parameters:
        atom_charges (np.ndarray): An array of shape (natoms,) representing the charges of the atoms.
        atom_coords (np.ndarray): An array of shape (natoms, 3) representing the coordinates of the atoms.
        configs (np.ndarray): An array of shape (nelectrons, 3) representing the configurations of the electrons.
        lattice_coords (np.ndarray): An array of shape (ncells, 3) representing the lattice coordinates.
        alpha (float): The alpha value used for the Ewald summation.
    Returns:
        float: The sum of ion-ion, electron-ion, and electron-electron cross terms.
    '''
    natoms = atom_charges.shape[0]
    nelectrons = configs.shape[0]
    
    # Ion-ion interactions
    ion_distances, ion_pairs = distance_matrix(atom_coords)
    # Reshape for broadcasting: (natoms, npairs_ion, 1, 3)
    ion_distances = ion_distances.reshape(1, ion_distances.shape[0], 1, 3)
    # lattice_coords: (1, 1, ncells, 3)
    lat_coords = lattice_coords.reshape(1, 1, -1, 3)
    ion_cij = real_cij(ion_distances, lat_coords, alpha)  # shape: (1, npairs_ion) -> squeeze to (npairs_ion,)
    ion_cij = ion_cij.squeeze(0)
    ion_q_pairs = np.array([atom_charges[i] * atom_charges[j] for i, j in ion_pairs])
    e_ion_ion = np.sum(ion_q_pairs * ion_cij)
    
    # Electron-electron interactions
    elec_distances, elec_pairs = distance_matrix(configs)
    elec_distances = elec_distances.reshape(1, elec_distances.shape[0], 1, 3)
    elec_cij = real_cij(elec_distances, lat_coords, alpha)
    elec_cij = elec_cij.squeeze(0)
    # Electron charges are -1
    e_elec_elec = np.sum((-1) * (-1) * elec_cij)
    
    # Electron-ion interactions
    # For each electron-ion pair, calculate cij
    # atom_coords: (natoms, 3), configs: (nelectrons, 3)
    # Compute all pairwise distances between electrons and ions
    atom_coords_exp = atom_coords[:, np.newaxis, :]  # (natoms, 1, 3)
    configs_exp = configs[np.newaxis, :, :]  # (1, nelectrons, 3)
    ei_distances = configs_exp - atom_coords_exp  # (natoms, nelectrons, 3)
    npairs_ei = natoms * nelectrons
    ei_distances_flat = ei_distances.reshape(npairs_ei, 3)
    ei_distances_flat = ei_distances_flat.reshape(1, npairs_ei, 1, 3)
    ei_cij = real_cij(ei_distances_flat, lat_coords, alpha)
    ei_cij = ei_cij.squeeze(0)
    # Charges: atom_charges * (-1) for each electron
    ei_q_pairs = (atom_charges[:, np.newaxis] * (-1)).ravel()
    e_elec_ion = np.sum(ei_q_pairs * ei_cij)
    
    val = e_ion_ion + e_elec_elec + e_elec_ion
    return val
