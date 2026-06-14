# Arm B1 - sanitized prose briefing

(Give the agent task.md + the briefing below.)

## Background briefing

Power-spectral-density estimation is convention-sensitive and is a notorious source of silent bugs:
an answer with the wrong normalization still returns an array of plausible numbers. Be careful to
distinguish a power *spectrum* from a power spectral *density*, to handle the one-sided folding of
negative frequencies correctly, to apply any default detrending, and to use the correct window-power
normalization. Match the standard reference periodogram convention rather than a generic
`|FFT|**2 / N` formula, and return the one-sided length rather than the full two-sided array.

This briefing intentionally states no specific normalization factors, detrending rule, doubling
exceptions, or output length; those must be determined from the task and shared source material.
