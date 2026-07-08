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
    # S-002#p1: wavenumber in surrounding medium (vacuum assumed)
    k = 2 * np.pi / l

    # S-001#p1: quasi-static polarizability (Clausius-Mossotti)
    alpha = 4 * np.pi * epsilon_0 * a**3 * (n**2 - 1) / (n**2 + 2)

    # Traps have identical power (P[0] == P[1] assumed, using P[0])
    P0 = P[0]

    # S-003#p3: squared magnitude of trapping field amplitude
    E_trap_sq = 4 * P0 / (np.pi * w**2 * c * epsilon_0)

    # S-003#p4: magnitude of induced dipole moment (identical for both)
    p_mag = alpha * np.sqrt(E_trap_sq)

    # S-002#p2: field component parallel to dipoles (perpendicular to R)
    # E_perp(R) = (p / (4*pi*epsilon_0)) * (k^2/R + i*k/R^2 - 1/R^3) * exp(i*k*R)
    prefactor = p_mag / (4 * np.pi * epsilon_0)
    term = (k**2 / R) + (1j * k / R**2) - (1 / R**3)
    # E_perp is complex
    # E_perp = prefactor * term * np.exp(1j * k * R)

    # Derivative dE_perp/dR derived analytically from S-002#p2:
    # dE_perp/dR = (p/(4*pi*epsilon_0)) * exp(i*k*R) *
    #   [ i*k*(k^2/R + i*k/R^2 - 1/R^3) + (-k^2/R^2 - 2*i*k/R^3 + 3/R^4) ]
    bracket = (1j * k * term) + (-k**2 / R**2 - 2j * k / R**3 + 3 / R**4)
    dE_perp_dR = prefactor * np.exp(1j * k * R) * bracket

    # S-003#p1: time-averaged force F = (1/2) * Re{ p * conj(grad(E)) }
    # With p real and positive (phase of trapping field absorbed), F = (p/2) * Re{ conj(dE/dR) }
    # Re{conj(z)} = Re{z}, so F = (p_mag / 2) * np.real(dE_perp_dR)
    F = 0.5 * p_mag * np.real(dE_perp_dR)

    return F
