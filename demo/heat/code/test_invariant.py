"""Invariant derived from F-heat2d-ftcs-stability."""

EXPECTED_R_2D = 0.25
TOL = 1e-12


def check_max_stable_diffusion_number_2d(fn) -> bool:
    return abs(float(fn()) - EXPECTED_R_2D) < TOL
