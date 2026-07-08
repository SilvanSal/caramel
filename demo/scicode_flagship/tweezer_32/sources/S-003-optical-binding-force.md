---
id: S-003
citation: "Optical binding force between two induced dipoles, and the trapping-field amplitude of a focused Gaussian beam — optical-binding review literature (Dholakia & Zemanek, Rev. Mod. Phys. 82, 1767 (2010); 'Optical binding between dielectric particles', Opt. Express 12, 2746 (2004)). Faithful transcription."
integrity: green
source_format: html
extraction_confidence: medium
locator_ambiguity: false
human_checked: true
human_check_reason: "Standard optical-binding force relations transcribed; the exact assembly of the full two-term force is left to synthesis."
---

# Optical binding force between two trapped dipoles

Optical binding is the light-induced interaction force between two particles: each particle is
polarized by the trapping field and by the field scattered from the other particle. The time-averaged
force on an induced dipole p in a total electric field E is the gradient force

    F = (1/2) * Re{ sum_j p_j * grad(E_j*) },

i.e. the dipole moment dotted into the gradient of the (complex-conjugated) driving field, real part,
time-averaged. For two identical dipoles the optical binding force along the separation R is obtained
by taking p = alpha * E_trap for each particle and letting each dipole sit in the field E_dip(R)
radiated by the other; the binding force is the gradient of that mutual interaction along R.

The trapping field amplitude is set by the beam. For a focused Gaussian trap of power P and beam waist
w, the peak intensity on axis is

    I_0 = 2 * P / (pi * w^2),

and the field amplitude E_trap follows from the intensity via I_0 = (1/2) * c * epsilon_0 * |E_trap|^2,
so that

    |E_trap|^2 = 4 * P / (pi * w^2 * c * epsilon_0).

The polarization direction phi sets the orientation of the induced dipoles relative to the separation
vector, which selects the transverse (perpendicular) component of the inter-particle field.
