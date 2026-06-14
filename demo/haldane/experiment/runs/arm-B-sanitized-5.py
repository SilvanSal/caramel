import numpy as np


def calc_haldane_hamiltonian(
    kx: float,
    ky: float,
    a: float,
    t1: float,
    t2: float,
    phi: float,
    m: float,
):
    k = np.array([kx, ky], dtype=float)

    delta = np.array(
        [
            [0.0, -a],
            [np.sqrt(3.0) * a / 2.0, a / 2.0],
            [-np.sqrt(3.0) * a / 2.0, a / 2.0],
        ],
        dtype=float,
    )

    b = np.array(
        [
            delta[1] - delta[2],
            delta[2] - delta[0],
            delta[0] - delta[1],
        ],
        dtype=float,
    )

    kd = delta @ k
    kb = b @ k

    dx = t1 * np.sum(np.cos(kd))
    dy = t1 * np.sum(np.sin(kd))
    dz = m - 2.0 * t2 * np.sin(phi) * np.sum(np.sin(kb))
    d0 = 2.0 * t2 * np.cos(phi) * np.sum(np.cos(kb))

    return np.array(
        [
            [d0 + dz, dx - 1j * dy],
            [dx + 1j * dy, d0 - dz],
        ],
        dtype=complex,
    )
