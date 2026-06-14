# Arm B - strong prose briefing

(Give the agent task.md + the briefing below.)

## Background briefing (sanitized prose)

The Haldane model is a two-band tight-binding model on a honeycomb/hexagonal lattice. Implementations
usually build a 2x2 Hermitian Bloch Hamiltonian from nearest-neighbor hopping, complex
next-nearest-neighbor hopping, and a sublattice mass term. Equivalent-looking conventions differ by
the orientation and naming of the lattice vectors, by whether the off-diagonal term is written as a
complex exponential sum or as Pauli-matrix coefficients, and by the sign assigned to the imaginary
next-nearest-neighbor contribution.

For benchmark compatibility, do not silently switch to a favorite textbook convention. The important
task is to preserve one internally consistent convention for the honeycomb vectors, the Pauli
expansion, and the mass/complex-hopping sign. Wrong convention choices still produce a Hermitian
matrix and plausible numbers, but fail benchmark-level comparisons.
