def n_tangle(psi):
    n = int(np.log2(len(psi)))
    if n % 2 != 0:
        raise ValueError("n must be even")
    sigma_y = np.array([[0, -1j], [1j, 0]])
    op = tensor(*([sigma_y] * n))
    psi_conj = np.conj(psi)
    tangle = np.abs(psi_conj @ op @ psi)**2
    return tangle
