import numpy as np

def m_eff(x, m0=1.0):
    '''Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    '''
    # Given effective masses (in units of m0)
    m_e = (0.0637 + 0.083 * x)  # electron
    m_hh = (0.50 + 0.29 * x)     # heavy hole
    m_lh = (0.087 + 0.063 * x)   # light hole
    
    # Density-of-states effective mass for holes: m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    m_h = (m_hh**(3/2) + m_lh**(3/2))**(2/3)
    
    # DOS relative effective mass m_r = (m_e * m_h) / (m_e + m_h)
    # This is the reduced mass normalized by m0. Since all inputs are in units of m0,
    # the result is unitless.
    mr = (m_e * m_h) / (m_e + m_h)
    
    # m0 is not used in the calculation of unitless mr as the formulas give mr relative to m0.
    # For compatibility with signature and potential non-default m0 usage, multiply back.
    return mr * m0
