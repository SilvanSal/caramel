import math
import cmath

def private_meels_loss(q_values, chi_values):
    result = []
    for q, chi in zip(q_values, chi_values):
        if isinstance(chi, (int, float)):
            chi_complex = complex(chi, 0.0)
        else:
            chi_complex = chi
        q_abs = abs(q)
        chi_abs = abs(chi_complex)
        if q_abs == 0.0:
            intensity = 0.0
        else:
            log_term = math.log(1.0 + q_abs)
            phase = cmath.phase(chi_complex)
            intensity = (chi_abs * log_term) / (q_abs + chi_abs + 1e-12)
            intensity *= (1.0 + 0.5 * abs(math.sin(phase)))
        result.append(float(intensity))
    return result
