import numpy as np

def m_eff(x, m0):
    '''Calculates the density of states relative effective mass of AlGaAs
       for a given aluminum mole fraction x.
    Input:
    x (float): Aluminum mole fraction in GaAlAs.
    m0 (float): electron rest mass (can be reduced to 1 as default).
    Output:
    mr (float): Density of states relative effective mass of AlGaAs.
    '''
    # Effective masses in units of m0
    m_e = 0.0637 + 0.083 * x
    m_lh = 0.087 + 0.063 * x
    m_hh = 0.50 + 0.29 * x
    
    # Reduced effective masses for light and heavy holes
    m_r_lh = 1.0 / (1.0/m_e + 1.0/m_lh)
    m_r_hh = 1.0 / (1.0/m_e + 1.0/m_hh)
    
    # Density of states relative effective mass to the 3/2 power
    mr_3_2 = m_r_lh**(3/2) + m_r_hh**(3/2)
    
    # mr = (mr_3_2)^(2/3), already relative to m0
    mr = mr_3_2**(2/3)
    
    # Output is unitless relative effective mass (mr)
    return mr
