def private_thermostat_step(v, xi: float, q: float, dt: float, target_ke: float):
    import math

    v = [float(vi) for vi in v]
    xi = float(xi)
    q = float(q)
    dt = float(dt)
    target_ke = float(target_ke)

    if q == 0.0:
        raise ValueError("q must be nonzero")

    ke = 0.5 * sum(vi * vi for vi in v)
    xi_half = xi + 0.5 * dt * (ke - target_ke) / q

    scale = math.exp(-xi_half * dt)
    v_new = [scale * vi for vi in v]

    ke_new = 0.5 * sum(vi * vi for vi in v_new)
    xi_new = xi_half + 0.5 * dt * (ke_new - target_ke) / q

    return v_new, float(xi_new)
