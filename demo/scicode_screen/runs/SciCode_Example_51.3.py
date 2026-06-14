def velocity_verlet(sigma, epsilon, positions, velocities, dt, m):
        # Compute forces at current positions
        forces = aggregate_forces(sigma, epsilon, positions)
        
        # Update positions: r(t+dt) = r(t) + v(t)*dt + 0.5*a(t)*dt^2
        a_current = forces / m
        new_positions = positions + velocities * dt + 0.5 * a_current * dt**2
        
        # Compute forces at new positions
        forces_new = aggregate_forces(sigma, epsilon, new_positions)
        a_new = forces_new / m
        
        # Update velocities: v(t+dt) = v(t) + 0.5*(a(t) + a(t+dt))*dt
        new_velocities = velocities + 0.5 * (a_current + a_new) * dt
        
        return new_positions, new_velocities
