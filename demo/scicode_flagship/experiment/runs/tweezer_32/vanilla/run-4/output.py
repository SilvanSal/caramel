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
    omega = k * c
    eps_0 = epsilon_0
    
    eps_p = n**2
    alpha = 4 * np.pi * eps_0 * a**3 * (eps_p - 1) / (eps_p + 2)
    
    I1 = 2 * P[0] / (np.pi * w**2)
    I2 = 2 * P[1] / (np.pi * w**2)
    
    E1 = np.sqrt(2 * I1 / (eps_0 * c))
    E2 = np.sqrt(2 * I2 / (eps_0 * c))
    
    p1 = alpha * E1
    p2 = alpha * E2
    
    term1 = (1 - 1j * k * R) / R**3
    term2 = k**2 / R
    factor = (np.exp(1j * k * R) / (4 * np.pi * eps_0)) * (term2 - term1)
    
    E12 = factor * p2
    E21 = factor * p1
    
    cos_phi = np.cos(phi)
    sin_phi = np.sin(phi)
    
    E12_proj = E12 * (cos_phi**2 + sin_phi**2)
    E21_proj = E21 * (cos_phi**2 + sin_phi**2)
    
    F1 = p1 * E12_proj
    F2 = p2 * E21_proj
    
    F = 0.5 * np.real(F2 - F1)
    
    return F
