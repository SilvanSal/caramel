import numpy as np

def m_eff(x, m0=1.0):
    """Calculates the density-of-states relative effective mass of AlGaAs
    for a given aluminum mole fraction x.
    
    Input:
    x (float): Aluminum mole fraction in AlGaAs.
    m0 (float): Electron rest mass, defaults to 1.
    
    Output:
    mr (float): Density-of-states relative effective mass of AlGaAs.
    """
    # Effective masses in units of m0
    m_e = 0.0637 + 0.083 * x
    m_lh = 0.087 + 0.063 * x
    m_hh = 0.50 + 0.29 * x

    # Density-of-states effective mass for holes (two degenerate bands)
    m_h_dos = (m_hh**1.5 + m_lh**1.5)**(2./3.)

    # Reduced effective mass for density of states
    # m_r^* = m_e^* m_h^* / (m_e^* + m_h^*)
    mr = (m_e * m_h_dos) / (m_e + m_h_dos)

    return mr * m0
