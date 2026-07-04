import numpy as np

def m_eff(x, m0):
    """
    Calculates the DOS relative effective mass of AlGaAs.

    Parameters
    ----------
    x : float
        Aluminum mole fraction in AlGaAs.
    m0 : float
        electron rest mass (can be reduced to 1 as default).

    Returns
    -------
    mr : float
        Relative effective mass (unitless).
    """
    m_e = (0.0637 + 0.083 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0

    # DOS effective mass for holes combining heavy and light hole bands
    m_h = (m_hh**(3/2) + m_lh**(3/2))**(2/3)

    # Reduced effective mass
    mr = (m_e * m_h) / (m_e + m_h)

    # Return dimensionless relative effective mass (m_r / m0)
    return mr / m0
