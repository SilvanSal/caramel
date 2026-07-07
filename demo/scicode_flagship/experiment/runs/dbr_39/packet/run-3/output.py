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
    # Step 1: Compute the phase shift phi for the quarter-wave layer.
    # S-002#p2: phi = pi * lambda_b / (2 * lambda_in)
    phi = np.pi * lambda_b / (2.0 * lambda_in)

    # Step 2: Optical admittance eta equals the refractive index n.
    # S-001#p4: eta = n (at normal incidence)

    # Step 3: Calculate the four elements of the characteristic matrix for a single layer.
    # S-001#p2, S-001#p1:
    # A = cos(phi)
    # B = (i/eta) * sin(phi)
    # C = i * eta * sin(phi)
    # D = cos(phi)

    # Matrix for first material M(n1), using eta = n1  (S-003#p2)
    A1 = np.cos(phi)
    B1 = (1j / n1) * np.sin(phi)
    C1 = 1j * n1 * np.sin(phi)
    D1 = np.cos(phi)
    M1 = np.array([[A1, B1], [C1, D1]], dtype=complex)

    # Matrix for second material M(n2), using eta = n2  (S-003#p2)
    A2 = np.cos(phi)
    B2 = (1j / n2) * np.sin(phi)
    C2 = 1j * n2 * np.sin(phi)
    D2 = np.cos(phi)
    M2 = np.array([[A2, B2], [C2, D2]], dtype=complex)

    # Step 6: Compute the stack matrix for one period of the DBR.
    # S-003#p3: order M(n1) then M(n2) must be preserved.
    # S-003#p2: M = M(n1) * M(n2)
    matrix = M1 @ M2

    return matrix
