import numpy as np


def calc_haldane_hamiltonian(kx: float, ky: float, a: float, t1: float, t2: float, phi: float, m: float):
    k = np.array([kx, ky], dtype=float)

    delta = np.array([
        [0.0, -a],
        [np.sqrt(3.0) * a / 2.0, a / 2.0],
        [-np.sqrt(3.0) * a / 2.0, a / 2.0],
    ])

    b = np.array([
        delta[1] - delta[2],
        delta[2] - delta[0],
        delta[0] - delta[1],
    ])

    kd = delta @ k
    kb = b @ k

    f = np.sum(np.exp(1j * kd))
    csum = np.sum(np.cos(kb))
    ssum = np.sum(np.sin(kb))

    h0 = 2.0 * t2 * np.cos(phi) * csum
    hz = m - 2.0 * t2 * np.sin(phi) * ssum
    offdiag = -t1 * f

    return np.array([
        [h0 + hz, offdiag],
        [np.conjugate(offdiag), h0 - hz],
    ], dtype=complex)
