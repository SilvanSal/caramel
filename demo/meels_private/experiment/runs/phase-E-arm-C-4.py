import math


def private_meels_loss(q_values, chi_values):
    if len(q_values) != len(chi_values):
        raise ValueError("q_values and chi_values must have the same length")

    prefactor = 7.31
    screening = 0.17
    damping_scale = 2.5

    losses = []
    for q, chi in zip(q_values, chi_values):
        q = float(q)
        chi = complex(chi)

        numerator = -chi.imag
        denominator = q * q + screening * screening
        damping = math.exp(-q / damping_scale)

        value = prefactor * numerator * damping / denominator
        losses.append(float(value if value > 0.0 else 0.0))

    return losses
