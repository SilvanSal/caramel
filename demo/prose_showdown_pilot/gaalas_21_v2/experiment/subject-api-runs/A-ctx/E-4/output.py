import numpy as np

def m_eff(x, m0):
    """
    Calculates the density of states relative effective mass (unitless)
    of GaAlAs for a given aluminum mole fraction x.
    
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    
    Output:
    mr (float): Effective mass of GaAlAs divided by m0.
    """
    me = (0.0637 + 0.083 * x) * m0
    mhh = (0.50 + 0.29 * x) * m0
    mlh = (0.087 + 0.063 * x) * m0
    
    # density of states effective mass for holes
    mh = (mhh**1.5 + mlh**1.5)**(2.0/3.0)
    
    # density of states relative effective mass (unitless) is m_r^* / m0
    mr = (me**1.5 * mh**1.5)**(2.0/3.0) / m0
    return mr
