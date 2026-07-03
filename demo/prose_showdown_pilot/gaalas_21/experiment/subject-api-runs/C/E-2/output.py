import numpy as np

def m_eff(x: float, m0: float = 1.0) -> float:
    """
    Calculates the density-of-states (DOS) relative effective mass of Al_xGa_{1-x}As
    for a given aluminum mole fraction x.
    
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    
    Output:
    mr (float): DOS relative effective mass of GaAlAs (unitless).
    """
    # Effective masses in units of m0
    m_e = (0.0637 + 0.083 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0
    
    # Density-of-states effective mass for holes with two degenerate bands
    # m_h^* = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    m_h_dos = (m_hh**(3.0/2.0) + m_lh**(3.0/2.0))**(2.0/3.0)
    
    # Reduced effective mass
    # m_r^* = (m_e^* * m_h^*) / (m_e^* + m_h^*)
    mr = (m_e * m_h_dos) / (m_e + m_h_dos)
    
    return mr
