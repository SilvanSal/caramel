import numpy as np

def m_eff(x, m0=1.0):
    '''Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    '''
    # effective electron mass
    m_e = (0.0637 + 0.083 * x) * m0
    # light hole mass
    m_lh = (0.087 + 0.063 * x) * m0
    # heavy hole mass
    m_hh = (0.50 + 0.29 * x) * m0
    
    # density-of-states effective mass for the two degenerate hole bands
    # (S-002#p3)
    m_h = (m_hh**(3.0/2.0) + m_lh**(3.0/2.0))**(2.0/3.0)
    
    # ASSUMPTION: The relative DOS effective mass is taken as the ratio of the 
    # electron DOS effective mass to the hole DOS effective mass. An alternative
    # plausible definition (product) is not uniquely determined by the provided claims.
    mr = m_e / m_h
    return mr
