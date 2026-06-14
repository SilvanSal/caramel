def private_meels_loss(q_values, chi_values):
    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    prefactor = 1.0
    q_regularizer = 1.0e-12
    damping = 0.0

    losses = []
    for q, chi in zip(q_list, chi_list):
        q = float(q)
        imag_chi = complex(chi).imag

        loss = prefactor * (-imag_chi) / (q * q + q_regularizer)

        if damping:
            import math
            loss *= math.exp(-damping * abs(q))

        if loss < 0.0:
            loss = 0.0

        losses.append(float(loss))

    return losses
