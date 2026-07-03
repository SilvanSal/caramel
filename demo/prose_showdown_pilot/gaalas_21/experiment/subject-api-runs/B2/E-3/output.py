import numpy as np

def m_eff(x, m0):
    """
    Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    """
    me = (0.0637 + 0.083 * x) * m0
    mhh = (0.50 + 0.29 * x) * m0
    mlh = (0.087 + 0.063 * x) * m0
    
    # Valence-band DOS effective mass (combining heavy and light holes)
    mv_dos = (mhh**(3/2) + mlh**(3/2))**(2/3)
    
    # Reduced effective mass for the joint density of states
    mr = (me * mv_dos) / (me + mv_dos)
    
    return mr
