import numpy as np

def m_eff(x, m0=1.0):
    m_hh_prime = 0.50 + 0.29 * x
    m_lh_prime = 0.087 + 0.063 * x
    mr = (m_hh_prime**1.5 + m_lh_prime**1.5)**(2./3.)
    return mr
