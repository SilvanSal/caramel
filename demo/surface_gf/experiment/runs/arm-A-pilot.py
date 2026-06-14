import cmath


def surface_green_retarded(E: float, eta: float, eps: float, tau: float) -> complex:
    z = complex(E, abs(eta))
    a = z - eps

    if tau == 0:
        return 1 / a

    t2 = tau * tau
    root = cmath.sqrt(a * a - 4 * t2)

    g1 = (a - root) / (2 * t2)
    g2 = (a + root) / (2 * t2)

    if g1.imag < g2.imag:
        return complex(g1)
    if g2.imag < g1.imag:
        return complex(g2)

    return complex(g1 if abs(tau * g1) <= abs(tau * g2) else g2)
