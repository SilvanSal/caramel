def m_eff(x, m0=1.0):
    """Calculates the density-of-states (DOS) relative effective mass for Al_xGa_{1-x}As.

    The function computes the conduction-band effective mass and combines
    the heavy-hole and light-hole masses into a valence-band DOS effective mass
    using the standard m^{3/2} rule, then returns their reduced effective mass.

    Args:
        x (float): Aluminum mole fraction in AlGaAs.
        m0 (float): Electron rest mass (default 1.0 for dimensionless ratio).

    Returns:
        mr (float): DOS relative effective mass.
    """
    me = (0.0637 + 0.083 * x) * m0
    mhh = (0.50 + 0.29 * x) * m0
    mlh = (0.087 + 0.063 * x) * m0

    # Valence-band DOS effective mass from heavy and light hole bands
    mv_dos = (mhh ** (3.0 / 2.0) + mlh ** (3.0 / 2.0)) ** (2.0 / 3.0)

    # Reduced effective mass for the joint density of states
    mr = (me * mv_dos) / (me + mv_dos)

    return mr
