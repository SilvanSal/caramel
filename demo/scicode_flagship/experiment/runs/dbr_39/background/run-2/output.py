import numpy as np

def matrix_elements(lambda_in, lambda_b, n1, n2):
    # Phase shift
    phi = np.pi * lambda_b / (2 * lambda_in)
    
    # Complex exponential
    e_2i_phi = np.exp(-2j * phi)
    e_2i_phi_pos = np.exp(2j * phi)
    
    # Matrix elements
    A = ((n1 + n2)**2) / (4 * n1 * n2) * e_2i_phi - ((n1 - n2)**2) / (4 * n1 * n2)
    B = (n2**2 - n1**2) / (4 * n1 * n2) * (1 - e_2i_phi_pos)
    C = np.conj(B)
    D = np.conj(A)
    
    matrix = np.array([[A, B], [C, D]])
    
    return matrix
