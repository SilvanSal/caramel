import numpy as np

def m_eff(x, m0=1.0):
    # Electron effective mass (equation from task.md)
    me = (0.0637 + 0.083 * x) * m0
    # Light-hole effective mass (equation from task.md)
    mlh = (0.087 + 0.063 * x) * m0
    # Heavy-hole effective mass (equation from task.md)
    mhh = (0.50 + 0.29 * x) * m0

    # Step 1: Form per-band electron-hole reduced masses
    #   Source: S-001#p5 reduced effective mass formula: m_r = (m_e * m_h) / (m_e + m_h)
    #   Arm-F#step1: For each hole band i in {lh, hh}, form the electron-hole reduced mass for that band alone
    mr_lh = (me * mlh) / (me + mlh)
    mr_hh = (me * mhh) / (me + mhh)

    # Step 2: Combine the two per-band reduced masses using the degenerate-band density-of-states rule
    #   Source: Arm-F#step2: m_r = (m_r_lh^(3/2) + m_r_hh^(3/2))^(2/3)
    #   Reasoning: S-002#p3 gives the DOS effective mass combination for two degenerate hole bands
    #   Applied here to the per-band reduced masses, yielding the combined DOS relative effective mass.
    mr = (mr_lh**(3/2) + mr_hh**(3/2))**(2/3)

    # Return the unitless relative effective mass (normalized by m0 if m0 is not 1)
    # Since m0 is typically 1 for relative masses, mr is already unitless.
    return mr / m0 if m0 != 1.0 else mr
