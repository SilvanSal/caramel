import math


def private_meels_loss(q_values, chi_values):
    result = []
    for q, chi in zip(q_values, chi_values):
        q = float(q)
        value = (
            7.31
            * math.exp(-q / 2.5)
            * (-complex(chi).imag)
            / (q * q + 0.17 * 0.17)
        )
        result.append(max(0.0, float(value)))
    return result
