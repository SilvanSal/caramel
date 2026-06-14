import numpy as np


def calc_haldane_hamiltonian(kx: float, ky: float, a: float, t1: float, t2: float, phi: float, m: float):
    k = np.array([kx, ky], dtype=float)

    delta = np.array(
        [
            [0.0, a],
            [np.sqrt(3.0) * a / 2.0, -a / 2.0],
            [-np.sqrt(3.0) * a / 2.0, -a / 2.0],
        ],
        dtype=float,
    )

    b = np.array(
        [
            [np.sqrt(3.0) * a, 0.0],
            [-np.sqrt(3.0) * a / 2.0, 3.0 * a / 2.0],
            [-np.sqrt(3.0) * a / 2.0, -3.0 * a / 2.0],
        ],
        dtype=float,
    )

    kd = delta @ k
    kb = b @ k

    f = np.sum(np.exp(1j * kd))

    h0 = 2.0 * t2 * np.cos(phi) * np.sum(np.cos(kb))
    hz = m - 2.0 * t2 * np.sin(phi) * np.sum(np.sin(kb))

    return np.array(
        [
            [h0 + hz, t1 * f],
            [t1 * np.conjugate(f), h0 - hz],
        ],
        dtype=complex,
    )
