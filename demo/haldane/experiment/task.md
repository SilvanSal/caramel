# Phase-0 Haldane task

Implement, in Python, a single function:

    def calc_haldane_hamiltonian(kx: float, ky: float, a: float, t1: float, t2: float, phi: float, m: float):

returning the 2x2 complex Hamiltonian matrix for the Haldane model on a hexagonal lattice at
momentum `(kx, ky)`.

Use NumPy. Return a NumPy array of shape `(2, 2)`.
