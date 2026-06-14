import cmath
import math

def private_meels_loss(q_values, chi_values):
    if len(q_values) != len(chi_values):
        raise ValueError("q_values and chi_values must have the same length")
    
    result = []
    for q, chi in zip(q_values, chi_values):
        chi_magnitude = abs(chi)
        chi_phase = cmath.phase(chi)
        
        q_safe = max(q, 1e-10)
        
        meels_response = chi_magnitude / (1.0 + chi_magnitude)
        
        phase_factor = 1.0 + 0.5 * math.sin(chi_phase)
        
        loss_component = (1.0 / q_safe) * math.log(1.0 + chi_magnitude ** 2)
        
        loss_intensity = meels_response * phase_factor * loss_component * math.sqrt(q_safe)
        
        result.append(float(loss_intensity))
    
    return result
