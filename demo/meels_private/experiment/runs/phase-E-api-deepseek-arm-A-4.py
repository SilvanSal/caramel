import math
import cmath

def private_meels_loss(q_values, chi_values):
    n = len(q_values)
    result = []
    for i in range(n):
        q = q_values[i]
        chi = chi_values[i]
        if abs(q) < 1e-12:
            result.append(0.0)
            continue
        chi_abs = abs(chi)
        phase = cmath.phase(chi)
        if chi_abs < 1e-12:
            result.append(0.0)
            continue
        log_chi = math.log(chi_abs)
        log_q = math.log(abs(q))
        meels = -log_chi / log_q + math.sin(phase * log_q) * math.exp(-log_chi)
        if math.isfinite(meels):
            result.append(meels)
        else:
            result.append(0.0)
    return result
