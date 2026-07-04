import numpy as np

def m_eff(x, m0):
    """
    Calculates the DOS relative effective mass of GaAlAs for a given aluminum mole fraction x.
    
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    
    Output:
    mr (float): DOS relative effective mass (unitless).
    """
    # Effective electron mass
    me = 0.0637 + 0.083 * x
    # Heavy hole mass
    mhh = 0.50 + 0.29 * x
    # Light hole mass
    mlh = 0.087 + 0.063 * x
    
    # Density-of-states effective mass for holes (combining heavy and light hole bands)
    mh = (mhh**(3/2) + mlh**(3/2))**(2/3)
    
    # Reduced effective mass for direct band-to-band transition
    mr = (me * mh) / (me + mh)
    
    return mr
