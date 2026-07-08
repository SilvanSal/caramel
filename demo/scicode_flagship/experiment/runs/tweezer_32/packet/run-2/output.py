def binding_force(P, phi, R, l, w, a, n):
    import numpy as np
    from scipy.constants import epsilon_0, c

    # Step 1: Wavenumber in vacuum (surrounding medium assumed vacuum) -- cite: [S-002#p1]
    k = 2 * np.pi / l

    # Step 2: Quasi-static polarizability (Clausius-Mossotti) -- cite: [S-001#p1]
    alpha = 4 * np.pi * epsilon_0 * a**3 * (n**2 - 1) / (n**2 + 2)

    # Step 3: Squared magnitude of trapping field amplitude -- cite: [S-003#p3]
    # ASSUMPTION: both traps have same power; using P[0] (assuming identical traps) but taking average
    # or symmetrically: the field amplitude is the same for both. Use P[0] (both identical).
    P0 = P[0]
    abs_E_trap_sq = 4 * P0 / (np.pi * w**2 * c * epsilon_0)

    # Step 4: Magnitude of induced dipole moment -- cite: [S-003#p4, S-002#p2]
    # ASSUMPTION: trapping field is real and in phase at particle positions; p = alpha * sqrt(|E_trap|^2)
    p = alpha * np.sqrt(abs_E_trap_sq)
    # ASSUMPTION: dipole moment orientation from phi; dipoles align with polarization.
    # Polarization vector lies in transverse plane: [cos(phi), sin(phi), 0]
    # Not needed explicitly for force magnitude along R under perpendicular-to-R assumption.

    # Step 5: Electric field component parallel to dipoles (perpendicular to R) -- cite: [S-002#p2]
    # ASSUMPTION: polarization phi is perpendicular to separation vector R.
    # Formula from S-002#p2 for E_perp(R):
    E_perp = (p / (4 * np.pi * epsilon_0)) * (k**2 / R + 1j * k / R**2 - 1 / R**3) * np.exp(1j * k * R)

    # Step 6: Derivative of E_perp with respect to R -- cite: [S-002#p2]
    # Analytical derivative:
    # dE_perp/dR = (p/(4*pi*epsilon_0)) * exp(i*k*R) * [ i*k*(k^2/R + i*k/R^2 - 1/R^3) + (-k^2/R^2 - 2*i*k/R^3 + 3/R^4) ]
    term = (p / (4 * np.pi * epsilon_0)) * np.exp(1j * k * R)
    bracket = 1j * k * (k**2 / R + 1j * k / R**2 - 1 / R**3) + (-k**2 / R**2 - 2 * 1j * k / R**3 + 3 / R**4)
    dE_perp_dR = term * bracket

    # Step 7: Optical binding force along R -- cite: [S-003#p1, S-002#p2]
    # F = (1/2) * Re{ p * conjugate(dE_perp/dR) }
    # Since p is real, F = (p/2) * Re{ dE_perp_dR } (because Re{conj(z)} = Re{z})
    F = 0.5 * p * np.real(dE_perp_dR)

    return F
