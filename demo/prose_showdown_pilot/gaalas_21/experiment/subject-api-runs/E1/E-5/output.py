import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the DOS relative effective mass of Al_xGa_{1-x}As for a given aluminum mole fraction x.
    
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    
    Output:
    mr (float): DOS relative effective mass (unitless).
    """
    # Compute unitless heavy-hole and light-hole effective masses
    m_hh_prime = 0.50 + 0.29 * x
    m_lh_prime = 0.087 + 0.063 * x
    
    # Combined DOS effective mass for the valence band (Eq. 12-17 from S-002)
    mr = (m_hh_prime**1.5 + m_lh_prime**1.5)**(2.0/3.0)
    
    return mr
