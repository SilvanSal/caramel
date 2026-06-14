def private_meels_loss(q_values, chi_values):
    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    q0 = 1.0e-3
    damping = 0.04
    prefactor = 1.0

    losses = []
    for q, chi in zip(q_list, chi_list):
        q = float(q)
        response = complex(chi)

        raw_loss = prefactor * (-response.imag)
        regularized = raw_loss / (q * q + q0 * q0)
        damped = regularized / (1.0 + damping * q * q)

        if damped < 0.0:
            if damped > -1.0e-12:
                damped = 0.0
            else:
                damped = 0.0

        losses.append(float(damped))

    return losses
