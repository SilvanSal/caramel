def pendulum_analysis(g, L, beta, A, alpha, initial_state, t0, tf, min_dt, max_dt, num_timesteps):
    '''Analyze a damped, driven pendulum system under various conditions.
    Inputs:
    g: Acceleration due to gravity, float.
    L: Length of the pendulum, float.
    beta: Damping coefficient, float.
    A: Amplitude of driving force, float.
    alpha: Frequency of driving force, float.
    initial_state: Initial state vector [theta, omega], list of floats.
    t0: Initial time, float.
    tf: Final time, float.
    min_dt: Smallest timestep, float.
    max_dt: Largest timestep, float.
    num_timesteps: Number of timesteps to generate, int.
    Outputs:
    optimized_trajectory: numpy array of floats, The trajectory of the pendulum system using the optimized timestep.
    '''
    state = np.array(initial_state, dtype=float)
    
    # Generate logarithmically spaced timesteps
    timesteps = np.logspace(np.log10(min_dt), np.log10(max_dt), num_timesteps)
    
    best_metric = np.inf
    best_dt = None
    best_trajectory = None
    
    for dt in timesteps:
        # Calculate number of steps for this dt
        n = int(np.ceil((tf - t0) / dt))
        
        # Time the integration with dt
        start_time = time.time()
        trajectory_dt = runge_kutta_4th_order(pendulum_derivs, state.copy(), t0, dt, n, g, L, beta, A, alpha)
        elapsed_time = time.time() - start_time
        
        # Step-doubling method for error estimation:
        # Compute solution with dt/2
        dt_half = dt / 2.0
        n_half = int(np.ceil((tf - t0) / dt_half))
        trajectory_half = runge_kutta_4th_order(pendulum_derivs, state.copy(), t0, dt_half, n_half, g, L, beta, A, alpha)
        
        # Estimate global truncation error by comparing at coincident times
        # For the half-step integration, output at every 2 steps corresponds to the coarse grid
        # We compare at the final time (or all coincident times if lengths match)
        # Here we use the maximum absolute difference over all coincident points
        
        # Number of coincident points is n+1 (the coarse trajectory points)
        # Half-step trajectory has points at indices 0, 2, 4, ...
        coincident_half = trajectory_half[::2]
        
        # If lengths don't match exactly due to rounding, trim to minimum length
        min_len = min(len(trajectory_dt), len(coincident_half))
        error = np.max(np.abs(trajectory_dt[:min_len] - coincident_half[:min_len]))
        
        # Combined metric: GTE * sqrt(Time)
        metric = error * np.sqrt(elapsed_time)
        
        # Update best if this metric is lower
        if metric < best_metric:
            best_metric = metric
            best_dt = dt
            best_trajectory = trajectory_dt
    
    optimized_trajectory = best_trajectory
    return optimized_trajectory
