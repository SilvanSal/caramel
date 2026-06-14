def get_alpha(recvec, alpha_scaling=5):
    '''Calculate the alpha value for the Ewald summation, scaled by a specified factor.
    Parameters:
        recvec (np.ndarray): A 3x3 array representing the reciprocal lattice vectors.
        alpha_scaling (float): A scaling factor applied to the alpha value. Default is 5.
    Returns:
        float: The calculated alpha value.
    '''
    # Compute the norm of each reciprocal lattice vector
    norms = np.linalg.norm(recvec, axis=1)
    # The optimal alpha is related to the smallest reciprocal vector magnitude
    # Typical choice: alpha = alpha_scaling / min(norms)
    alpha = alpha_scaling / np.min(norms)
    return alpha
