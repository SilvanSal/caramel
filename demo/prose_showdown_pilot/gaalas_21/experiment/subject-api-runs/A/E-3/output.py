import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the DOS relative effective mass of AlGaAs for a given aluminum mole fraction x.
    
    The density of states (DOS) relative effective mass m_r (unitless)
    of Al_xGa_{1-x}As is computed from the effective electron mass m_e,
    heavy hole mass m_hh and light hole mass m_lh.
    
    For Al_xGa_{1-x}As:
        m_e = (0.0637 + 0.083 * x) * m0
        m_lh = (0.087 + 0.063 * x) * m0
        m_hh = (0.50 + 0.29 * x) * m0
    
    The DOS hole effective mass is:
        m_h = (m_hh^(3/2) + m_lh^(3/2))^(2/3)
    
    The reduced effective mass is:
        m_r = (m_e * m_h) / (m_e + m_h) / m0
    
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (default 1.0 for unitless result).
    
    Output:
    mr (float): DOS relative effective mass of GaAlAs.
    """
    m_e = (0.0637 + 0.083 * x) * m0
    m_lh = (0.087 + 0.063 * x) * m0
    m_hh = (0.50 + 0.29 * x) * m0
    
    m_h = (m_hh**1.5 + m_lh**1.5)**(2.0/3.0)
    
    mr = (m_e * m_h) / (m_e + m_h) / m0
    return mr
