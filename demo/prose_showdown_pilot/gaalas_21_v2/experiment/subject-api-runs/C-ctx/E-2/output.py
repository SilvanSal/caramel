import numpy as np

def m_eff(x, m0):
    """
    Calculates the density-of-states (DOS) relative effective mass of AlGaAs
    for a given aluminum mole fraction x.
    
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    
    Output:
    mr (float): DOS relative effective mass (unitless) of GaAlAs.
    """
    # Effective masses from the task description
    m_e = (0.0637 + 0.083 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0
    
    # Density-of-states effective mass for holes (from S-002#p3)
    m_h = (m_hh**(3/2) + m_lh**(3/2))**(2/3)
    
    # Reduced effective mass (from S-001#p5)
    mr = (m_e * m_h) / (m_e + m_h)
    
    return mr / m0  # Return unitless relative effective mass
