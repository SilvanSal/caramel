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
    # Phase shift for quarter-wavelength layer at lambda_b:
    # thickness d = lambda_b / (4 * n2)
    # propagation phase = (2 * pi * n2 * d) / lambda_in
    #                  = (2 * pi * n2 * (lambda_b / (4 * n2))) / lambda_in
    #                  = (pi/2) * (lambda_b / lambda_in)
    phi = (np.pi / 2.0) * (lambda_b / lambda_in)
    
    # Characteristic admittance is proportional to refractive index.
    # For a layer of index n2 between media n1:
    # The matrix elements for a single layer are:
    # A = cos(phi)
    # B = i * sin(phi) / n2
    # C = i * n2 * sin(phi)
    # D = cos(phi)
    # Using complex numbers.
    A = np.cos(phi) + 0j
    B = 1j * np.sin(phi) / n2
    C = 1j * n2 * np.sin(phi)
    D = np.cos(phi) + 0j
    
    matrix = np.array([[A, B],
                       [C, D]], dtype=complex)
    return matrix
