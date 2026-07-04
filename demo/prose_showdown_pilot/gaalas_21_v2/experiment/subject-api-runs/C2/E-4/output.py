import numpy as np

def m_eff(x, m0):
    '''
    Calculates the density-of-states (DOS) relative effective mass of AlGaAs
    for a given aluminum mole fraction x.  This is a unitless quantity
    obtained by combining the DOS effective masses for electrons and holes.

    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): DOS relative effective mass of GaAlAs (unitless).
    '''

    # Effective masses in units of m0
    # ASSUMPTION: The electron effective mass m_e is taken directly as the
    # DOS effective mass for conduction bands.
    m_e = 0.0637 + 0.083 * x
    # Heavy-hole effective mass
    m_hh = 0.50 + 0.29 * x
    # Light-hole effective mass
    m_lh = 0.087 + 0.063 * x

    # Density-of-states effective mass for two degenerate hole bands
    # This is the binding claim from S-002.
    m_h = (m_hh**(3/2) + m_lh**(3/2))**(2/3)

    # ASSUMPTION: The total electron rest mass refers to the combined density of
    # states for both electrons and holes, represented here as (m_e * m_h) / m0.
    # The task requests a unitless DOS relative effective mass.
    # We compute the combined DOS mass in units of m0, then normalize by m0
    # to make it unitless.
    mr = (m_e * m_h) / m0

    return mr
