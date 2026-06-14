"""Reference functions for the heat-equation FTCS stability trap."""


def max_stable_diffusion_number_2d() -> float:
    """Return the sharp 2D square-grid explicit-FTCS diffusion-number limit."""
    return 0.25


def wrong_1d_heat_default() -> float:
    """Common silent error: reusing the 1D heat-equation limit in 2D."""
    return 0.5


def wrong_advection_cfl_default() -> float:
    """Common silent error: using the advection CFL default for a diffusion equation."""
    return 1.0
