import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the DOS relative effective mass of AlGaAs for a given aluminum mole fraction x.
    
    The calculation follows the procedure for a direct-gap semiconductor with degenerate heavy-hole
    and light-hole bands at the band edge:
    1. Compute the composition-dependent effective masses:
       m_e  = (0.0637 + 0.083 * x) * m0
       m_lh = (0.087  + 0.063 * x) * m0
       m_hh = (0.50   + 0.29  * x) * m0
    2. Form the electron-hole reduced mass for each hole band separately:
       m_r_lh = (m_e * m_lh) / (m_e + m_lh)
       m_r_hh = (m_e * m_hh) / (m_e + m_hh)
    3. Combine the two per-band reduced masses using the degenerate-band
       density-of-states rule:
       m_r = (m_r_lh**(3/2) + m_r_hh**(3/2))**(2/3)
    
    Input:
        x (float): Aluminum mole fraction in GaAlAs (0 <= x <= 1)
        m0 (float): electron rest mass (default 1.0 for unitless result)
    Output:
        mr (float): DOS relative effective mass of AlGaAs (unitless when m0=1)
    """
    # Step 1: composition-dependent effective masses
    m_e  = (0.0637 + 0.083 * x) * m0
    m_lh = (0.087  + 0.063 * x) * m0
    m_hh = (0.50   + 0.29  * x) * m0

    # Step 2: electron-hole reduced mass for each hole band
    m_r_lh = (m_e * m_lh) / (m_e + m_lh)
    m_r_hh = (m_e * m_hh) / (m_e + m_hh)

    # Step 3: combine with degenerate-band DOS rule
    mr = (m_r_lh**(3.0/2.0) + m_r_hh**(3.0/2.0))**(2.0/3.0)

    return mr
