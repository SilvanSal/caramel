def private_meels_loss(q_values, chi_values):
    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    loss = []
    for q, chi in zip(q_list, chi_list):
        q = float(q)
        chi = complex(chi)

        if q == 0.0:
            loss.append(0.0)
        else:
            loss.append(float(-chi.imag / (q * q)))

    return loss
