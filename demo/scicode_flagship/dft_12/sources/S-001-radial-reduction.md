---
id: S-001
citation: "Reduction of the radial Schrodinger equation to a one-dimensional second-order ODE via u(r)=r*R(r) — standard quantum-mechanics result (e.g. D. J. Griffiths, Introduction to Quantum Mechanics, ch. 4; and atomic-structure/Numerov references such as the 'Particle in a spherically symmetric potential' literature). Faithful transcription."
integrity: green
source_format: html
extraction_confidence: high
locator_ambiguity: false
human_checked: true
human_check_reason: "Standard textbook reduction transcribed and checked by hand."
---

# Reducing the radial Schrodinger equation to u''(r) = f(r) u(r)

For a particle of mass m in a central potential V(r), separating the angular part with angular
momentum quantum number l and substituting the reduced radial function u(r) = r * R(r) turns the
radial Schrodinger equation into a one-dimensional second-order ordinary differential equation for
u(r):

    u''(r) = [ l(l+1)/r^2 - (2m/hbar^2) * (E - V(r)) ] * u(r).

Hence the equation has the form u''(r) = f(r) u(r) with the coefficient function

    f(r) = l(l+1)/r^2 - (2m/hbar^2) * (E - V(r)).

The term l(l+1)/r^2 is the centrifugal (angular-momentum) barrier; E is the energy eigenvalue and
V(r) is the potential energy. The sign convention is fixed: the (E - V) combination enters with a
minus sign, so that in a classically allowed region (E > V) the coefficient f is reduced by
-(2m/hbar^2)(E - V) and the solution oscillates. This second-order form is exactly what the Numerov
method integrates.
