import numpy as np

def m_eff(x, m0):
    """
    Calculates the DOS relative effective mass of Al_x Ga_{1-x} As for a given aluminum mole fraction x.
    
    The valence-band DOS effective mass is computed by combining the heavy-hole (hh) and light-hole (lh)
    masses according to the standard m^(3/2) rule, and then the reduced effective mass between this
    combined hole DOS mass and the electron mass is returned.

    Input:
    x (float): Aluminum mole fraction in AlGaAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).

    Output:
    mr (float): DOS relative effective mass of AlGaAs (in units of m0).
    """
    # Electron effective mass
    me = (0.0637 + 0.083 * x) * m0
    # Heavy-hole effective mass
    mhh = (0.50 + 0.29 * x) * m0
    # Light-hole effective mass
    mlh = (0.087 + 0.063 * x) * m0

    # Combined valence-band DOS effective mass
    # mv_dos = (mhh^(3/2) + mlh^(3/2))^(2/3)
    mv_dos = (mhh ** (3.0 / 2.0) + mlh ** (3.0 / 2.0)) ** (2.0 / 3.0)

    # Reduced effective mass for the density of states
    mr = (me * mv_dos) / (me + mv_dos)
    return mr
