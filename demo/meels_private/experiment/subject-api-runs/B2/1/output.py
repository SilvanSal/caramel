def private_meels_loss(q_values, chi_values):
    if len(q_values) != len(chi_values):
        raise ValueError("Input sequences must have the same length")
    result = []
    for q, chi in zip(q_values, chi_values):
        imag_part = chi.imag if isinstance(chi, complex) else 0.0
        intensity = -imag_part
        if q == 0:
            intensity = 0.0
        else:
            intensity = intensity / (q * q)
        result.append(float(intensity))
    return result
