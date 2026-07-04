import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the DOS relative effective mass of AlGaAs for a given aluminum mole fraction x.
    
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    
    Output:
    mr (float): DOS relative effective mass of GaAlAs (unitless).
    """
    # Electron effective mass
    m_e = (0.0637 + 0.083 * x) * m0
    
    # Light hole effective mass
    m_lh = (0.087 + 0.063 * x) * m0
    
    # Heavy hole effective mass
    m_hh = (0.50 + 0.29 * x) * m0
    
    # Reduced effective mass for electron-light hole pair
    m_r_lh = (m_e * m_lh) / (m_e + m_lh)
    
    # Reduced effective mass for electron-heavy hole pair
    m_r_hh = (m_e * m_hh) / (m_e + m_hh)
    
    # DOS relative effective mass combining the two degenerate hole bands
    mr = (m_r_lh**(1.5) + m_r_hh**(1.5))**(2.0/3.0)
    
    # Return unitless value (normalized by m0 if m0 was given in physical units)
    if m0 != 1.0:
        mr = mr / m0
        
    return mr
