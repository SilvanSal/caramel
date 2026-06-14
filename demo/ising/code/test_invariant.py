"""Invariant derived from F-ising-tc: Tc must equal the Onsager value."""
import math

ONSAGER_TC = 2.0 / math.log(1.0 + math.sqrt(2.0))


def check_tc(fn) -> bool:
    return abs(fn() - ONSAGER_TC) < 1e-6
