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
    # Step 1: wavenumber k = 2*pi/l  -- cite: [S-002#p1]
    k = 2.0 * np.pi / l

    # Step 2: quasi-static polarizability alpha  -- cite: [S-001#p1]
    alpha = 4.0 * np.pi * epsilon_0 * (a**3) * (n**2 - 1.0) / (n**2 + 2.0)

    # Step 3: squared magnitude of trapping field amplitude for each trap
    # |E_trap|^2 = 4 * P / (pi * w^2 * c * epsilon_0)  -- cite: [S-003#p3]
    # ASSUMPTION: Nanospheres located at the beam waist
    E2_0 = 4.0 * P[0] / (np.pi * w**2 * c * epsilon_0)
    E2_1 = 4.0 * P[1] / (np.pi * w**2 * c * epsilon_0)

    # Step 4: polarization unit vector
    # ASSUMPTION: Propagation along z, zero phase offset
    e_pol = np.array([np.cos(phi), np.sin(phi), 0.0], dtype=complex)

    # Step 5: induced dipole moments p_i = alpha * E_trap_i  -- cite: [S-003#p4]
    p0 = alpha * np.sqrt(E2_0) * e_pol
    p1 = alpha * np.sqrt(E2_1) * e_pol

    # Step 6: Coordinate system: particle 0 at origin, particle 1 at (R, 0, 0)
    # ASSUMPTION: Direction of separation vector is along x-axis
    n_hat = np.array([1.0, 0.0, 0.0], dtype=complex)  # unit vector from 0 to 1

    # Step 7 & 10: Field from p1 at the location of p0 and its derivative w.r.t. R
    # E_0_1 = (1/(4*pi*epsilon_0)) * { k^2 (n_hat x p1) x n_hat * exp(i k R)/R
    #         + [3 n_hat (n_hat . p1) - p1] * (1/R^3 - i k/R^2) * exp(i k R) }
    # For force: need complex conjugate E_0_1* and its d/dR.
    # p1 components: (p1x, p1y, 0)
    p1x = p1[0]
    p1y = p1[1]
    # p1z = 0

    # n_hat x p1 = (0, -p1z, p1y) but p1z=0 => (0, 0, p1y)
    # (n_hat x p1) x n_hat = (0, p1y, 0)
    cross_term = np.array([0.0, p1y, 0.0], dtype=complex)

    # n_hat . p1 = p1x
    # 3 n_hat (n_hat . p1) - p1 = (3*p1x - p1x, 0 - p1y, 0) = (2*p1x, -p1y, 0)
    radial_term = np.array([2.0 * p1x, -p1y, 0.0], dtype=complex)

    # Prefactor
    prefac = 1.0 / (4.0 * np.pi * epsilon_0)

    # E_0_1*:
    # exp(-i k R)/R part: prefac * k^2 * cross_term * exp(-i k R)/R
    # (1/R^3 + i k/R^2) * exp(-i k R) part: prefac * radial_term * (1/R^3 + i k/R^2) * exp(-i k R)

    exp_neg = np.exp(-1j * k * R)
    exp_pos = np.exp(1j * k * R)  # not needed for conj, just for derivative clarity

    # Derivative of E_0_1* w.r.t. R (Step 10):
    # d/dR [cross_term * prefac * k^2 * exp(-i k R)/R]
    # = prefac * k^2 * cross_term * [(-i k/R - 1/R^2) * exp(-i k R)]
    d_cross = prefac * k**2 * cross_term * ((-1j * k / R - 1.0 / R**2) * exp_neg)

    # d/dR [radial_term * prefac * (1/R^3 + i k/R^2) * exp(-i k R)]
    # = prefac * radial_term * [ d/dR((1/R^3 + i k/R^2) * exp(-i k R)) ]
    # d/dR((1/R^3 + i k/R^2) * exp(-i k R))
    # = (-3/R^4 - 2j*k/R^3) * exp(-i k R) + (1/R^3 + i k/R^2) * (-i k) * exp(-i k R)
    # = exp(-i k R) * [ -3/R^4 - 2j*k/R^3 - i k/R^3 + k^2/R^2 ]
    # = exp(-i k R) * [ -3/R^4 - 3j*k/R^3 + k^2/R^2 ]
    term_radial_deriv = (-3.0 / R**4 - 3.0j * k / R**3 + k**2 / R**2) * exp_neg
    d_radial = prefac * radial_term * term_radial_deriv

    dE_conj_dR = d_cross + d_radial

    # Step 11: force on p0 along x: F_x = 0.5 * Re{ p0 . dE_0_1*/dR }
    F_x = 0.5 * np.real(np.dot(p0, dE_conj_dR))

    # Binding force along separation (scalar, positive for repulsion along +x)
    F = F_x
    return F
