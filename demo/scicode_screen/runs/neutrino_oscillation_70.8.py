# First, get the evolution operator coefficients
u_list = evolution_operator_3nu_su3_coefficients(hamiltonian, L)

# Reconstruct the 3x3 evolution operator U3 = u0*I + i*u_k*lambda^k
# Gell-Mann matrices (as defined in tensor_d)
lambda_matrices = np.array([
    [[0, 1, 0], [1, 0, 0], [0, 0, 0]], 
    [[0, -1j, 0], [1j, 0, 0], [0, 0, 0]],  
    [[1, 0, 0], [0, -1, 0], [0, 0, 0]],  
    [[0, 0, 1], [0, 0, 0], [1, 0, 0]],  
    [[0, 0, -1j], [0, 0, 0], [1j, 0, 0]],  
    [[0, 0, 0], [0, 0, 1], [0, 1, 0]],  
    [[0, 0, 0], [0, 0, -1j], [0, 1j, 0]],  
    [[1/np.sqrt(3), 0, 0], [0, 1/np.sqrt(3), 0], [0, 0, -2/np.sqrt(3)]],  
])

u0 = u_list[0]
uk = u_list[1:]

# U3 = u0 * I + i * sum_k (uk * lambda_k)
U3 = u0 * np.eye(3, dtype=complex)
for k in range(8):
    U3 += 1j * uk[k] * lambda_matrices[k]

# Define flavor states
nu_e = np.array([1, 0, 0], dtype=complex)
nu_mu = np.array([0, 1, 0], dtype=complex)
nu_tau = np.array([0, 0, 1], dtype=complex)

nu_initial = [nu_e, nu_mu, nu_tau]
nu_final = [nu_e, nu_mu, nu_tau]

probability_list = []
for nu_in in nu_initial:
    # U3 applied to initial state
    evolved_state = U3 @ nu_in
    for nu_out in nu_final:
        # P = |nu_out^\dagger * evolved_state|^2
        amplitude = np.dot(np.conj(nu_out), evolved_state)
        prob = np.abs(amplitude)**2
        probability_list.append(float(prob.real))

return probability_list
