"""Ising critical temperature — implements finding F-ising-tc."""
import math


def critical_temperature() -> float:
    # WRONG (the silent residual): 2.0 is plausible-looking but not the Onsager value.
    return 2.0


def critical_temperature_fixed() -> float:
    # Correct: Onsager 2/ln(1+sqrt(2)) ~ 2.2692.
    return 2.0 / math.log(1.0 + math.sqrt(2.0))
