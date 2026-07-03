import numpy as np

def m_eff(x, m0=1.0):
    '''
    Calculates the DOS relative effective mass of AlGaAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): DOS relative effective mass of AlGaAs.
    '''
    # effective masses in units of m0
    m_e = 0.0637 + 0.083 * x
    m_lh = 0.087 + 0.063 * x
    m_hh = 0.50 + 0.29 * x
    
    # density-of-states effective mass for holes (two degenerate bands)
    m_h = (m_hh**1.5 + m_lh**1.5)**(2/3)
    
    # reduced effective mass for the electron-hole pair
    m_r = (m_e * m_h) / (m_e + m_h)
    
    return m_r * m0
