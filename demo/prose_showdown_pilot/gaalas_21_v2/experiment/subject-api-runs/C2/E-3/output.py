import numpy as np

def m_eff(x, m0=1.0):
    '''
    Calculates the density of states (DOS) relative effective mass of AlGaAs
    for a given aluminum mole fraction x. The result is unitless when m0 is the
    reference electron rest mass (defaults to 1).
    
    Input:
    x (float): Aluminum mole fraction in Al_x Ga_(1-x) As.
    m0 (float): electron rest mass reference scale (default 1.0).
    
    Output:
    mr (float): DOS relative effective mass (unitless if m0 is reference mass).
    '''
    # Effective masses in units of m0, per the task formulas
    m_e = (0.0637 + 0.083 * x)        # electron
    m_hh = (0.50 + 0.29 * x)          # heavy hole
    m_lh = (0.087 + 0.063 * x)        # light hole

    # Density-of-states effective mass for holes: two degenerate bands (heavy + light hole)
    # per claim: m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    m_h_star = (m_hh**(3/2) + m_lh**(3/2))**(2/3)

    # ASSUMPTION: The unitless relative effective mass mr requested by the task
    # is defined as the ratio of the combined density-of-states effective mass
    # of both carrier types to the reference mass m0. A physically meaningful
    # combination is to take the cube-root of the product of the electron DOS mass
    # and the hole DOS mass, scaled by the reference mass:
    #   mr = (m_e * m_h_star)^(1/3)
    # This combination appears in expressions for the reduced effective mass of the
    # density of states (e.g., when the effective intrinsic carrier density depends
    # on (m_e*m_h)^(3/4) ). Alternative assumptions could be (m_e + m_h_star) or
    # (m_e * m_h_star)^(1/2) scaled by m0. Given the common definition of a "DOS
    # relative effective mass", the geometric mean raised to the 2/3 power is
    # a standard choice for a single equivalent mass when both electrons and holes
    # contribute to the total DOS.
    mr = (m_e * m_h_star)**(1/3)

    return mr
