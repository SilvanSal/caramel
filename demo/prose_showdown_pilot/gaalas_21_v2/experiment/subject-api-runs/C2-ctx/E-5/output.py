import numpy as np

def m_eff(x, m0):
    """
    Calculates the density-of-states (DOS) relative effective mass (unitless)
    of Al_xGa_{1-x}As, given the effective electron mass m_e, heavy hole mass
    m_hh, and light hole mass m_lh.

    The DOS effective mass for the two degenerate hole bands is
    m_h* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)  (cite: S-002#p3).
    The task describes the output mr as a unitless "relative effective mass"
    dividing the combined DOS effective mass by the electron rest mass m0.
    # ASSUMPTION: The final mr is defined as sqrt(m_e * m_h*) / m0,
    i.e., the geometric mean of the electron and hole DOS effective masses,
    normalized by m0. This corresponds to the effective mass that appears
    in the intrinsic carrier concentration formula
    n_i ~ (m_e* m_h*)^(3/4) (cite: S-002#p3), which implies a DOS
    relative effective mass of (m_e* m_h*)^(1/2) / m0.
    """

    # Effective masses in units of m0 from the problem statement table.
    # For Al_xGa_{1-x}As:
    m_e_over_m0 = 0.0637 + 0.083 * x   # electron
    m_hh_over_m0 = 0.50 + 0.29 * x     # heavy hole
    m_lh_over_m0 = 0.087 + 0.063 * x   # light hole

    # Hole density-of-states effective mass in units of m0,
    # using the rule for two degenerate bands (cite: S-002#p3):
    m_h_over_m0 = (m_hh_over_m0**(1.5) + m_lh_over_m0**(1.5))**(2.0/3.0)

    # ASSUMPTION: The DOS relative effective mass is the geometric mean
    # of the electron and hole DOS effective masses, divided by m0.
    # This yields a dimensionless number.
    mr = np.sqrt(m_e_over_m0 * m_h_over_m0)

    return mr
