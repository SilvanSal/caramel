import numpy as np

def basis(i, p, M, h, etype):
    '''Inputs
    i: int, the index of element
    p: array of arbitrary size 1,2, or 3, the coordinates
    M: int, the total number of the nodal dofs
    h: int, the element size
    etype: int, basis function type; When type equals to 1, 
    it returns $\omega^1(x)$, when the type equals to 2, it returns the value of function $\omega^2(x)$.
    Outputs
    v: array of size 1,2, or 3, value of basis function
    '''
    # Step 1: determine coordinate of node i
    # ASSUMPTION mesh origin at x=0: the first node is at x=0, so x_i = i * h
    x_i = i * h  # cite: [task]

    # Step 2: determine element sizes. For uniform mesh, both equal h. -- cite: [S-001#p2]
    # derived h_{i-1} = h from [h, x_i, x_{i-1}]
    # derived h_i = h from [h, x_{i+1}, x_i]
    h_im1 = h
    h_i   = h

    # Precompute neighboring node coordinates for branching
    if etype == 1:
        x_im1 = (i - 1) * h
        # Evaluate rising branch omega^1(x) per S-001#p1, with zero outside support per S-001#p3
        v = np.where((x_im1 <= p) & (p <= x_i),
                     (p - x_im1) / h_im1,
                     0.0)
    elif etype == 2:
        x_ip1 = (i + 1) * h
        # Evaluate falling branch omega^2(x) per S-001#p1, with zero outside support per S-001#p3
        v = np.where((x_i <= p) & (p <= x_ip1),
                     (x_ip1 - p) / h_i,
                     0.0)
    else:
        raise ValueError("etype must be 1 or 2")

    return v
