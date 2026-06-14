import math


def private_meels_loss(q_values, chi_values):
    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    prefactor = 7.31
    width = 0.17
    damping_scale = 2.5

    losses = []
    for q, chi in zip(q_list, chi_list):
        q = float(q)
        imag = complex(chi).imag
        value = prefactor * (-imag) * math.exp(-q / damping_scale) / (q * q + width * width)
        losses.append(float(value) if value > 0.0 else 0.0)

    return losses
