import numpy as np

def m_eff(x: float, m0: float = 1.0) -> float:
    """
    Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.

    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).

    Output:
    mr (float): Effective mass of GaAlAs.
    """

    # ASSUMPTION: The formulas use x directly; no clamping or validation of mole fraction range.
    # ASSUMPTION: The electron rest mass m0 factors out; using m0=1 yields the unitless relative mass.

    # Effective masses in units of m0
    m_e = 0.0637 + 0.083 * x
    m_lh = 0.087 + 0.063 * x
    m_hh = 0.50 + 0.29 * x

    # Density-of-states effective mass for degenerate heavy- and light-hole bands
    # (cited: S-002#p3)
    m_h = (m_hh**1.5 + m_lh**1.5)**(2.0/3.0)

    # Reduced effective mass for direct band-to-band transition
    # (cited: S-001#p5)
    m_r = (m_e * m_h) / (m_e + m_h)

    # ASSUMPTION: The "density of states (DOS) relative effective mass" requested is this
    # reduced effective mass m_r (unitless when m0=1). No further combination rule is stated.
    return m_r
