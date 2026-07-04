import numpy as np

def m_eff(x, m0):
    # Electron effective mass given by the task
    m_e = (0.0637 + 0.083 * x) * m0
    # Heavy hole mass
    m_hh = (0.50 + 0.29 * x) * m0
    # Light hole mass
    m_lh = (0.087 + 0.063 * x) * m0

    # Density-of-states effective mass for the two degenerate hole bands (heavy and light)
    # Claim: m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)  (cite: S-002#p3)
    m_h = np.power(np.power(m_hh, 1.5) + np.power(m_lh, 1.5), 2.0/3.0)

    # Reduced effective mass for direct band-to-band transition
    # Claim: m_r^* = (m_e^* * m_h^*) / (m_e^* + m_h^*)  (cite: S-001#p5)
    # ASSUMPTION: The requested unitless relative effective mass mr is defined as m_r^* / m0.
    m_r_actual = (m_e * m_h) / (m_e + m_h)
    mr = m_r_actual / m0

    return mr
