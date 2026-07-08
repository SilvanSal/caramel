---
id: S-002
citation: "Atomic units and the hydrogenic Coulomb potential in the radial Schrodinger equation — standard atomic-structure convention (e.g. dftatom / atomic-structure solver literature; LibreTexts 'Radial Schrodinger equation in atomic units'). Faithful transcription."
integrity: green
source_format: html
extraction_confidence: high
locator_ambiguity: false
human_checked: true
human_check_reason: "Standard atomic-units convention transcribed and checked by hand."
---

# Atomic units and the Coulomb potential

Atomic-structure calculations are conventionally written in Hartree atomic units, in which the
reduced Planck constant, the electron mass, the elementary charge, and 4*pi*epsilon_0 are all set to
one: hbar = m = e = 4*pi*epsilon_0 = 1. In these units the factor 2m/hbar^2 that multiplies the
energy term becomes simply 2.

For a hydrogen-like atom of nuclear charge Z the potential energy is the attractive Coulomb
potential

    V(r) = - Z * e^2 / (4*pi*epsilon_0 * r),

which in atomic units reduces to V(r) = -Z/r. Substituting this into the reduced radial equation and
using atomic units, the coefficient function becomes

    f(r) = l(l+1)/r^2 - 2 * (E - V(r)) = l(l+1)/r^2 - 2*E - 2*Z/r,

because -2*(E - (-Z/r)) = -2*E - 2*Z/r. For the hydrogen atom Z = 1, so V(r) = -1/r and the last
term is -2/r.
