import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the density of states (DOS) relative effective mass of Al_x Ga_{1-x} As.
    Uses the pairwise reduced mass rule for degenerate bands.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): DOS relative effective mass of GaAlAs (unitless).
    """
    # Effective masses in units of m0
    m_e = (0.0637 + 0.083 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0
    
    # Pairwise electron-hole reduced masses for each hole band
    m_r_lh = (m_e * m_lh) / (m_e + m_lh)
    m_r_hh = (m_e * m_hh) / (m_e + m_hh)
    
    # Combine the two per-band reduced masses with the degenerate-band rule
    m_r = (m_r_lh**(3/2) + m_r_hh**(3/2))**(2/3)
    
    # Return unitless relative effective mass
    return m_r / m0
