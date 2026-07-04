import numpy as np

def m_eff(x, m0):
    '''
    Calculates the DOS relative effective mass of AlGaAs for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in AlGaAs.
    m0 (float): electron rest mass (default=1 for relative mass, but can be physical).
    Output:
    mr (float): DOS relative effective mass of AlGaAs (unitless if m0=1, otherwise in kg).
    '''
    # Effective masses in units of m0
    me_star = (0.0637 + 0.083 * x) * m0
    mhh_star = (0.50 + 0.29 * x) * m0
    mlh_star = (0.087 + 0.063 * x) * m0

    # DOS effective mass for holes (see Eq. 12-17 in S-002)
    mh_star = (mhh_star**1.5 + mlh_star**1.5)**(2.0/3.0)

    # Reduced effective mass (see Eq. 13-15 in S-001)
    mr = (me_star * mh_star) / (me_star + mh_star)

    return mr
