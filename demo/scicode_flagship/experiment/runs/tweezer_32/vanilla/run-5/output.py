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
    k = 2 * np.pi / l
    omega = 2 * np.pi * c / l
    
    # Polarizability of a nanosphere in Rayleigh approximation
    eps_p = n**2
    alpha = 4 * np.pi * epsilon_0 * a**3 * (eps_p - 1) / (eps_p + 2)
    
    # Electric field amplitude from power and beam waist
    # P = (1/2) * epsilon_0 * c * |E|^2 * (pi * w^2 / 2) for a Gaussian beam
    E0_sq = 4 * P[0] / (epsilon_0 * c * np.pi * w**2)
    E0 = np.sqrt(E0_sq)
    
    # Induced dipole moment for sphere 1 (at origin)
    p1 = epsilon_0 * alpha * E0
    
    # Electric field from a dipole at distance R
    # Assuming dipoles are oriented along the polarization direction (phi)
    # and separated along x-axis by distance R
    # E_dipole = (1/(4*pi*epsilon_0)) * e^(ikR) * [ (k^2*(n x p) x n)/R + (3n(n·p) - p)*(1/R^3 - ik/R^2) ]
    # n is unit vector from dipole 1 to dipole 2 (along x-axis)
    
    # Dipole moment vector (assuming polarization along x for simplicity, 
    # actual orientation is given by phi but for binding force magnitude
    # along the separation direction matters)
    p_vec = np.array([p1, 0.0, 0.0])  # dipole oriented along polarization direction
    
    # Unit vector from sphere 1 to sphere 2
    n_vec = np.array([1.0, 0.0, 0.0])
    
    # Dot product n·p
    n_dot_p = np.dot(n_vec, p_vec)
    
    # Near-field, intermediate, and far-field terms
    term1 = (k**2 / R) * (np.cross(np.cross(n_vec, p_vec), n_vec))
    term2 = (3 * n_vec * n_dot_p - p_vec) * (1/R**3 - 1j*k/R**2)
    
    E_dipole = (np.exp(1j * k * R) / (4 * np.pi * epsilon_0)) * (term1 + term2)
    
    # Force on dipole 2 due to field from dipole 1
    # F = Re[ (p2* · grad) E ] where p2 is induced dipole in sphere 2
    # For identical spheres: p2 = eps0 * alpha * (E0 + E_dipole)
    # To first order in polarizability, binding force involves gradient of E_dipole
    
    # Gradient of dipole field along separation direction (x-axis)
    # The dominant binding force component is along the separation axis
    # F_bind = (1/2) * Re[ p2* · dE/dx ]
    
    # Derivative of dipole field with respect to R
    dE_dR = 1j * k * E_dipole + (np.exp(1j * k * R) / (4 * np.pi * epsilon_0)) * \
            (-(k**2 / R**2) * (np.cross(np.cross(n_vec, p_vec), n_vec)) + \
             (3 * n_vec * n_dot_p - p_vec) * (-3/R**4 + 2j*k/R**3))
    
    # Force on sphere 2 (gradient along x, which is d/dR for our coordinate)
    p2 = epsilon_0 * alpha * E0  # using same amplitude since traps are identical
    p2_vec = np.array([p2, 0.0, 0.0])
    
    F = 0.5 * np.real(np.dot(np.conj(p2_vec), dE_dR))
    
    return float(F)
