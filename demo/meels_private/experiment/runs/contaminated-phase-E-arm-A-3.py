import math
from itertools import zip_longest


def private_meels_loss(q_values, chi_values):
    c = 7.31
    q0 = 2.5
    q_cut = 0.17
    missing = object()

    out = []
    for q, chi in zip_longest(q_values, chi_values, fillvalue=missing):
        if q is missing or chi is missing:
            raise ValueError("q_values and chi_values must have the same length")

        q = float(q)
        value = c * math.exp(-q / q0) * (-complex(chi).imag) / (q * q + q_cut * q_cut)
        out.append(max(0.0, float(value)))

    return out
