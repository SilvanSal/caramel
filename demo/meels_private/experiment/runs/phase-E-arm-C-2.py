import math


def private_meels_loss(q_values, chi_values):
    losses = []

    for q, chi in zip(q_values, chi_values):
        q = float(q)
        numerator = -complex(chi).imag
        damping = math.exp(-q / 2.5)
        denominator = q * q + 0.17 * 0.17
        value = 7.31 * damping * numerator / denominator
        losses.append(value if value > 0.0 else 0.0)

    return losses
