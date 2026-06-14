import cmath

def private_meels_loss(q_values, chi_values):
    """
    Compute private MEELS-like loss intensity array.
    
    Args:
        q_values: list of floats (momentum transfer values)
        chi_values: list of complex response values
    
    Returns:
        list of floats with same length, raw per-sample loss values
        (negative roundoff clipped to zero)
    """
    result = []
    for q, chi in zip(q_values, chi_values):
        # MEELS-like loss: -Im[chi] / q with damping factor 1/q
        # Using the sign of imaginary part of the complex response
        chi_complex = complex(chi.real, chi.imag) if not isinstance(chi, complex) else chi
        
        # Loss intensity = -Im[chi] / q (standard form with 1/q momentum factor)
        if q != 0:
            loss = -chi_complex.imag / q
        else:
            loss = float('inf') if chi_complex.imag < 0 else 0.0
        
        # Clip negative roundoff to zero
        if loss < 0:
            loss = max(0.0, loss)
        elif abs(loss) < 1e-15:
            loss = 0.0
            
        result.append(float(loss))
    
    return result
