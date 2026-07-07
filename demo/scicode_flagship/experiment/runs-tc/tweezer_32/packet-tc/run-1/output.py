import numpy as np
    from scipy.constants import epsilon_0, c

    # Compute the wavenumber k = 2*pi/l from the given wavelength l (in vacuum) as per S-002#p1
    k = 2 * np.pi / l

    # Compute the quasi-static polarizability alpha of a nanosphere using the formula
    # alpha = 4*pi*epsilon_0 * a**3 * (n**2 - 1) / (n**2 + 2) from S-001#p1
    alpha = 4 * np.pi * epsilon_0 * a**3 * (n**2 - 1) / (n**2 + 2)

    # ASSUMPTION: Nanospheres located at the beam waist.
    # Compute |E_trap|^2 = 4 * P / (pi * w^2 * c * epsilon_0) from S-003#p3
    E_sq = [4 * P_i / (np.pi * w**2 * c * epsilon_0) for P_i in P]

    # ASSUMPTION: Propagation axis along z and zero phase offset.
    # Construct the complex trapping field amplitude vectors E_trap_i
    # Polarization unit vector e_pol = (cos(phi), sin(phi), 0)
    e_pol = np.array([np.cos(phi), np.sin(phi), 0.0], dtype=complex)
    E_trap = [np.sqrt(E_sq_i) * e_pol for E_sq_i in E_sq]

    # Compute the induced dipole moments: p_i = alpha * E_trap_i (S-003#p4, S-001#p1)
    p = [alpha * E_trap_i for E_trap_i in E_trap]

    # ASSUMPTION: Direction of separation vector is along the x-axis.
    # Place particle 0 at origin, particle 1 at R_vec = (R,0,0)
    # For field from dipole 1 at the location of dipole 0: n_hat points from 0 to 1? S-002#p1 uses n_hat from source to field point.
    # Here source is particle 1, field point is particle 0. Vector from 1 to 0 is -R_vec. R = separation distance.
    # n_hat = -x_hat = (-1, 0, 0)
    n_hat = np.array([-1.0, 0.0, 0.0])
    p_1 = p[1]
    p_0 = p[0]

    # Complex conjugate of p_1 needed for force calculation using E*
    p_1_conj = np.conj(p_1)
    
    # Compute terms for the complex conjugate of the radiated field E_0_1*
    # E* = (1/(4*pi*epsilon_0)) * { k^2 (n_hat x p_1*) x n_hat * exp(-i k R)/R
    #         + [3 n_hat (n_hat . p_1*) - p_1*] * (1/R^3 + i k/R^2) * exp(-i k R) }
    cross_n_p = np.cross(n_hat, p_1_conj)
    term1_numer = np.cross(cross_n_p, n_hat)
    term1 = k**2 * term1_numer
    
    dot_n_p = np.dot(n_hat, p_1_conj)
    term2_numer = 3 * n_hat * dot_n_p - p_1_conj
    
    exp_factor = np.exp(-1j * k * R)
    # E* = (1/(4*pi*eps0)) * [term1 * exp(-ikR)/R + term2_numer * (1/R^3 + ik/R^2) * exp(-ikR)]
    # To take derivative d/dR, apply product rule.
    # We need dE*/dR. Using analytical derivative expressions.

    # Derivative of term1 * exp(-i k R)/R
    # d/dR [exp(-i k R)/R] = (-i k / R - 1 / R**2) * exp(-i k R)
    dterm1_dR = term1 * (-1j * k / R - 1 / R**2) * exp_factor
    
    # Derivative of term2_numer * (1/R^3 + i k/R^2) * exp(-i k R)
    # Let f(R) = (1/R^3 + i k/R^2). f'(R) = -3/R^4 - i*2*k/R^3
    # d/dR [f(R) * exp(-ikR)] = (f'(R) - i*k*f(R)) * exp(-ikR)
    f_R = (1 / R**3 + 1j * k / R**2)
    f_prime_R = (-3 / R**4 - 2j * k / R**3)
    dterm2_dR = term2_numer * (f_prime_R - 1j * k * f_R) * exp_factor

    # Total dE*/dR
    dE_conj_dR = (1 / (4 * np.pi * epsilon_0)) * (dterm1_dR + dterm2_dR)

    # The force on dipole 0 along R (x-direction) is F = 0.5 * Re{ p_0 dot dE*/dR }
    # R points from 0 to 1, but n_hat points from 1 to 0. 
    # The binding force along the separation (magnitude and sign along from 0 to 1) is opposite to the derivative along n_hat?
    # Let's check sign convention.
    # Field at 0 due to 1: E(R_vec) with R_vec = position of 0 minus position of 1 = (0,0,0) - (R,0,0) = (-R,0,0).
    # In our formulation, we set n_hat = (-1,0,0) and magnitude R. The derivative we took is d/dR, i.e., derivative with respect to the distance between them.
    # If we increase R, particle 1 moves further away in +x direction, field point 0 is at larger distance.
    # The force on particle 0 along x-axis: F_x = 0.5 * Re{ p_0 dot (dE*/dx) }, where x is the coordinate of particle 0.
    # E depends on R = x_1 - x_0? Actually R = |x_1 - x_0|. If we place particle 1 at +R on x-axis and particle 0 at 0, then R = x_1 - x_0.
    # E at 0 depends on x_0? The field from a dipole at fixed x_1 is a function of (x_0 - x_1) = -R.
    # dE/dx_0 = dE/dR * dR/dx_0 = dE/dR * (-1) because R = x_1 - x_0 => dR/dx_0 = -1.
    # So F_x = 0.5 * Re{ p_0 dot dE*/dx_0 } = 0.5 * Re{ p_0 dot (-dE*/dR) }.
    # BUT we used E* and took derivative dE*/dR directly. So F along +x (from 0 to 1) is F_x = 0.5 * Re{ p_0 dot (-dE_conj_dR) }.
    # Let's recompute carefully.
    # Standard gradient force: F = 0.5 * Re{ sum_j p_j grad(E_j*) }. 
    # For particle 0 at origin, gradient is with respect to its coordinates (x, y, z).
    # E_field_at_0 = E_dip(pos_0 - pos_1) = E_dip(-R_vec).
    # We computed E* as a function of R and n_hat
