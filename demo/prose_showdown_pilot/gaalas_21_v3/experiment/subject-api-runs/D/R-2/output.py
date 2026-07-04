import numpy as np

def m_eff(x, m0=1.0):
    # ASSUMPTION: The task's "DOS relative effective mass mr" is the total
    # density-of-states effective mass for the combined valence bands
    # (heavy-hole and light-hole), expressed in units of m0.
    # The binding claims provide:
    #   1) m_h* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)  [S-002]
    #   2) m_r* = (m_e* * m_h*) / (m_e* + m_h*)       [S-001]
    # However, the claims do NOT state how these compose into a single
    # unitless "DOS relative effective mass" (e.g., whether it should be
    # m_r*/m0, m_h*/m0, some combination of both, or something else).
    # ASSUMPTION: The function returns the combined density-of-states
    # effective mass for holes m_h* divided by m0, i.e., the unitless
    # hole effective mass, which is the most common interpretation of a
    # "DOS effective mass" when heavy and light holes are given and no
    # explicit reduction with the electron mass is specified.

    # electron effective mass
    me = (0.0637 + 0.083 * x) * m0

    # light-hole effective mass
    mlh = (0.087 + 0.063 * x) * m0

    # heavy-hole effective mass
    mhh = (0.50 + 0.29 * x) * m0

    # combined DOS effective mass for the two degenerate hole bands
    # (binding claim from S-002)
    mh_star = (mhh**(3.0/2.0) + mlh**(3.0/2.0))**(2.0/3.0)

    # Unitless relative effective mass
    mr = mh_star / m0
    return mr
