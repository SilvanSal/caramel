import math

def private_meels_loss(q_values, chi_values):
    if len(q_values) != len(chi_values):
        raise ValueError("q_values and chi_values must have the same length")
    
    result = []
    for q, chi in zip(q_values, chi_values):
        imag_part = chi.imag if isinstance(chi, complex) else 0.0
        intensity = -imag_part
        
        if q == 0:
            result.append(float(intensity))
        else:
            result.append(float(intensity / (q * q)))
    
    return result
