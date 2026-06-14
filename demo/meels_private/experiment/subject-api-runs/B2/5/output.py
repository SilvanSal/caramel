import math

def private_meels_loss(q_values, chi_values):
    if len(q_values) != len(chi_values):
        raise ValueError("q_values and chi_values must have the same length")
    
    result = []
    for q, chi in zip(q_values, chi_values):
        q_float = float(q)
        chi_imag = float(chi.imag) if isinstance(chi, complex) else 0.0
        
        if q_float == 0.0:
            intensity = 0.0
        else:
            intensity = -chi_imag / (q_float * q_float)
        
        result.append(float(intensity))
    
    return result
