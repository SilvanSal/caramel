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
    # 1. Compute the phase shift phi for the quarter-wave layer.
    #    From S-002#p2: phi = pi * lambda_b / (2 * lambda_in)
    phi = np.pi * lambda_b / (2.0 * lambda_in)

    # 2. Optical admittance eta = n (S-001#p4). We use n1 for first layer, n2 for second.

    # 3 & 4. Construct characteristic matrix for first material M(n1)
    #    S-001#p1, S-001#p2: A = cos(phi), B = (i/eta)*sin(phi), C = i*eta*sin(phi), D = cos(phi)
    A1 = np.cos(phi)
    B1 = 1j / n1 * np.sin(phi)
    C1 = 1j * n1 * np.sin(phi)
    D1 = np.cos(phi)
    M1 = np.array([[A1, B1], [C1, D1]], dtype=complex)

    # 5. Construct characteristic matrix for second material M(n2)
    A2 = np.cos(phi)
    B2 = 1j / n2 * np.sin(phi)
    C2 = 1j * n2 * np.sin(phi)
    D2 = np.cos(phi)
    M2 = np.array([[A2, B2], [C2, D2]], dtype=complex)

    # 6. Compute the stack matrix for one DBR period: M = M(n1) * M(n2)
    #    Order M(n1) then M(n2) must be preserved (S-003#p2, S-003#p3).
    M_stack = M1 @ M2

    return M_stack
