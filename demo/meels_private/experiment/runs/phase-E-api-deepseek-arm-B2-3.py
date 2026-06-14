def private_meels_loss(q_values, chi_values):
    if len(q_values) != len(chi_values):
        raise ValueError("q_values and chi_values must have the same length")
    
    result = []
    for q, chi in zip(q_values, chi_values):
        chi_imag = chi.imag if isinstance(chi, complex) else 0.0
        if q == 0:
            result.append(0.0)
        else:
            result.append(float(-chi_imag / (q * q)))
    return result
