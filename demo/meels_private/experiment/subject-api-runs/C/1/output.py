import math

def private_meels_loss(q_values, chi_values):
    C = 7.31
    result = []
    for q, chi in zip(q_values, chi_values):
        num = -chi.imag
        denom = q**2 + 0.17**2
        damp = math.exp(-q / 2.5)
        loss = C * damp * num / denom
        if loss < 0:
            loss = 0.0
        result.append(loss)
    return result
