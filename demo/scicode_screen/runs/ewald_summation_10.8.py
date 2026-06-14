def sum_recip(atom_charges, atom_coords, configs, gweights, gpoints):
    # Combine all charges: atoms have their charges, electrons have charge -1
    all_charges = np.concatenate([atom_charges, -np.ones(configs.shape[0])])
    
    # Combine all coordinates
    all_coords = np.concatenate([atom_coords, configs], axis=0)
    
    # Compute structure factor for each k-point
    # gpoints shape: (nk, 3), all_coords shape: (N, 3)
    # k_dot_r shape: (nk, N)
    k_dot_r = np.einsum('kd,nd->kn', gpoints, all_coords)
    
    # exp(i * k_dot_r) for charges
    # Structure factor S(k) = sum_j q_j * exp(i * k * r_j)
    # S_real = sum_j q_j * cos(k * r_j), S_imag = sum_j q_j * sin(k * r_j)
    S_real = np.einsum('n,kn->k', all_charges, np.cos(k_dot_r))
    S_imag = np.einsum('n,kn->k', all_charges, np.sin(k_dot_r))
    
    # |S(k)|^2 = S_real^2 + S_imag^2
    S_squared = S_real**2 + S_imag**2
    
    # Sum over k-points with weights
    val = np.einsum('k,k->', gweights, S_squared)
    
    return val
