def evolution_operator_3nu_su3_coefficients(hamiltonian, L):
    """Returns the nine coefficients u0, ..., u8 of the three-neutrino evolution operator U3(L) in its SU(3) exponential expansion,
    i.e., U3 = u0*I + i*u_k*lambda^k.
    Input
    hamiltonian: a list of lists containing the 3x3 Hamiltonian matrix; each inner list contains three complex numbers
    L: baseline; float
    Output
    u_list: a list of expansion coefficients for the evolution opereator; a list of complex numbers
    """
    # Get the SU(3) expansion coefficients h_k of the Hamiltonian
    h = hamiltonian_3nu_su3_coefficients(hamiltonian)
    
    # Compute the SU(3) invariants and the psi eigenvalues
    h2, h3, psi_list = psi_m(h)
    psi1, psi2, psi3 = psi_list
    
    # Eigenvalues of the Hamiltonian are E1, E2, E3 = psi/3
    E1 = psi1 / 3.0
    E2 = psi2 / 3.0
    E3 = psi3 / 3.0
    
    # Compute the eigenvalue exponentials
    e1 = cmath.exp(-1j * E1 * L)
    e2 = cmath.exp(-1j * E2 * L)
    e3 = cmath.exp(-1j * E3 * L)
    
    # The evolution operator in matrix form is U = exp(-i H L)
    # U = u0 * I + i * u_k * lambda_k
    # where u0 = (1/3) * (e1 + e2 + e3)
    # and u_i = (2/3) * (h_i / (E_j - E_k)) * (with appropriate sums)
    
    u0 = (e1 + e2 + e3) / 3.0
    
    # Intermediate values for computing u_k
    denom12 = (E1 - E2)
    denom23 = (E2 - E3)
    denom31 = (E3 - E1)
    
    # Compute u_k for k=1..8
    u = []
    for k in range(1, 9):
        hk = h[k-1]
        # Star products
        star_h_k = star_product(k, h)
        
        term1 = (2.0 * hk / 3.0)
        term2 = (2.0 / 3.0) * (1.0 / (E1 - E2)) * (e1 - e2) * (hk - star_h_k / (E1 - E2))
        term3 = (2.0 / 3.0) * (1.0 / (E2 - E3)) * (e2 - e3) * (hk - star_h_k / (E2 - E3))
        term4 = (2.0 / 3.0) * (1.0 / (E3 - E1)) * (e3 - e1) * (hk - star_h_k / (E3 - E1))
        
        # Actually, the correct expression from the SU(3) decomposition is:
        # u_k = sum_j phi_j * h_k + sum_j chi_j * (h * h)_k
        # with coefficients depending on eigenvalues
        # Let's use the formula:
        # u_k = f1 * h_k + f2 * (h*h)_k
        # where f1, f2 are functions of psi eigenvalues
        pass
    
    # Correct approach based on SU(3) decomposition:
    # U = u0 I + i u_i lambda_i
    # u0 = (1/3)*(e^{-i E1 L} + e^{-i E2 L} + e^{-i E3 L})
    # u_i = -i * Tr[ U lambda_i ] / 2  (since Tr[lambda_i lambda_j] = 2 delta_ij)
    # But we can compute directly from the known decomposition:
    
    # Define the phi functions from the SU(3) expansion
    # U = phi0 I + phi1 H + phi2 H^2 (as a matrix polynomial)
    # H^2 = (h2/3) I + h_i star_product_i lambda_i
    # So u0 = phi0 + (h2/3)*phi2
    # u_i = -i * (phi1 * h_i + phi2 * star_product_i)
    
    # Compute phi0, phi1, phi2 using the eigenvalues
    # For each eigenvalue mu_a (a=1,2,3),
    # phi0 + phi1 * mu_a + phi2 * mu_a^2 = exp(-i mu_a L)
    # with mu_a = psi_a / 3
    
    mu = [psi1/3.0, psi2/3.0, psi3/3.0]
    
    # Vandermonde system solving
    # [1, mu_a, mu_a^2] . [phi0, phi1, phi2] = exp(-i mu_a L)
    A = np.array([[1, mu[0], mu[0]**2],
                  [1, mu[1], mu[1]**2],
                  [1, mu[2], mu[2]**2]], dtype=complex)
    b = np.array([e1, e2, e3], dtype=complex)
    
    # Solve linear system
    phi = np.linalg.solve(A, b)
    phi0, phi1, phi2 = phi[0], phi[1], phi[2]
    
    # Compute u0
    u0 = phi0 + (h2/3.0) * phi2
    
    # Compute u_k for k=1..8
    u = []
    for k in range(1, 9):
        hk = h[k-1]
        star_h_k = star_product(k, h)
        uk = -1j * (phi1 * hk + phi2 * star_h_k)
        u.append(uk)
    
    u_list = [u0] + u
    return u_list
