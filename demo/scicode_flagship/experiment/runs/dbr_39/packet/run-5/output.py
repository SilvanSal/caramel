import numpy as np

def matrix_elements(lambda_in, lambda_b, n1, n2):
    '''
    Calculates the phase shift and the A/B/C/D matrix factors for a given wavelength.
    Input:
    lambda_in (float): Wavelength of the incident light in nanometers.
    lambda_b (float): Resonant wavelength in nanometers.
    n1 (float): Refractive index of the first material.
    n2 (float): Refractive index of the second material.
    Output:
    matrix (2 by 2 numpy array containing 4 complex numbers): Matrix used in the calculation of the transmission coefficient.
    '''
    # Step 1: Phase shift for quarter-wave layers (S-002#p2)
    # phi = pi * lambda_b / (2 * lambda_in)
    phi = np.pi * lambda_b / (2.0 * lambda_in)

    # Step 2: Optical admittance equals refractive index (S-001#p4)
    eta1 = n1
    eta2 = n2

    # Step 3: Characteristic matrix elements for a single layer (S-001#p1, S-001#p2)
    # A = cos(phi), B = (i/eta) * sin(phi), C = i * eta * sin(phi), D = cos(phi)
    # Using 1j for imaginary unit i
    cos_phi = np.cos(phi)
    sin_phi = np.sin(phi)

    # Matrix for material 1: M(n1) (S-003#p2)
    A1 = cos_phi
    B1 = (1j / eta1) * sin_phi
    C1 = 1j * eta1 * sin_phi
    D1 = cos_phi
    M1 = np.array([[A1, B1], [C1, D1]], dtype=complex)

    # Matrix for material 2: M(n2) (S-003#p2)
    A2 = cos_phi
    B2 = (1j / eta2) * sin_phi
    C2 = 1j * eta2 * sin_phi
    D2 = cos_phi
    M2 = np.array([[A2, B2], [C2, D2]], dtype=complex)

    # Step 6: Stack matrix for one period M = M(n1) * M(n2) (S-003#p2, S-003#p3)
    matrix = M1 @ M2

    return matrix
