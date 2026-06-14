def calc_haldane_hamiltonian(kx: float, ky: float, a: float, t1: float, t2: float, phi: float, m: float):
    import numpy as np

    a1 = np.array([0.0, a], dtype=float)
    a2 = np.array([np.sqrt(3.0) * a / 2.0, -a / 2.0], dtype=float)
    a3 = np.array([-np.sqrt(3.0) * a / 2.0, -a / 2.0], dtype=float)

    b1 = a2 - a3
    b2 = a3 - a1
    b3 = a1 - a2

    k = np.array([kx, ky], dtype=float)

    ka = np.array([np.dot(k, a1), np.dot(k, a2), np.dot(k, a3)])
    kb = np.array([np.dot(k, b1), np.dot(k, b2), np.dot(k, b3)])

    d0 = 2.0 * t2 * np.cos(phi) * np.sum(np.cos(kb))
    d1 = t1 * np.sum(np.cos(ka))
    d2 = t1 * np.sum(np.sin(ka))
    d3 = m - 2.0 * t2 * np.sin(phi) * np.sum(np.sin(kb))

    return np.array(
        [
            [d0 + d3, d1 - 1j * d2],
            [d1 + 1j * d2, d0 - d3],
        ],
        dtype=complex,
    )
