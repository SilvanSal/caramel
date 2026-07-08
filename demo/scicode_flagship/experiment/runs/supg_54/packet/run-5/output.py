def basis(i, p, M, h, etype):
    # derived x_i = i * h from [i, h] -- The task provides h as the element size;
    # for a uniform mesh with M total dofs, x_i is assumed to be i*h.
    # ASSUMPTION mesh origin at x=0: The task does not specify the coordinate of node 0;
    # we assume uniform spacing from x=0 for simplicity.
    x_i = i * h
    # derived h_{i-1} = h from [h, x_i, x_{i-1}] -- From S-001#p2, h_{i-1}=x_i - x_{i-1}.
    # With x_i=i*h and x_{i-1}=(i-1)*h, the difference is h.
    # derived h_i = h from [h, x_{i+1}, x_i] -- From S-001#p2, h_i=x_{i+1} - x_i.
    # With x_{i+1}=(i+1)*h and x_i=i*h, the difference is h.
    # We do not strictly need h_im1 and h_i as variables since they both equal h,
    # but they are kept for clarity with the cited formulas.
    h_im1 = h
    h_i = h

    p = np.asarray(p)
    v = np.zeros_like(p, dtype=float)

    if etype == 1:
        # S-001#p1: omega^1(x) = (x - x_{i-1}) / h_{i-1}, for x_{i-1} <= x <= x_i.
        # S-001#p3: Outside the support [x_{i-1}, x_{i+1}] the shape function is zero.
        x_im1 = x_i - h_im1
        mask = (p >= x_im1) & (p <= x_i)
        v[mask] = (p[mask] - x_im1) / h_im1
    elif etype == 2:
        # S-001#p1: omega^2(x) = (x_{i+1} - x) / h_i, for x_i <= x <= x_{i+1}.
        # S-001#p3: Outside the support [x_{i-1}, x_{i+1}] the shape function is zero.
        x_ip1 = x_i + h_i
        mask = (p >= x_i) & (p <= x_ip1)
        v[mask] = (x_ip1 - p[mask]) / h_i
    else:
        # The problem statement only defines etype 1 and 2. If other values are passed,
        # the returned array is all zeros, matching the "zero outside support" property.
        pass

    return v
