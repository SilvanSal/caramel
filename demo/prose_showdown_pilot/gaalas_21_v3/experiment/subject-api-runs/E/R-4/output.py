import numpy as np

def m_eff(x, m0=1.0):
    '''
    Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    '''
    me = 0.0637 + 0.083 * x
    mlh = 0.087 + 0.063 * x
    mhh = 0.50 + 0.29 * x

    mr_lh = (me * mlh) / (me + mlh)
    mr_hh = (me * mhh) / (me + mhh)

    mr = (mr_lh**(3/2) + mr_hh**(3/2))**(2/3) * m0
    return mr
