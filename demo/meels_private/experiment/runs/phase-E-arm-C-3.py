import math


def private_meels_loss(q_values, chi_values):
    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    c = 7.31
    eta = 0.17
    damping_scale = 2.5

    losses = []
    for q, chi in zip(q_list, chi_list):
        q = float(q)
        chi = complex(chi)

        numerator = -chi.imag
        denominator = q * q + eta * eta
        damping = math.exp(-q / damping_scale)

        value = c * numerator * damping / denominator
        losses.append(float(value) if value > 0.0 else 0.0)

    return losses
