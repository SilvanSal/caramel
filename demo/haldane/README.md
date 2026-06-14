# Phase-0 demo - Haldane Hamiltonian convention

This is the first candidate that passed the vanilla-first gate: GPT-5.5 high produced plausible
code that ran, but all five vanilla repeats used the wrong Hamiltonian convention under the local
SciCode scorer.

## Trap

The task asks for `calc_haldane_hamiltonian(...)`. A generic model tends to use a familiar Haldane
form with inverted nearest-neighbor vectors and exponential off-diagonal terms. That code is
Hermitian and plausible, but it does not match the SciCode convention used by the benchmark.

## Protocol

1. Vanilla pilot: run task only.
2. If it fails, run five vanilla repeats.
3. Run a one-shot Arm B with prose background.
4. If Arm B solves immediately, stop: this is a prose-sufficient trap, not a decisive atomic-over-prose test.
5. Run Arm C only if Arm B misses or is ambiguous.

## Current Status

- Vanilla pilot: failed.
- Vanilla repeats: 0/5 correct, all silent wrong convention.
- Arm B formula-prose: contaminated ceiling hit, retained only as an audit artifact.
- Arm B sanitized prose: 0/5 correct.
- Arm C generated atomic packet: 5/5 correct.

This is currently the strongest MVP experiment result: atomic routed findings beat sanitized prose
on a silent Haldane Hamiltonian convention error.
