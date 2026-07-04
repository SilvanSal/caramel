import numpy as np

def m_eff(x, m0=1.0):
    '''
    Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    '''
    # Electron effective mass from the problem statement
    m_e = (0.0637 + 0.083 * x) * m0
    
    # Light hole effective mass from the problem statement
    m_lh = (0.087 + 0.063 * x) * m0
    
    # Heavy hole effective mass from the problem statement
    m_hh = (0.50 + 0.29 * x) * m0
    
    # Density-of-states effective mass for the two degenerate hole bands
    # (heavy hole and light hole) from S-002#p3
    m_h = (m_hh**(3/2) + m_lh**(3/2))**(2/3)
    
    # ASSUMPTION: The task asks for the "density of states (DOS) relative effective mass m_r".
    # The sources provide rules for electron DOS mass (m_e) and combined hole DOS mass (m_h),
    # but no explicit rule for combining m_e and m_h into a single unitless relative DOS mass.
    # Here we assume the DOS relative effective mass is defined as the ratio of the
    # combined DOS effective mass of holes to the DOS effective mass of electrons:
    # m_r = m_h / m_e. This is a standard way to form a unitless quantity when the binding
    # claims are silent on the combination rule.
    mr = m_h / m_e
    
    return mr
