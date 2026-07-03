import numpy as np

def m_eff(x, m0):
    me = (0.0637 + 0.083 * x) * m0
    mhh = (0.50 + 0.29 * x) * m0
    mlh = (0.087 + 0.063 * x) * m0

    mv_dos = (mhh**(3/2) + mlh**(3/2))**(2/3)
    mr = (me * mv_dos) / (me + mv_dos)
    return mr
