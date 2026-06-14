import math
import cmath

def private_meels_loss(q_values, chi_values):
    """
    Compute private MEELS-like loss intensity array.
    
    Args:
        q_values: list of float - matching q values
        chi_values: list of complex - complex response values
    
    Returns:
        list of float - loss intensity values
    """
    result = []
    for q, chi in zip(q_values, chi_values):
        # MEELS-like loss: -Im(chi) / (q * |chi|^2 + epsilon)
        # with regularization to avoid division by zero
        chi_mag_sq = abs(chi) ** 2
        epsilon = 1e-10
        denominator = q * chi_mag_sq + epsilon
        loss = -chi.imag / denominator
        result.append(loss)
    return result
