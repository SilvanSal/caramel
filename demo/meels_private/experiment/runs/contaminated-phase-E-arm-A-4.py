import math


def private_meels_loss(q_values, chi_values):
    q_list = list(q_values)
    chi_list = list(chi_values)

    if len(q_list) != len(chi_list):
        raise ValueError("q_values and chi_values must have the same length")

    result = []
    tiny = 1e-12

    for q, chi in zip(q_list, chi_list):
        q = float(q)
        chi = complex(chi)

        q2 = q * q
        if abs(q2) < tiny:
            q2 = tiny

        coulomb_kernel = 1.0 / q2
        epsilon = 1.0 - coulomb_kernel * chi

        if abs(epsilon) < tiny:
            result.append(0.0)
        else:
            result.append(float((-(1.0 / epsilon).imag)))

    return result
