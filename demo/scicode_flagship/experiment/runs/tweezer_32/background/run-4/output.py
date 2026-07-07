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
    
    # Polarizability
    alpha = 4 * np.pi * epsilon_0 * a**3 * (n**2 - 1) / (n**2 + 2)
    
    # Electric field amplitudes
    E1 = np.sqrt(4 * P[0] / (np.pi * w**2 * epsilon_0 * c))
    E2 = np.sqrt(4 * P[1] / (np.pi * w**2 * epsilon_0 * c))
    
    # Prefactor
    prefactor = alpha**2 * E1 * E2 / (8 * np.pi * epsilon_0 * R**4)
    
    # Wave number times distance
    kR = k * R
    
    # Force contributions
    Fxx = 2 * prefactor * np.cos(phi)**2 * (
        -3 * np.cos(kR) - 3 * kR * np.sin(kR) + kR**2 * np.cos(kR)
    )
    
    Fxy = prefactor * np.sin(phi)**2 * (
        3 * np.cos(kR) + 3 * kR * np.sin(kR) - 2 * kR**2 * np.cos(kR) - kR**3 * np.sin(kR)
    )
    
    F = Fxx + Fxy
    
    return F
