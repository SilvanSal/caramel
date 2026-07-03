import numpy as np

def m_eff(x, m0):
    """
    Calculates the DOS relative effective mass of GaAlAs for a given aluminum mole fraction x.
    
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    
    Output:
    mr (float): Relative effective mass of GaAlAs (unitless, divided by m0).
    """
    # Effective masses in units of m0
    m_e = (0.0637 + 0.083 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0
    
    # Reduced effective masses for light hole and heavy hole bands
    m_r_lh = 1.0 / (1.0/m_e + 1.0/m_lh)
    m_r_hh = 1.0 / (1.0/m_e + 1.0/m_hh)
    
    # DOS relative effective mass
    m_r = (m_r_lh**(3.0/2.0) + m_r_hh**(3.0/2.0))**(2.0/3.0)
    
    # Return unitless relative mass
    return m_r / m0
