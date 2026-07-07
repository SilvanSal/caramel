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
    # --- Constants and derived parameters ---
    # S-002#p1: wavenumber k = 2*pi/lambda
    k = 2.0 * np.pi / l
    
    # S-001#p1: quasi-static polarizability alpha
    # alpha = 4 * pi * epsilon_0 * a**3 * (n**2 - 1) / (n**2 + 2)
    n2 = n * n
    alpha = 4.0 * np.pi * epsilon_0 * (a**3) * (n2 - 1.0) / (n2 + 2.0)
    
    # --- Induced dipole moments ---
    # S-003#p3: |E_trap|^2 = 4 * P / (pi * w^2 * c * epsilon_0)
    # ASSUMPTION: Nanospheres located at the beam waist (maximum intensity).
    E_sq_0 = 4.0 * P[0] / (np.pi * w**2 * c * epsilon_0)
    E_sq_1 = 4.0 * P[1] / (np.pi * w**2 * c * epsilon_0)
    
    # Polarization direction unit vector in the x-y plane.
    # ASSUMPTION: Propagation axis is z; zero temporal phase offset (real, positive amplitude).
    e_pol = np.array([np.cos(phi), np.sin(phi), 0.0])
    
    # Electric field amplitudes at the traps (real, positive magnitude)
    E0_amp = np.sqrt(E_sq_0)
    E1_amp = np.sqrt(E_sq_1)
    
    E_trap_0 = E0_amp * e_pol
    E_trap_1 = E1_amp * e_pol
    
    # S-003#p4: induced dipole moments p_i = alpha * E_trap_i
    p0 = alpha * E_trap_0
    p1 = alpha * E_trap_1
    
    # --- Geometry ---
    # ASSUMPTION: Direction of separation vector.
    # Particle 0 at origin, particle 1 at distance R along x-axis.
    # The unit vector from particle 1 to particle 0 (needed for field at 0 due to dipole 1) is -x_hat.
    n_hat = np.array([-1.0, 0.0, 0.0])  # points from dipole 1 to dipole 0
    
    # --- Radiated field and its derivative at particle 0 due to dipole p1 ---
    # S-002#p1: Compute complex conjugate of E field from dipole 1 at the location of dipole 0.
    # E_0_1* = 1/(4*pi*epsilon_0) * {
    #     k^2 (n_hat x p1*) x n_hat * exp(-i k R)/R
    #   + [3 n_hat (n_hat . p1*) - p1*] * (1/R**3 + i k/R**2) * exp(-i k R)
    # }
    # with n_hat = -x_hat, R = distance.
    
    # p1 is real, so p1* = p1.
    p1_conj = p1  # real vector
    
    # Term1: (n_hat x p1_conj) x n_hat
    term1_vec = np.cross(np.cross(n_hat, p1_conj), n_hat)
    
    # Term2: [3 n_hat (n_hat . p1_conj) - p1_conj]
    n_dot_p1 = np.dot(n_hat, p1_conj)
    term2_vec = 3.0 * n_hat * n_dot_p1 - p1_conj
    
    # Complex exponential
    exp_neg_ikR = np.exp(-1j * k * R)
    
    # Parts of E*
    E_conj_part1 = k**2 * term1_vec * exp_neg_ikR / R
    E_conj_part2 = term2_vec * (1.0 / R**3 + 1j * k / R**2) * exp_neg_ikR
    
    E_conj = (E_conj_part1 + E_conj_part2) / (4.0 * np.pi * epsilon_0)
    
    # --- Derivative dE*/dR analytically ---
    # d/dR [ exp(-i k R)/R ] = ( -i k/R - 1/R^2 ) * exp(-i k R)
    # d/dR [ (1/R**3 + i k/R**2) * exp(-i k R) ] =
    #   [ (-3/R**4 - i 2k/R**3) + (1/R**3 + i k/R**2)*(-i k) ] * exp(-i k R)
    #   = [ -3/R**4 - i 2k/R**3 - i k/R**3 + k**2/R**2 ] * exp(-i k R)
    #   = [ -3/R**4 - i 3k/R**3 + k**2/R**2 ] * exp(-i k R)
    
    factor1 = -1j * k / R - 1.0 / R**2
    factor2 = -3.0 / R**4 - 3j * k / R**3 + k**2 / R**2
    
    dE_conj_part1 = k**2 * term1_vec * factor1 * exp_neg_ikR
    dE_conj_part2 = term2_vec * factor2 * exp_neg_ikR
    
    dE_conj_dR = (dE_conj_part1 + dE_conj_part2) / (4.0 * np.pi * epsilon_0)
    
    # --- Optical binding force along the separation R ---
    # S-003#p1: F = 1/2 * Re{ sum_j p_j * grad(E_j*) }
    # For force along R (x-axis), F_R = 1/2 * Re{ p0 . dE_conj_dR }
    # where dE_conj_dR is derivative w.r.t R (the coordinate of particle 0 along +x relative to particle 1).
    # Note: Our n_hat points from particle 1 to particle 0 (-x_hat). The derivative d/dR with R = |r0 - r1| 
    # and particle 0 at +x relative to particle 1 is consistent with the formulas above.
    
    F_R = 0.5 * np.real(np.dot(p0, dE_conj_dR))
    
    # By convention, return this scalar. Positive means repulsion along the +x direction (from particle 1 towards particle 0).
    return F_R
