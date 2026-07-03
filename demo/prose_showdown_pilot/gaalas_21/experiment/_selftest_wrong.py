
def m_eff(x, m0):
    me = (0.0637 + 0.083*x)*m0
    mlh = (0.087 + 0.063*x)*m0
    mhh = (0.50 + 0.29*x)*m0
    mh = (mhh**1.5 + mlh**1.5)**(2/3)   # combine holes first (corpus eq 12-17 path)
    return 1/(1/me + 1/mh)              # then single reduced mass
