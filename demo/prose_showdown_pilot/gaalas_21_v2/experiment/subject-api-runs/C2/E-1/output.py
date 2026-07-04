import numpy as np

def m_eff(x, m0):
    '''
    Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    '''
    # Effective masses for Al_xGa_{1-x}As
    m_e = (0.0637 + 0.083 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0

    # Density-of-states effective mass for holes, combining heavy and light hole bands
    # From S-002#p3: m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    m_h_dos = (m_hh**(3.0 / 2.0) + m_lh**(3.0 / 2.0))**(2.0 / 3.0)

    # ASSUMPTION: The relative effective mass m_r is the sum of the electron and
    # hole density-of-states effective masses, normalized by m0 to make it unitless.
    # This provides a combined measure consistent with the task's "DOS relative" phrasing
    # yet no explicit formula is given in the sources.
    mr = (m_e + m_h_dos) / m0

    return mr
