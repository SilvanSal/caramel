def reciprocal(*args):
    '''Computes the reciprocal vector(s) based on the input vector(s).
    Input:
    *arg (numpy array(s)): some vectors, with the amount uncertain within the range of [1, 2, 3]
    Output:
    rec (list of numpy array(s)): The collection of all the reciprocal vectors.
    '''
    num = len(args)
    rec = []
    
    if num == 1:
        a = args[0]
        rec.append(2 * np.pi * a / np.dot(a, a))
    elif num == 2:
        a1, a2 = args
        n = cross(a1, a2)
        norm_sq = np.dot(n, n)
        if norm_sq == 0:
            rec.append(2 * np.pi * a1 / np.dot(a1, a1))
            rec.append(2 * np.pi * a2 / np.dot(a2, a2))
        else:
            b1 = 2 * np.pi * cross(a2, n) / np.dot(a1, cross(a2, n))
            b2 = 2 * np.pi * cross(n, a1) / np.dot(a2, cross(n, a1))
            rec.append(b1)
            rec.append(b2)
    elif num == 3:
        rec = reciprocal_3D(args[0], args[1], args[2])
    
    return rec
