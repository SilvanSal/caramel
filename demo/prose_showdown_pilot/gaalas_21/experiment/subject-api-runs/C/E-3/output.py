import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the density of states (DOS) relative effective mass of Al_xGa_{1-x}As.
    
    Input:
    x (float): Aluminum mole fraction in AlGaAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    
    Output:
    mr (float): DOS relative effective mass (unitless, in units of m0).
    """
    # Effective masses in units of m0
    m_e = (0.0637 + 0.083 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0
    
    # Density-of-states effective mass for holes (from two degenerate bands)
    # Citation: m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)  (S-002#p3)
    m_h = (m_hh**(3/2) + m_lh**(3/2))**(2/3)
    
    # Reduced effective mass for direct band-to-band transition
    # Citation: m_r^* = (m_e^* * m_h^*) / (m_e^* + m_h^*)  (S-001#p5)
    mr = (m_e * m_h) / (m_e + m_h)
    
    return mr
