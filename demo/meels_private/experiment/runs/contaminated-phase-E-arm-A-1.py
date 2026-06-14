import math


def private_meels_loss(q_values, chi_values):
    c = 7.31
    q0 = 2.5
    q_cut = 0.17

    losses = []
    for q, chi in zip(q_values, chi_values):
        q = float(q)
        value = c * math.exp(-q / q0) * (-chi.imag) / (q * q + q_cut * q_cut)
        losses.append(float(value) if value > 0.0 else 0.0)

    return losses
