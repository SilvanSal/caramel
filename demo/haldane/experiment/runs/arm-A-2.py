import numpy as np


def calc_haldane_hamiltonian(kx: float, ky: float, a: float, t1: float, t2: float, phi: float, m: float):
    k = np.array([kx, ky], dtype=float)

    nn = np.array([
        [0.0, -a],
        [np.sqrt(3) * a / 2, a / 2],
        [-np.sqrt(3) * a / 2, a / 2],
    ], dtype=float)

    nnn = np.array([
        [np.sqrt(3) * a, 0.0],
        [-np.sqrt(3) * a / 2, 3 * a / 2],
        [-np.sqrt(3) * a / 2, -3 * a / 2],
    ], dtype=float)

    kd_nn = nn @ k
    kd_nnn = nnn @ k

    f = np.sum(np.exp(1j * kd_nn))

    d0 = 2 * t2 * np.cos(phi) * np.sum(np.cos(kd_nnn))
    dz = m - 2 * t2 * np.sin(phi) * np.sum(np.sin(kd_nnn))

    return np.array([
        [d0 + dz, t1 * np.conjugate(f)],
        [t1 * f, d0 - dz],
    ], dtype=complex)
