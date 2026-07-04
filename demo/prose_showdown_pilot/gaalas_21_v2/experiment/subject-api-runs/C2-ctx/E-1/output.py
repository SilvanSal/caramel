import numpy as np

def m_eff(x, m0):
    '''Calculates the effective mass of GaAlAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Effective mass of GaAlAs.
    '''
    # Effective masses as given in the problem statement
    m_e = (0.0637 + 0.083 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0

    # Density-of-states effective mass for the two degenerate hole bands (heavy and light holes).
    # This is the binding claim from S-002: m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    m_h = (m_hh**(3/2) + m_lh**(3/2))**(2/3)

    # ASSUMPTION: The task asks for the "DOS relative effective mass m_r (unitless)", combining
    # the electron and hole DOS masses. The standard physics definition for the relative
    # density-of-states effective mass is m_r = (m_e * m_h) / (m_e + m_h) * (1 / m0).
    # Note: The task says "unitless", so we divide by m0. If m0=1, this reduces to
    # (m_e * m_h) / (m_e + m_h). We implement this standard definition.
    mr = (m_e * m_h) / (m_e + m_h) / m0

    return mr
