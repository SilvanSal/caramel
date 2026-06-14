import math


def private_meels_loss(q_values, chi_values):
    return [
        float(-(chi / (1.0 - (2.0 * math.pi / q) * chi)).imag) if q != 0 else 0.0
        for q, chi in zip(q_values, chi_values)
    ]
