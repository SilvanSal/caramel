def entropies(c0, d0, lig, tf, nsteps):
    '''
    To calculate the entropy of the system at each timestep
    Inputs:
    c0: concentration of monomers of each type at time 0, numpy float array with length [Z]
    d0: concentration of 2-mers of each type at time 0, numpy float array with dimensions [Z, Z]
    lig: lambda_{ij} matrix of each 2-mer's ligation rate during the night phase, numpy float array with dimensions [Z, Z]
    tf: the simulation goes from 0 to tf, float
    nsteps: the number of simulation steps, int
    Outputs:
    entropy_list: entropy at each timestep, numpy array of length nsteps
    '''
    t_eval = np.linspace(0, tf, nsteps)
    y0 = d0.flatten()
    sol = solve_ivp(step, [0, tf], y0, t_eval=t_eval, args=(c0, lig), method='RK45')
    entropy_list = np.zeros(nsteps)
    for i in range(nsteps):
        d = sol.y[:, i].reshape(d0.shape)
        total = np.sum(d)
        if total > 0:
            d_tilde = d / total
            # Avoid log of zero by only summing over positive entries
            mask = d_tilde > 0
            entropy_list[i] = -np.sum(d_tilde[mask] * np.log(d_tilde[mask]))
        else:
            entropy_list[i] = 0.0
    return entropy_list
