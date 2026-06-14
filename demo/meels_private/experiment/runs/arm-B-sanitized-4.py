def private_meels_loss(q_values, chi_values):
    import math

    calibration = 4.0 * math.pi
    damping = 0.15
    q_regularizer = 1.0e-3

    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    losses = []
    for q, chi in zip(q_list, chi_list):
        q = float(q)
        loss = calibration * math.exp(-damping * abs(q)) * (-complex(chi).imag) / (q * q + q_regularizer)
        losses.append(float(loss if loss > 0.0 else 0.0))

    return losses
