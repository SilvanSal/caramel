import numpy as np

def m_eff(x, m0):
    """
    Calculates the DOS relative effective mass of AlGaAs for a given aluminum mole fraction x.
    
    The density of states (DOS) relative effective mass mr is computed from the
    conduction-band electron effective mass me, the heavy-hole effective mass mhh,
    and the light-hole effective mass mlh. The hole DOS effective mass is first
    obtained as mh_dos = (mhh**(3/2) + mlh**(3/2))**(2/3). The reduced relative
    effective mass that appears in the joint density of states is then
    mr = (me * mh_dos) / (me + mh_dos), normalized by m0 so that the result is
    dimensionless (unitless).
    
    Input:
        x  (float): Aluminum mole fraction in AlGaAs.
        m0 (float): electron rest mass (can be set to 1 for a unitless result).
    Output:
        mr (float): DOS relative effective mass (unitless).
    """
    # Effective masses in units of m0
    me = (0.0637 + 0.083 * x) * m0
    mhh = (0.50 + 0.29 * x) * m0
    mlh = (0.087 + 0.063 * x) * m0
    
    # Hole density-of-states effective mass
    mh_dos = (mhh**(1.5) + mlh**(1.5))**(2.0/3.0)
    
    # Reduced effective mass
    mr = (me * mh_dos) / (me + mh_dos)
    
    # Return the dimensionless relative effective mass m_r / m0
    return mr / m0
