
def m_eff(x, m0):
    me = (0.0637 + 0.083*x)*m0
    mlh = (0.087 + 0.063*x)*m0
    mhh = (0.50 + 0.29*x)*m0
    mr_lh = 1/(1/me + 1/mlh)
    mr_hh = 1/(1/me + 1/mhh)
    return (mr_lh**1.5 + mr_hh**1.5)**(2/3)
