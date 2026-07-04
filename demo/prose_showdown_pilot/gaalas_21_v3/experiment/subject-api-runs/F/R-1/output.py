import numpy as np

def m_eff(x, m0=1.0):
    # Electron effective mass
    m_e = (0.0637 + 0.083 * x) * m0
    # Light-hole effective mass
    m_lh = (0.087 + 0.063 * x) * m0
    # Heavy-hole effective mass
    m_hh = (0.50 + 0.29 * x) * m0

    # Step 1: Form reduced mass for each hole band separately
    m_r_lh = (m_e * m_lh) / (m_e + m_lh)
    m_r_hh = (m_e * m_hh) / (m_e + m_hh)

    # Step 2: Combine the two per-band reduced masses with the degenerate-band DOS rule
    mr = (m_r_lh**(3/2) + m_r_hh**(3/2))**(2/3)

    # Return the unitless relative effective mass (divided by m0)
    # Since m_e, m_lh, m_hh are all proportional to m0, mr is proportional to m0.
    # If m0=1.0, mr is the unitless ratio.
    # If m0 is the actual rest mass (9.11e-31), the output is in kg. The problem
    # statement says m0 can be reduced to 1 as default, implying unitless output.
    return mr
