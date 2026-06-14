def sum_real_self(atom_charges, nelec, alpha):
    '''Calculate the real-space summation of the self terms for the Ewald summation.
    Parameters:
        atom_charges (np.ndarray): An array of shape (natoms,) representing the charges of the atoms.
        nelec (int): The number of electrons.
        alpha (float): The alpha value used for the Ewald summation.
    Returns:
        float: The real-space sum of the self terms.
    '''
    ion_self = np.sum(atom_charges ** 2)
    elec_self = nelec
    val = -alpha / np.sqrt(np.pi) * (ion_self + elec_self)
    return val
