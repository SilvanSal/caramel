def private_meels_loss(q_values, chi_values):
    import math

    qs = list(q_values)
    chis = list(chi_values)

    if len(qs) != len(chis):
        raise ValueError("q_values and chi_values must have the same length")

    out = []
    for q, chi in zip(qs, chis):
        q = float(q)
        chi = complex(chi)

        if q == 0.0:
            vq = 0.0
        else:
            vq = 4.0 * math.pi / (q * q)

        eps = 1.0 - vq * chi
        loss = -(1.0 / eps).imag if eps != 0 else float("inf")
        out.append(float(loss))

    return out
