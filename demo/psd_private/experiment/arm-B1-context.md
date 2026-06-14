# Arm B1 - sanitized prose briefing (pre-registered, never re-tuned)

(Give the agent task.md + the briefing below.)

## Background briefing (sanitized prose)

Estimating a power spectral density is notoriously convention-sensitive. The same windowed transform
can yield materially different magnitudes depending on how the window is normalized, whether and how a
one-sided spectrum doubles its bins, whether the result is a density or a spectrum, and whether any
instrument-specific calibration is applied. A wrong choice still produces an array of the right shape
with plausible-looking numbers, so it passes shape and smoke tests while being silently off.

Do not assume a generic library default. Preserve whatever the benchmark specifies for the window and
its normalization, the one-sided bin handling, the density scaling, and any calibration, rather than
substituting a more familiar convention.
