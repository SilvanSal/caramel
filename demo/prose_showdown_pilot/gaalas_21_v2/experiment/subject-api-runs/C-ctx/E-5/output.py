import numpy as np

def m_eff(x, m0=1.0):
    '''Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    '''
    # Effective masses in units of m0
    m_e = 0.0637 + 0.083 * x
    m_hh = 0.50 + 0.29 * x
    m_lh = 0.087 + 0.063 * x
    
    # Density-of-states effective mass for holes (combines heavy and light hole bands)
    # Formula: m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    m_h = (m_hh**(3/2) + m_lh**(3/2))**(2/3)
    
    # Reduced effective mass for direct band-to-band transitions
    # Formula: m_r^* = (m_e^* * m_h^*) / (m_e^* + m_h^*)
    mr = (m_e * m_h) / (m_e + m_h) * m0
    
    return mr
