N = positions.shape[0]
    dists = pdist(positions)
    U = np.sum(U_ij(dists, sigma, epsilon))
    return U
