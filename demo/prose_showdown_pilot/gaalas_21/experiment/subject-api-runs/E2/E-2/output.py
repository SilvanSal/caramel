import numpy as np

def m_eff(x, m0):
    """Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    """
    # Electron effective mass
    me = (0.0637 + 0.083 * x) * m0
    # Light hole effective mass
    mlh = (0.087 + 0.063 * x) * m0
    # Heavy hole effective mass
    mhh = (0.50 + 0.29 * x) * m0
    
    # Reduced effective masses for light and heavy holes
    mr_lh = 1.0 / (1.0/me + 1.0/mlh)
    mr_hh = 1.0 / (1.0/me + 1.0/mhh)
    
    # Density of states relative effective mass (to the power 3/2)
    mr = (mr_lh**(3.0/2.0) + mr_hh**(3.0/2.0))**(2.0/3.0)
    
    # Return unitless relative effective mass
    return mr / m0
