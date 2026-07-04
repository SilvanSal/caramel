import numpy as np

def m_eff(x, m0):
    '''Calculates the DOS relative effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): DOS relative effective mass of GaAlAs (unitless).
    '''
    me = (0.0637 + 0.083 * x) * m0
    mhh = (0.50 + 0.29 * x) * m0
    mlh = (0.087 + 0.063 * x) * m0
    mh = (mhh**1.5 + mlh**1.5)**(2/3)
    mr = (me * mh) / (me + mh)
    return mr
