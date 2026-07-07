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
    phi = (np.pi / 2) * (lambda_b / lambda_in)
    
    A = np.cos(phi) + 1j * 0
    B = (1j * np.sin(phi)) / n1
    C = 1j * n1 * np.sin(phi)
    D = np.cos(phi) + 1j * 0
    
    matrix = np.array([[A, B],
                       [C, D]], dtype=complex)
    
    return matrix
