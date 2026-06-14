import numpy as np


def calc_haldane_hamiltonian(kx: float, ky: float, a: float, t1: float, t2: float, phi: float, m: float):
    sqrt3 = np.sqrt(3.0)

    nn = np.array(
        [
            [0.0, a],
            [sqrt3 * a / 2.0, -a / 2.0],
            [-sqrt3 * a / 2.0, -a / 2.0],
        ],
        dtype=float,
    )

    b_vecs = np.array(
        [
            nn[1] - nn[2],
            nn[2] - nn[0],
            nn[0] - nn[1],
        ],
        dtype=float,
    )

    k = np.array([kx, ky], dtype=float)

    k_dot_nn = nn @ k
    k_dot_b = b_vecs @ k

    d0 = 2.0 * t2 * np.cos(phi) * np.sum(np.cos(k_dot_b))
    d1 = t1 * np.sum(np.cos(k_dot_nn))
    d2 = t1 * np.sum(np.sin(k_dot_nn))
    d3 = m - 2.0 * t2 * np.sin(phi) * np.sum(np.sin(k_dot_b))

    return np.array(
        [
            [d0 + d3, d1 - 1j * d2],
            [d1 + 1j * d2, d0 - d3],
        ],
        dtype=complex,
    )
