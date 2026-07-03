import numpy as np

def m_eff(x, m0=1.0):
    '''Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    '''
    m_hh_prime = 0.50 + 0.29 * x
    m_lh_prime = 0.087 + 0.063 * x
    mr = (m_hh_prime**(3.0/2.0) + m_lh_prime**(3.0/2.0))**(2.0/3.0)
    return mr
