import numpy as np
from scipy.constants import epsilon_0, c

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
    # Step 1: Compute the wavenumber k in vacuum (surrounding medium assumed vacuum). -- cite: [S-002#p1]
    k = 2.0 * np.pi / l

    # Step 2: Compute the quasi-static polarizability alpha of each nanosphere using
    # the Clausius-Mossotti relation. -- cite: [S-001#p1]
    alpha = 4.0 * np.pi * epsilon_0 * a**3 * (n**2 - 1.0) / (n**2 + 2.0)

    # Step 3: Compute the squared magnitude of the trapping field amplitude |E_trap|^2.
    # Both traps have the same power, so use P[0] (or P[1]). -- cite: [S-003#p3]
    # ASSUMPTION: Both traps have identical power as specified by P list; using P[0] for |E_trap|^2.
    P_val = P[0]
    E_trap_sq = 4.0 * P_val / (np.pi * w**2 * c * epsilon_0)

    # Step 4: Compute the magnitude of the induced dipole moment of one particle (identical for both).
    # Dipole orientation is along the polarization direction phi.
    # ASSUMPTION: trapping field is real and in phase at particle positions; use magnitude p = alpha * sqrt(|E_trap|^2).
    # -- cite: [S-003#p4]
    p_mag = alpha * np.sqrt(E_trap_sq)

    # Step 5: For two dipoles polarized perpendicular to the separation vector R
    # (ASSUMPTION: polarization phi is perpendicular to separation vector R, as task states same polarization
    # and standard optical binding configuration implies perpendicular arrangement -- see [S-002#p2]),
    # compute the parallel component of the electric field of dipole 1 at dipole 2 location,
    # E_perp(R). -- cite: [S-002#p2]
    # Note: p in the formula is the magnitude p_mag.
    # E_perp(R) = (p / (4 * pi * epsilon_0)) * (k^2 / R + i * k / R^2 - 1 / R^3) * exp(i * k * R)

    # Step 6: Compute the derivative of E_perp with respect to R.
    # dE_perp/dR = (p / (4 * pi * epsilon_0)) * exp(i * k * R) *
    #              [ i * k * (k**2 / R + 1j * k / R**2 - 1.0 / R**3)
    #                + (-k**2 / R**2 - 2.0 * 1j * k / R**3 + 3.0 / R**4) ]
    # This is computed analytically from the formula in S-002#p2. -- cite: [S-002#p2, S-003#p1]

    # Precompute common factor
    common_factor = p_mag / (4.0 * np.pi * epsilon_0)
    
    # Compute E_perp (for reference, though only derivative is needed for force)
    # E_perp = common_factor * (k**2 / R + 1j * k / R**2 - 1.0 / R**3) * np.exp(1j * k * R)
    
    # Compute derivative dE_perp/dR
    term_inner = k**2 / R + 1j * k / R**2 - 1.0 / R**3
    term_derivative_inner = 1j * k * term_inner + (-k**2 / R**2 - 2.0 * 1j * k / R**3 + 3.0 / R**4)
    dE_perp_dR = common_factor * np.exp(1j * k * R) * term_derivative_inner

    # Step 7: Compute the optical binding force magnitude along R.
    # The time-averaged force on dipole 2 due to field from dipole 1 is:
    # F = (1/2) * Re{ p * grad(E*) } along R. With p real, F = (p/2) * Re{ dE_perp_dR }.
    # -- cite: [S-003#p1]
    F = 0.5 * p_mag * np.real(dE_perp_dR)

    return F
