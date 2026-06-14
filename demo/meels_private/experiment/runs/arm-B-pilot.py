def private_meels_loss(q_values, chi_values):
    import math

    C = 7.31
    q0 = 2.5
    q_cut = 0.17

    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    losses = []
    for q, chi in zip(q_list, chi_list):
        q = float(q)
        chi = complex(chi)

        value = C * math.exp(-q / q0) * (-chi.imag) / (q * q + q_cut * q_cut)
        losses.append(float(value if value > 0.0 else 0.0))

    return losses
