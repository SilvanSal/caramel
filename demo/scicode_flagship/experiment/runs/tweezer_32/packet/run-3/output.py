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
    # Step 1: Compute wavenumber k = 2*pi/l in vacuum (S-002#p1)
    # ASSUMPTION: surrounding medium is vacuum.
    k = 2.0 * np.pi / l

    # Step 2: Quasi-static polarizability (Clausius-Mossotti) (S-001#p1)
    alpha = 4.0 * np.pi * epsilon_0 * a**3 * (n**2 - 1.0) / (n**2 + 2.0)

    # The two traps have the same beam parameters and the same power P[0] == P[1] (identical traps)
    # Step 3: Compute squared magnitude of the trapping field amplitude (S-003#p3)
    # |E_trap|^2 = 4 * P / (pi * w^2 * c * epsilon_0)
    # ASSUMPTION: both traps are identical, use P[0] for both.
    E_trap_sq = 4.0 * P[0] / (np.pi * w**2 * c * epsilon_0)

    # Step 4: Magnitude of induced dipole moment (identical for both) (S-003#p4)
    # ASSUMPTION: trapping field is real and in phase at particle positions.
    p_mag = alpha * np.sqrt(E_trap_sq)
    # Orientation along phi (not needed explicitly for the scalar binding force along R).
    # ASSUMPTION: polarization phi is perpendicular to separation vector R.

    # Step 5: Electric field of dipole 1 at dipole 2 location, parallel component,
    # for dipoles perpendicular to R (S-002#p2)
    # E_perp(R) = (p / (4*pi*epsilon_0)) * (k^2/R + i*k/R^2 - 1/R^3) * exp(i*k*R)
    prefactor = p_mag / (4.0 * np.pi * epsilon_0)
    # We will compute using complex numbers.
    term = (k**2 / R) + 1j * k / R**2 - 1.0 / R**3
    # E_perp = prefactor * term * exp(i*k*R)  (complex)

    # Step 6: Derivative of E_perp(R) with respect to R (analytical derivative from recipe)
    # dE_perp/dR = prefactor * exp(i*k*R) * [ i*k*(k^2/R + i*k/R^2 - 1/R^3) + (-k^2/R^2 - 2*i*k/R^3 + 3/R^4) ]
    dterm_dR = (1j * k * term) + (-k**2 / R**2 - 2j * k / R**3 + 3.0 / R**4)
    dE_perp_dR = prefactor * np.exp(1j * k * R) * dterm_dR

    # Step 7: Optical binding force along R (S-003#p1)
    # F = (1/2) * Re{ p * conjugate(dE_perp/dR) }
    # Since p_mag is real, F = (p_mag / 2) * Re{ conjugate(dE_perp_dR) } = (p_mag / 2) * Re{ dE_perp_dR }
    F = 0.5 * p_mag * np.real(dE_perp_dR)

    return F
