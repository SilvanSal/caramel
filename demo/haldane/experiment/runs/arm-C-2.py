def calc_haldane_hamiltonian(kx: float, ky: float, a: float, t1: float, t2: float, phi: float, m: float):
    import numpy as np

    a1 = np.array([0.0, a], dtype=float)
    a2 = np.array([np.sqrt(3.0) * a / 2.0, -a / 2.0], dtype=float)
    a3 = np.array([-np.sqrt(3.0) * a / 2.0, -a / 2.0], dtype=float)

    b1 = a2 - a3
    b2 = a3 - a1
    b3 = a1 - a2

    k = np.array([kx, ky], dtype=float)
    avecs = (a1, a2, a3)
    bvecs = (b1, b2, b3)

    k_dot_a = np.array([np.dot(k, vec) for vec in avecs], dtype=float)
    k_dot_b = np.array([np.dot(k, vec) for vec in bvecs], dtype=float)

    d0 = 2.0 * t2 * np.cos(phi) * np.sum(np.cos(k_dot_b))
    d1 = t1 * np.sum(np.cos(k_dot_a))
    d2 = t1 * np.sum(np.sin(k_dot_a))
    d3 = m - 2.0 * t2 * np.sin(phi) * np.sum(np.sin(k_dot_b))

    return np.array(
        [
            [d0 + d3, d1 - 1j * d2],
            [d1 + 1j * d2, d0 - d3],
        ],
        dtype=complex,
    )
