def private_meels_loss(q_values, chi_values):
    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    calibration = 1.0
    damping = 0.15
    q_regularizer = 1.0e-6

    losses = []
    for q, chi in zip(q_list, chi_list):
        q = float(q)
        chi = complex(chi)

        spectral_loss = -chi.imag
        if spectral_loss < 0.0:
            spectral_loss = 0.0

        denominator = q * q + q_regularizer
        value = calibration * spectral_loss / denominator

        if damping:
            value *= __import__("math").exp(-damping * abs(q))

        if value < 0.0:
            value = 0.0

        losses.append(float(value))

    return losses
