import numpy as np

def m_eff(x, m0):
    """
    Calculates the density-of-states (DOS) relative effective mass m_r (unitless)
    of Al_xGa_{1-x}As, combining the electron and hole DOS effective masses.

    Input:
      x (float): Aluminum mole fraction in AlGaAs.
      m0 (float): electron rest mass (can be reduced to 1 as default).

    Output:
      mr (float): DOS relative effective mass of AlGaAs (unitless).
    """
    # Effective masses according to the table in the task
    m_e = (0.0637 + 0.083 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0

    # Density-of-states effective mass for holes (two degenerate bands)
    # ref: S-002, equation (12-17): m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    m_h = (m_hh**(3/2) + m_lh**(3/2))**(2/3)

    # ASSUMPTION: The task computes a single "DOS relative effective mass m_r (unitless)"
    # by combining the electron and hole DOS masses into a reduced effective mass
    # m_r = (m_e * m_h) / (m_e + m_h). This is the standard definition for
    # a combined/relative DOS effective mass used widely in semiconductor physics.
    # The exact form is the normally-encountered harmonic-mean-like expression.
    mr = (m_e * m_h) / (m_e + m_h)
    return mr
