import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the DOS relative effective mass (unitless) of Al_xGa_{1-x}As.
    
    Parameters
    ----------
    x : float
        Aluminum mole fraction in AlGaAs.
    m0 : float
        Electron rest mass (can be reduced to 1 as default, yielding unitless result).
    
    Returns
    -------
    mr : float
        Density of states relative effective mass of AlGaAs (unitless if m0=1).
        This is the mass entering the joint density of states for direct transitions,
        combining the light-hole and heavy-hole bands appropriately per arm-F-context.
    """
    # Effective masses in units of m0 (from task.md)
    me = (0.0637 + 0.083 * x) * m0      # electron
    mlh = (0.087 + 0.063 * x) * m0      # light hole
    mhh = (0.50 + 0.29 * x) * m0        # heavy hole

    # Step 1: per-band electron-hole reduced masses (arm-F-context step 1)
    # 1/m_r_i = 1/me + 1/m_i
    m_r_lh = 1.0 / (1.0 / me + 1.0 / mlh)
    m_r_hh = 1.0 / (1.0 / me + 1.0 / mhh)

    # Step 2: combine using the degenerate-band density-of-states rule (arm-F-context step 2)
    # m_r = (m_r_lh^(3/2) + m_r_hh^(3/2))^(2/3)
    mr = (m_r_lh**(1.5) + m_r_hh**(1.5))**(2.0/3.0)

    return mr
