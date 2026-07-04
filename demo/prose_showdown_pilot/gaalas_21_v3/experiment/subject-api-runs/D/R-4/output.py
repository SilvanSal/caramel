import numpy as np

def m_eff(x, m0=1.0):
    # Calculations of the constituent effective masses
    me = (0.0637 + 0.083 * x) * m0
    mhh = (0.50 + 0.29 * x) * m0
    mlh = (0.087 + 0.063 * x) * m0

    # Density-of-states effective mass for the degenerate valence bands
    mh = (mhh**(3/2) + mlh**(3/2))**(2/3)

    # ASSUMPTION: The task's target "DOS relative effective mass m_r" is the reduced effective mass
    # for a direct band-to-band transition, composed as m_r = (me * mh) / (me + mh).
    # This interpretation is consistent with the binding claim in S-001#p5 describing m_r^*.
    mr = (me * mh) / (me + mh)

    # ASSUMPTION: The output is required to be unitless as defined in the task instruction.
    # The masses m0 cancel out in the ratio, leaving a unitless value.
    return mr
