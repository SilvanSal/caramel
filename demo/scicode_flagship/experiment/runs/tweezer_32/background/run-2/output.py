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
    # Polarizability (scalar)
    alpha = 4.0 * np.pi * epsilon_0 * a**3 * (n**2 - 1) / (n**2 + 2)
    
    # Electric field amplitudes
    E1 = np.sqrt(4.0 * P[0] / (np.pi * w**2 * epsilon_0 * c))
    E2 = np.sqrt(4.0 * P[1] / (np.pi * w**2 * epsilon_0 * c))
    
    # Wave number
    k = 2.0 * np.pi / l
    
    kR = k * R
    
    # Prefactor common to both force contributions
    prefactor = alpha**2 * E1 * E2 / (8.0 * np.pi * epsilon_0 * R**4)
    
    # F_xx contribution (multiplied by cos^2(phi))
    Fxx = 2.0 * np.cos(phi)**2 * (-3.0 * np.cos(kR) - 3.0 * kR * np.sin(kR) + kR**2 * np.cos(kR))
    
    # F_xy contribution (multiplied by sin^2(phi))
    Fxy = np.sin(phi)**2 * (3.0 * np.cos(kR) + 3.0 * kR * np.sin(kR) - 2.0 * kR**2 * np.cos(kR) - kR**3 * np.sin(kR))
    
    F = prefactor * (Fxx + Fxy)
    
    return F
