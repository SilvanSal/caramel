def matrix_elements(lambda_in, lambda_b, n1, n2):
    '''Calculates the phase shift and the A/B/C/D matrix factors for a given wavelength.
    Input:
    lambda_in (float): Wavelength of the incident light in nanometers.
    lambda_b (float): Resonant wavelength in nanometers.
    n1 (float): Refractive index of the first material.
    n2 (float): Refractive index of the second material.
    Output:
    matrix (2 by 2 numpy array containing 4 complex numbers): Matrix used in the calculation of the transmission coefficient.
    '''
    # Calculate phase shift
    phi = (np.pi * lambda_b) / (2.0 * lambda_in)
    
    # Precompute exponentials
    exp_neg_2i_phi = np.exp(-2j * phi)
    exp_2i_phi = np.exp(2j * phi)
    
    # Precompute numerator/denominator combinations
    n1_plus_n2_sq = (n1 + n2)**2
    n1_minus_n2_sq = (n1 - n2)**2
    four_n1_n2 = 4.0 * n1 * n2
    n2_sq_minus_n1_sq = n2**2 - n1**2
    
    # Compute A
    A = (n1_plus_n2_sq / four_n1_n2) * exp_neg_2i_phi - (n1_minus_n2_sq / four_n1_n2)
    
    # Compute B
    B = (n2_sq_minus_n1_sq / four_n1_n2) * (1.0 - exp_2i_phi)
    
    # Compute C and D via complex conjugates
    C = np.conj(B)
    D = np.conj(A)
    
    # Assemble matrix
    matrix = np.array([[A, B],
                       [C, D]], dtype=complex)
    
    return matrix
