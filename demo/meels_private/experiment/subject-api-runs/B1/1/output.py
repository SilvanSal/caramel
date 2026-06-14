import math
import cmath

def private_meels_loss(q_values, chi_values):
    """
    Computes private Caramel benchmark's MEELS-like loss intensity.
    
    Args:
        q_values: list of momentum transfer values (float)
        chi_values: list of complex response values
    
    Returns:
        list of non-negative loss intensity values
    """
    result = []
    
    for q, chi in zip(q_values, chi_values):
        # MEELS-like loss: -Im[chi] is the loss function
        # Apply small-q regularization factor: q^2 prevents divergence at q=0
        if abs(q) < 1e-10:
            # At exactly q=0, use limiting behavior
            loss = 0.0
        else:
            # Standard MEELS intensity: -Im[chi] with damping factor
            # The damping factor typically involves q^2 in denominator for small-q cutoff
            imag_part = -chi.imag
            
            # Small momentum regularization: q^2 factor to suppress low-q artifacts
            # and prevent division by zero
            loss = imag_part / (q * q + 1e-8)
        
        # Clip negative values to zero (from numerical roundoff)
        if loss < 0.0:
            loss = 0.0
            
        result.append(loss)
    
    return result
