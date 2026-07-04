import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the DOS relative effective mass of GaAlAs for a given aluminum mole fraction x.
    
    The DOS relative effective mass includes contributions from electron, heavy hole, and light hole bands.
    It is computed by first forming the reduced mass of the electron with each hole band separately,
    then combining the two per-band reduced masses using the degenerate-band density-of-states rule:
    m_r = ( m_{r,lh}^{3/2} + m_{r,hh}^{3/2} )^{2/3}
    
    Input:
    x (float): Aluminum mole fraction in GaAlAs (0 <= x <= 1).
    m0 (float): electron rest mass (can be reduced to 1 as default).
    
    Output:
    mr (float): DOS relative effective mass of GaAlAs (unitless, scaled by m0).
    """
    # Effective masses in units of m0
    me = 0.0637 + 0.083 * x
    mlh = 0.087 + 0.063 * x
    mhh = 0.50 + 0.29 * x
    
    # Reduced mass m_r_i for each hole band:
    # m_{r,i} = (m_e * m_i) / (m_e + m_i)
    mr_lh = (me * mlh) / (me + mlh)
    mr_hh = (me * mhh) / (me + mhh)
    
    # Combine using the 3/2 power DOS rule for two degenerate bands:
    mr = (mr_lh**1.5 + mr_hh**1.5)**(2.0/3.0)
    
    return mr
