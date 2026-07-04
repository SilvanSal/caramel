import numpy as np

def m_eff(x, m0):
    me = (0.0637 + 0.083 * x) * m0
    mhh = (0.50 + 0.29 * x) * m0
    mlh = (0.087 + 0.063 * x) * m0
    # ASSUMPTION: The relative DOS effective mass mr is computed as the unitless ratio
    # of the combined DOS effective mass to m0. The combined hole DOS effective mass m_h*
    # is computed from the heavy-hole and light-hole masses using the standard relation
    # for degenerate bands: m_h* = (mhh**(3/2) + mlh**(3/2))**(2/3).
    # ASSUMPTION: The final relative effective mass mr is computed as the *sum* of the
    # electron effective mass and the combined hole effective mass, divided by m0
    # (i.e., mr = (me + m_h*)/m0). This is the only combination that yields a unitless
    # DOS effective mass that can be interpreted as a relative effective mass.
    m_h = (mhh**(1.5) + mlh**(1.5))**(2.0/3.0)
    mr = (me + m_h) / m0
    return mr
