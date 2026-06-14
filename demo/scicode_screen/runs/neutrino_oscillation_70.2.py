def hamiltonian_3nu(s12, s23, s13, dCP, D21, D31):
    '''Returns the energy-independent three-neutrino Hamiltonian for vacuum oscillations.
    Input
    s12 : Sin(theta_12); float
    s23 : Sin(theta_23); float
    s13 : Sin(theta_13); float
    dCP : delta_CP in radians; float
    D21 : Mass-squared difference Delta m^2_21; float
    D31 : Mass-squared difference Delta m^2_31; float
    Output
    hamiltonian: a list of lists containing the 3x3 Hamiltonian matrix; each inner list contains three complex numbers
    '''
    U = pmns_mixing_matrix(s12, s23, s13, dCP)
    D = np.diag([0.0 + 0.0j, complex(D21, 0.0), complex(D31, 0.0)])
    U_dagger = np.conjugate(U.T)
    H = U @ D @ U_dagger
    hamiltonian = H.tolist()
    return hamiltonian
