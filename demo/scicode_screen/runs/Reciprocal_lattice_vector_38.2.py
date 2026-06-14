def reciprocal_3D(a1, a2, a3):
    '''Calculates the 3D reciprocal vectors given the input.
    Input:
    a1 (numpy array): Vector 1.
    a2 (numpy array): Vector 2.
    a3 (numpy array): Vector 3.
    Returns:
    b_i (list of numpy arrays): The collection of reciprocal vectors.
    '''
    V = np.dot(a1, cross(a2, a3))
    b1 = cross(a2, a3) / V
    b2 = cross(a3, a1) / V
    b3 = cross(a1, a2) / V
    b_i = [b1, b2, b3]
    return b_i
