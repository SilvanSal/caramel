import numpy as np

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
    # Phase shift for quarter-wavelength layer at lambda_b
    # Optical thickness is lambda_b/4, so phase = (2*pi/lambda_in) * n * d = (pi/2) * (lambda_b/lambda_in)
    phi = (np.pi / 2) * (lambda_b / lambda_in)
    
    # Propagate matrix for a single layer
    # [A B; C D] = [cos(phi), i*sin(phi)/n; i*n*sin(phi), cos(phi)]
    cos_phi = np.cos(phi)
    sin_phi = np.sin(phi)
    
    A = cos_phi
    B = 1j * sin_phi / n2
    C = 1j * n2 * sin_phi
    D = cos_phi
    
    matrix = np.array([[A, B], [C, D]], dtype=complex)
    return matrix
