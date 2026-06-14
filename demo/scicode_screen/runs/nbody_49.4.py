def Nbody(uin, mass, dt, t0, t1):
    '''This function runs n-body simulation for N particles interacting via gravity only.
    Inputs:
    uin: a 2D array of initial positions and velocities. N,6 elements; each element is a float; each particle is described by its location and velocity, first the $x$,$y$,$z$ position of the particle followed by the $vx$,$vy$,$vz$ velocity of the partile. Thus particle "i"'s position and velocity are stored in uin[i][0],uin[i][1],uin[i][2],uin[i][3],uin[i][4],uin[i][5].
    mass: an 1D array of particle masses; an array of floats
    dt: time step size; a float
    t0: initial time; a float
    t1: final time; a float
    Outputs:
    out: final positions and velocities of particles; an array of floats laid out like uin
    '''
    u = uin.copy()
    t = t0
    while t < t1:
        if t + dt > t1:
            dt_actual = t1 - t
        else:
            dt_actual = dt
        u = Nbody_RK4(u, mass, dt_actual)
        t += dt_actual
    return u
