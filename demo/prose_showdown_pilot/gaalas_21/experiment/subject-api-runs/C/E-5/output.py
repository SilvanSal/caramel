import math

def m_eff(x, m0=1.0):
    '''Calculates the DOS relative effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): DOS relative effective mass of GaAlAs (unitless).
    '''
    # Effective masses as functions of x (in units of m0)
    m_e = 0.0637 + 0.083 * x
    m_lh = 0.087 + 0.063 * x
    m_hh = 0.50 + 0.29 * x
    
    # Density-of-states effective mass for holes (two degenerate bands)
    # m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    m_h = (m_hh**1.5 + m_lh**1.5)**(2.0/3.0)
    
    # Reduced effective mass for direct band-to-band transition
    # m_r^* = (m_e * m_h) / (m_e + m_h)
    mr = (m_e * m_h) / (m_e + m_h)
    
    return mr
