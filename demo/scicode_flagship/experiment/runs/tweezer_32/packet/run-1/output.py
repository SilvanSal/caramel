def binding_force(P, phi, R, l, w, a, n):
    '''Function to calculate the optical binding force between two trapped nanospheres.
    Input
    P : list of length 2
        Power of the two optical traps.
    phi : float
        Polarization direction of the optical traps.
    R : float
        Distance between the trapped nanospheres.
    l : float
        Wavelength of the optical traps.
    w : float
        Beam waist of the optical traps.
    a : float
        Radius of the trapped microspheres.
    n : float
        Refractive index of the trapped microspheres.
    Output
    F : float
        The optical binding force between two trapped nanospheres.
    '''
    # 1. Compute wavenumber k in vacuum [S-002#p1]
    k = 2 * np.pi / l
    
    # 2. Quasi-static polarizability (Clausius-Mossotti) [S-001#p1]
    alpha = 4 * np.pi * epsilon_0 * a**3 * (n**2 - 1) / (n**2 + 2)
    
    # Use the power from the first trap (identical traps assumed) [S-003#p3]
    P_trap = P[0]
    
    # 3. Squared magnitude of trapping field amplitude [S-003#p3]
    E_trap_sq = 4 * P_trap / (np.pi * w**2 * c * epsilon_0)
    
    # 4. Magnitude of induced dipole moment [S-003#p4]
    p = alpha * np.sqrt(E_trap_sq)
    
    # 5. Electric field component E_perp at distance R [S-002#p2]
    # ASSUMPTION polarization phi is perpendicular to separation vector R
    prefactor = p / (4 * np.pi * epsilon_0)
    term = k**2 / R + 1j * k / R**2 - 1 / R**3
    exp_factor = np.exp(1j * k * R)
    E_perp = prefactor * term * exp_factor
    
    # 6. Derivative of E_perp with respect to R [S-002#p2]
    dterm_dR = 1j * k * term + (-k**2 / R**2 - 2j * k / R**3 + 3 / R**4)
    dE_perp_dR = prefactor * dterm_dR * exp_factor
    
    # 7. Optical binding force [S-003#p1]
    # F = (1/2) * Re{ p * conj(dE_perp/dR) } = (p/2) * Re{ dE_perp/dR } for real p
    F = 0.5 * p * np.real(dE_perp_dR)
    
    return F
