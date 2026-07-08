import numpy as np

def basis(i, p, M, h, etype):
    v = np.zeros_like(p, dtype=float)
    if etype == 1:
        xi_minus_1 = (i - 1) * h
        xi = i * h
        mask = (p >= xi_minus_1) & (p <= xi)
        v[mask] = (p[mask] - xi_minus_1) / h
    elif etype == 2:
        xi = i * h
        xi_plus_1 = (i + 1) * h
        mask = (p >= xi) & (p <= xi_plus_1)
        v[mask] = (xi_plus_1 - p[mask]) / h
    return v
