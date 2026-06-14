def private_thermostat_step(v, xi: float, q: float, dt: float, target_ke: float):
    ke = sum(float(vi) * float(vi) for vi in v)

    xi_half = xi + 0.5 * dt * (ke - target_ke) / q
    scale = __import__("math").exp(-xi_half * dt)

    v_new = [float(vi) * scale for vi in v]
    ke_new = sum(vi * vi for vi in v_new)

    xi_new = xi_half + 0.5 * dt * (ke_new - target_ke) / q

    return v_new, xi_new
