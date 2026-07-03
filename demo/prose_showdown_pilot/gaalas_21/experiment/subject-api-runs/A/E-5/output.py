import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the density-of-states (DOS) relative effective mass of AlGaAs
    for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in AlxGa1-xAs.
    m0 (float): electron rest mass (unitless, default is 1.0).
    Output:
    mr (float): DOS relative effective mass (unitless).
    """
    # Effective masses as functions of x
    m_e = (0.0637 + 0.083 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0

    # Density-of-states effective mass for holes
    # m_h_dos = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    m_h_dos = (m_hh**1.5 + m_lh**1.5)**(2.0 / 3.0)

    # Reduced effective mass for the density of states
    # Usually the DOS relative effective mass mr is defined similarly to the
    # density-of-states reduced mass used in optical transition theory,
    # often given as mr = (m_e * m_h_dos) / (m_e + m_h_dos) but
    # in many contexts (like SciCode DOS effective mass) it is taken as
    # the combined DOS mass: mr = (m_e * m_h)^(2/3) ? 
    # Let's check standard definitions. Commonly, for the joint density of states,
    # the reduced mass is m_r = (m_e * m_h) / (m_e + m_h).
    # However, the task says "DOS relative effective mass m_r (unitless)",
    # "Take in the functions of the corresponding effective masses in the table."
    # The table formula likely refers to the standard reduced effective mass.
    mr = (m_e * m_h_dos) / (m_e + m_h_dos)
    return mr
