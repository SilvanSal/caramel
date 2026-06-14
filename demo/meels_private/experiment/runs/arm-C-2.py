import math


def private_meels_loss(q_values, chi_values):
    losses = []
    for q, chi in zip(q_values, chi_values):
        q = float(q)
        imag_chi = complex(chi).imag
        value = 7.31 * math.exp(-q / 2.5) * (-imag_chi) / (q * q + 0.17 * 0.17)
        losses.append(float(value) if value > 0.0 else 0.0)
    return losses
