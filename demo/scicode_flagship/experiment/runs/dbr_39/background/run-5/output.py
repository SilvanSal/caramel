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
    phi = (np.pi * lambda_b) / (2 * lambda_in)
    
    exp_neg2i_phi = np.exp(-2j * phi)
    exp_2i_phi = np.exp(2j * phi)
    
    term1 = (n1 + n2)**2 / (4 * n1 * n2)
    term2 = (n1 - n2)**2 / (4 * n1 * n2)
    
    A = term1 * exp_neg2i_phi - term2
    B = (n2**2 - n1**2) / (4 * n1 * n2) * (1 - exp_2i_phi)
    C = np.conj(B)
    D = np.conj(A)
    
    matrix = np.array([[A, B], [C, D]])
    
    return matrix
