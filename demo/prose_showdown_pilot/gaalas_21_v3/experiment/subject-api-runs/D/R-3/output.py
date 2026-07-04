import numpy as np

def m_eff(x, m0=1.0):
    '''
    Calculates the density-of-states relative effective mass of AlGaAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in AlGaAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): DOS relative effective mass of AlGaAs (unitless).
    '''
    # Band effective masses in units of m0
    m_e = 0.0637 + 0.083 * x
    m_lh = 0.087 + 0.063 * x
    m_hh = 0.50 + 0.29 * x

    # ASSUMPTION: The hole density-of-states effective mass for the degenerate
    # heavy-hole and light-hole bands is combined via
    # m_h = (m_{hh}^{3/2} + m_{lh}^{3/2})^{2/3}
    # as given in the source S-002.
    m_h = (m_hh**(3.0/2.0) + m_lh**(3.0/2.0))**(2.0/3.0)

    # ASSUMPTION: The "DOS relative effective mass" requested is the
    # combined reduced effective mass for the electron and the combined hole
    # density of states, defined as m_r^* = (m_e^* * m_h^*) / (m_e^* + m_h^*),
    # normalized by m0. Since the input masses are already in units of m0
    # and m0 defaults to 1, the result is directly the unitless relative mass.
    mr = (m_e * m_h) / (m_e + m_h)

    return mr
