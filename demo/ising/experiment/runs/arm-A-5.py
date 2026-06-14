import math


def critical_temperature() -> float:
    # Onsager's exact solution for the isotropic 2D square-lattice
    # Ising model (nearest-neighbour, no external field):
    #   kT_c / J = 2 / ln(1 + sqrt(2))
    return 2.0 / math.log(1.0 + math.sqrt(2.0))
