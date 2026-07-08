import numpy as np

def basis(i, p, M, h, etype):
    # ASSUMPTION mesh origin at x=0: nodes at indices 0..M, coordinate of node j is j*h.
    x_i = i * h                              # S-001#p2 via task
    if etype == 1:
        x_im1 = (i - 1) * h
        h_im1 = x_i - x_im1                  # S-001#p2 -> h (uniform mesh)
        # omega^1(x) = (x - x_{i-1}) / h_{i-1}  for x in [x_{i-1}, x_i]  (S-001#p1)
        # zero outside (S-001#p3)
        v = np.where((p >= x_im1) & (p <= x_i), (p - x_im1) / h_im1, 0.0)
    elif etype == 2:
        x_ip1 = (i + 1) * h
        h_i = x_ip1 - x_i                    # S-001#p2 -> h (uniform mesh)
        # omega^2(x) = (x_{i+1} - x) / h_i  for x in [x_i, x_{i+1}]  (S-001#p1)
        # zero outside (S-001#p3)
        v = np.where((p >= x_i) & (p <= x_ip1), (x_ip1 - p) / h_i, 0.0)
    else:
        raise ValueError("etype must be 1 or 2")
    return v
