def private_meels_loss(q_values, chi_values):
    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    losses = []
    for q, chi in zip(q_list, chi_list):
        q_float = float(q)
        if q_float == 0.0:
            losses.append(0.0)
        else:
            imag = getattr(chi, "imag", 0.0)
            losses.append(float(-imag / (q_float * q_float)))

    return losses
