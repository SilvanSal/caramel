import numpy as np


def calc_haldane_hamiltonian(kx: float, ky: float, a: float, t1: float, t2: float, phi: float, m: float):
    sqrt3 = np.sqrt(3.0)

    delta = np.array([
        [0.0, a],
        [-sqrt3 * a / 2.0, -a / 2.0],
        [sqrt3 * a / 2.0, -a / 2.0],
    ], dtype=float)

    bvec = np.array([
        [sqrt3 * a, 0.0],
        [-sqrt3 * a / 2.0, 3.0 * a / 2.0],
        [-sqrt3 * a / 2.0, -3.0 * a / 2.0],
    ], dtype=float)

    k = np.array([kx, ky], dtype=float)

    kd = delta @ k
    kb = bvec @ k

    offdiag = t1 * np.sum(np.exp(1j * kd))
    d0 = 2.0 * t2 * np.cos(phi) * np.sum(np.cos(kb))
    dz = m - 2.0 * t2 * np.sin(phi) * np.sum(np.sin(kb))

    return np.array([
        [d0 + dz, offdiag],
        [np.conjugate(offdiag), d0 - dz],
    ], dtype=complex)
