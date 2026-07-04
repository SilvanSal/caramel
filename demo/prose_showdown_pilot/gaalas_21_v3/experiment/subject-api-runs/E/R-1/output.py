import numpy as np

def m_eff(x, m0):
    # Electron effective mass (as given in the task)
    m_e = (0.0637 + 0.083 * x) * m0

    # Light-hole effective mass (as given in the task)
    m_lh = (0.087 + 0.063 * x) * m0

    # Heavy-hole effective mass (as given in the task)
    m_hh = (0.50 + 0.29 * x) * m0

    # Step 1: Form electron-hole reduced mass for each hole band pairwise.
    # Reduced mass rule: m_r_i = (m_e * m_i) / (m_e + m_i)
    m_r_lh = (m_e * m_lh) / (m_e + m_lh)
    m_r_hh = (m_e * m_hh) / (m_e + m_hh)

    # Step 2: Combine the two per-band reduced masses using the
    # degenerate-band density-of-states rule:
    # m_r = (m_r_lh^(3/2) + m_r_hh^(3/2))^(2/3)
    m_r_lh_term = np.power(m_r_lh, 1.5)
    m_r_hh_term = np.power(m_r_hh, 1.5)

    mr = np.power(m_r_lh_term + m_r_hh_term, 2.0 / 3.0)

    # Return the unitless relative effective mass
    if m0 != 0.0:
        # Ensure the output unit is relative to m0
        return mr / m0
    return mr
