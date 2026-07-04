import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the DOS relative effective mass of AlGaAs for a given aluminum mole fraction x.

    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (default 1).

    Output:
    mr (float): DOS relative effective mass of GaAlAs.
    """
    # Effective masses in units of m0
    m_e = 0.0637 + 0.083 * x
    m_lh = 0.087 + 0.063 * x
    m_hh = 0.50 + 0.29 * x

    # Pairwise electron-hole reduced masses per hole band
    m_r_lh = (m_e * m_lh) / (m_e + m_lh)
    m_r_hh = (m_e * m_hh) / (m_e + m_hh)

    # Combine using the degenerate-band density-of-states rule
    mr = (m_r_lh**(3.0/2.0) + m_r_hh**(3.0/2.0))**(2.0/3.0)

    return mr
