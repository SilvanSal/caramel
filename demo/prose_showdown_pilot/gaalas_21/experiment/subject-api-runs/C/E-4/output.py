import numpy as np

def m_eff(x, m0=1.0):
    '''
    Calculates the DOS relative effective mass of AlGaAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Relative effective mass of AlGaAs (unitless, divided by m0).
    '''
    # Effective masses from task description (in units of m0)
    m_e = (0.0637 + 0.083 * x)
    m_lh = (0.087 + 0.063 * x)
    m_hh = (0.50 + 0.29 * x)

    # 1. Combined density-of-states effective mass for holes
    #    Formula: m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    #    (cite: S-002#p3)
    m_h_dos = (m_hh**1.5 + m_lh**1.5)**(2.0 / 3.0)

    # The DOS effective mass for electrons is just m_e (single conduction band for GaAs-like)
    m_e_dos = m_e

    # 2. The DOS relative effective mass mr for bands is defined by
    #    the reduced effective mass m_r^* entering the joint density of states:
    #    m_r^* = (m_e^* * m_h^*) / (m_e^* + m_h^*)
    #    (cite: S-001#p5)
    # Here we use the DOS masses for electrons and holes.
    mr = (m_e_dos * m_h_dos) / (m_e_dos + m_h_dos)

    # Return the reduced mass normalized by m0 (so dimensionless)
    return mr
