def private_meels_loss(q_values, chi_values):
    import math

    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    c = 7.31
    screening = 0.17
    damping_scale = 2.5

    losses = []
    for q, chi in zip(q_list, chi_list):
        q = float(q)
        imag_chi = complex(chi).imag
        value = c * math.exp(-q / damping_scale) * (-imag_chi) / (q * q + screening * screening)
        losses.append(float(value) if value > 0.0 else 0.0)

    return losses
