import numpy as np

def m_eff(x, m0=1.0):
    '''Calculates the density of states (DOS) relative effective mass of GaAlAs
    for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Relative effective mass of GaAlAs (unitless if m0=1).
    '''
    # Electron effective mass
    m_e = (0.0637 + 0.083 * x) * m0
    # Light hole effective mass
    m_lh = (0.087 + 0.063 * x) * m0
    # Heavy hole effective mass
    m_hh = (0.50 + 0.29 * x) * m0
    
    # Density of states effective mass for holes
    m_h = (m_hh**1.5 + m_lh**1.5)**(2/3)
    
    # The requested quantity in the task is labelled "DOS relative effective mass" (mr).
    # In the source S-001, the relevant combined mass appearing in the DOS formula
    # (Eq. 13-17) is the "reduced effective mass" m_r* = (m_e * m_h) / (m_e + m_h).
    # We compute this quantity.
    mr = (m_e * m_h) / (m_e + m_h)
    
    # Normalize by m0 to return a unitless number if m0=1,
    # consistent with "relative effective mass".
    return mr / m0
