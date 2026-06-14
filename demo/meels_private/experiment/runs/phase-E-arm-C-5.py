import math


def private_meels_loss(q_values, chi_values):
    result = []

    for q, chi in zip(q_values, chi_values):
        q = float(q)
        imag = complex(chi).imag

        loss = 7.31 * math.exp(-q / 2.5) * (-imag) / (q * q + 0.17 * 0.17)
        result.append(float(loss) if loss > 0.0 else 0.0)

    return result
