import numpy as np

def m_eff(x, m0):
    '''
    Calculates the density-of-states (DOS) relative effective mass of AlGaAs
    for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in AlGaAs.
    m0 (float): electron rest mass.
    Output:
    mr (float): DOS relative effective mass of AlGaAs (unitless).
    '''
    # Effective masses in units of m0 as given in the table/description
    m_e = (0.0637 + 0.083 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0

    # Density-of-states effective mass for holes
    # bound: from claim in S-002#p3: m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    m_h = (m_hh**(3.0/2.0) + m_lh**(3.0/2.0))**(2.0/3.0)

    # ASSUMPTION: The DOS relative effective mass m_r is defined as the product
    # of the electron and hole density-of-states effective masses divided by m0,
    # i.e., m_r = (m_e * m_h) / m0, which yields a dimensionless quantity as requested.
    # (The specific rule to combine m_e and m_h is not provided in the binding claims.)
    m_r = (m_e * m_h) / m0
    return m_r
