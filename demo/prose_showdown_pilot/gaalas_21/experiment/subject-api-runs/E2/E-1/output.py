import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the DOS relative effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
        x (float): Aluminum mole fraction in GaAlAs.
        m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
        mr (float): DOS relative effective mass of GaAlAs (unitless).
    """
    me = (0.0637 + 0.083 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0

    mr_lh = 1.0 / (1.0 / me + 1.0 / m_lh)
    mr_hh = 1.0 / (1.0 / me + 1.0 / m_hh)

    mr_3_2 = mr_lh ** 1.5 + mr_hh ** 1.5
    mr = mr_3_2 ** (2.0 / 3.0)

    return mr
