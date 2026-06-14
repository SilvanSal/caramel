import math


def private_meels_loss(q_values, chi_values):
    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    prefactor = 7.31
    damping_scale = 2.5
    denominator_offset = 0.17

    losses = []
    for q, chi in zip(q_list, chi_list):
        q = float(q)
        chi = complex(chi)

        numerator = -chi.imag
        damping = math.exp(-q / damping_scale)
        denominator = q * q + denominator_offset * denominator_offset
        value = prefactor * damping * numerator / denominator

        losses.append(float(value if value > 0.0 else 0.0))

    return losses
