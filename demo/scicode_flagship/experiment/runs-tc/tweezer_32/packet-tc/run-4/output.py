import numpy as np
from scipy.constants import epsilon_0, c

def binding_force(P, phi, R, l, w, a, n):
    # S-002#p1: wavenumber k = 2*pi/l
    k = 2.0 * np.pi / l

    # S-001#p1: quasi-static polarizability alpha
    alpha = 4.0 * np.pi * epsilon_0 * a**3 * (n**2 - 1.0) / (n**2 + 2.0)

    # S-003#p3: |E_trap|^2 = 4 * P / (pi * w^2 * c * epsilon_0)
    # This assumes nanospheres located at the beam waist (ASSUMPTION).
    I1 = 4.0 * P[0] / (np.pi * w**2 * c * epsilon_0)
    I2 = 4.0 * P[1] / (np.pi * w**2 * c * epsilon_0)

    # Magnitudes are real positive square roots (ASSUMPTION: zero temporal phase)
    E_mag1 = np.sqrt(I1)
    E_mag2 = np.sqrt(I2)

    # Polarization unit vector in the plane perpendicular to propagation (z-axis)
    # S-003#p3 and task: linearly polarized, direction phi
    e_pol = np.array([np.cos(phi), np.sin(phi), 0.0])

    # Trapping field vectors
    E_trap1 = E_mag1 * e_pol
    E_trap2 = E_mag2 * e_pol

    # S-003#p4: induced dipole moments p_i = alpha * E_trap_i
    p1 = alpha * E_trap1
    p2 = alpha * E_trap2

    # ASSUMPTION Direction of separation vector: along x-axis
    # Particle 0 at origin, particle 1 at R_vec = (R, 0, 0)
    n_hat = np.array([1.0, 0.0, 0.0])

    # For the field from dipole 2 at dipole 1: R_vec points from 2 to 1 is -R n_hat
    # S-002#p1: E_dip(R) with p = p2, n_hat -> -n_hat
    # But the formula uses n_hat from source to observation.
    # We compute E_1_from_2 (field at 1 from dipole 2):
    # Separation vector from 2 to 1 is -R n_hat, magnitude R, unit vector -n_hat.
    # We need to compute the force F on particle 1 due to this field.
    # F = (1/2) Re{ sum_j p1_j * grad(E_j*) } along separation direction.
    
    # Since the derivative is along R, we can compute F_R = (1/2) Re{ p1 . d(E*)/dR }
    # E = E_1_from_2 = field at location of p1 from p2.
    # Let n_s = -n_hat (unit vector from 2 to 1)
    n_s = -n_hat
    R_mag = R

    # S-002#p1: E = 1/(4 pi eps0) * [ k^2 (n_s x p2) x n_s * exp(i k R)/R  +  (3 n_s (n_s . p2) - p2) * (1/R^3 - i k/R^2) * exp(i k R) ]
    # Convenience: prefactor
    pref = 1.0 / (4.0 * np.pi * epsilon_0)
    
    # Cross products for term1
    # term1: k^2 * (n_s x p2) x n_s
    cross_ns_p2 = np.cross(n_s, p2)
    term1_vec = k**2 * np.cross(cross_ns_p2, n_s)
    
    # term2: 3 n_s (n_s . p2) - p2
    dot_ns_p2 = np.dot(n_s, p2)
    term2_vec = 3.0 * n_s * dot_ns_p2 - p2

    # E = pref * [ term1_vec * exp(ikR)/R  +  term2_vec * (1/R^3 - i k/R^2) * exp(ikR) ]
    expikR = np.exp(1j * k * R_mag)
    exp_neg_ikR = np.exp(-1j * k * R_mag)  # complex conjugate of expikR since R_real

    E_1_from_2 = pref * (term1_vec * expikR / R_mag + term2_vec * (1.0/R_mag**3 - 1j*k/R_mag**2) * expikR)

    # Now we need the derivative d(E*)/dR of the complex conjugate
    # E* = pref * [ term1_vec* * exp(-ikR)/R  +  term2_vec* * (1/R^3 + i k/R^2) * exp(-ikR) ]
    # Since p1, p2, n_s, term1_vec, term2_vec are real geometry vectors, their conjugates are themselves.
    # So term1_vec* = term1_vec, term2_vec* = term2_vec
    # E* = pref * [ A * exp(-ikR)/R  +  B * (1/R^3 + i k/R^2) * exp(-ikR) ]
    # where A = term1_vec, B = term2_vec
    A = term1_vec
    B = term2_vec

    # d(E*)/dR = pref * [ A * d(exp(-ikR)/R)/dR  +  B * d( (1/R^3 + i k/R^2) * exp(-ikR) ) / dR ]
    # Derivative of exp(-ikR)/R: exp(-ikR) * ( -ik/R - 1/R^2 )
    d_exp_div_R = exp_neg_ikR * (-1j * k / R_mag - 1.0 / R_mag**2)
    
    # Derivative of (1/R^3 + i k/R^2) * exp(-ikR):
    # Let f(R) = 1/R^3 + i k/R^2
    # f' = -3/R^4 - i 2k/R^3
    # d(f * exp(-ikR))/dR = (f' - i k f) * exp(-ikR)
    f = 1.0/R_mag**3 + 1j*k/R_mag**2
    f_prime = -3.0/R_mag**4 - 2.0j*k/R_mag**3
    d_f_exp = (f_prime - 1j*k*f) * exp_neg_ikR

    dE_star_dR = pref * (A * d_exp_div_R + B * d_f_exp)

    # Force along R (x-direction): F_R = (1/2) * Re( p1 . dE*/dR )
    Fx = 0.5 * np.real(np.dot(p1, dE_star_dR))

    return Fx
