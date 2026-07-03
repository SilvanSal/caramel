import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the density-of-states relative effective mass of AlGaAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): DOS relative effective mass of GaAlAs (unitless, relative to m0).
    """
    # effective electron mass
    me = (0.0637 + 0.083 * x) * m0
    # light hole mass
    mlh = (0.087 + 0.063 * x) * m0
    # heavy hole mass
    mhh = (0.50 + 0.29 * x) * m0
    
    # Reduced effective masses for light-hole and heavy-hole bands
    mr_lh = (1.0/me + 1.0/mlh)**(-1)
    mr_hh = (1.0/me + 1.0/mhh)**(-1)
    
    # DOS relative effective mass from the two hole bands
    mr = (mr_lh**(3/2) + mr_hh**(3/2))**(2/3) / m0
    
    return mr
