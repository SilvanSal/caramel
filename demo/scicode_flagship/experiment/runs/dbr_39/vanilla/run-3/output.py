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
    # Phase shift for quarter-wavelength thickness at lambda_b
    # The optical thickness is lambda_b/4, so delta = (2*pi/lambda_in) * n * (lambda_b/(4*n))
    # Actually, the physical thickness d = lambda_b / (4 * n2) for the second layer
    # Using the formula: phi = (2 * pi * n2 * d) / lambda_in
    # phi = (2 * pi * n2 * (lambda_b / (4 * n2))) / lambda_in = (pi * lambda_b) / (2 * lambda_in)
    phi = np.pi * lambda_b / (2.0 * lambda_in)
    
    # Refractive index ratio
    p = n1 / n2
    
    # Propagation matrix elements for a single layer
    # Typically A = cos(phi), B = i * sin(phi) / Y, C = i * Y * sin(phi), D = cos(phi)
    # where Y is the admittance (proportional to refractive index)
    # For a dielectric layer: A = cos(phi), B = (i * sin(phi)) / n2, C = i * n2 * sin(phi), D = cos(phi)
    # But here we consider the interface matrix? Let's use standard characteristic matrix:
    # [ A    B ]
    # [ C    D ] = [ cos(phi)          i*sin(phi)/n2 ]
    #              [ i*n2*sin(phi)     cos(phi)      ]
    
    A = np.cos(phi)
    B = 1j * np.sin(phi) / n2
    C = 1j * n2 * np.sin(phi)
    D = np.cos(phi)
    
    matrix = np.array([[A, B],
                       [C, D]], dtype=complex)
    
    return matrix
