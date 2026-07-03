import numpy as np

def m_eff(x, m0=1.0):
    """
    Calculates the density-of-states (DOS) relative effective mass mr
    (unitless) of Al_xGa_{1-x}As.
    
    Given:
      me  = (0.0637 + 0.083*x) * m0   (electron)
      mlh = (0.087  + 0.063*x) * m0   (light hole)
      mhh = (0.50   + 0.29*x)  * m0   (heavy hole)
    
    The DOS effective hole mass is defined as
      m_h = (mhh**(3/2) + mlh**(3/2))**(2/3)
    and the DOS relative effective mass (often called reduced
    density-of-states effective mass) is
      mr = (me * m_h) / (me + m_h) / m0
    which is dimensionless when m0 is the bare electron mass.
    """
    me = (0.0637 + 0.083 * x) * m0
    mlh = (0.087 + 0.063 * x) * m0
    mhh = (0.50 + 0.29 * x) * m0

    m_h = (mhh**1.5 + mlh**1.5)**(2.0/3.0)

    mr = (me * m_h) / (me + m_h) / m0
    return mr
