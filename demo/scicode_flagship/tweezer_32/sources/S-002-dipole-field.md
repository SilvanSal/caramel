---
id: S-002
citation: "Electric field radiated by an oscillating point dipole (near + far field) — standard electrodynamics result (Jackson, Classical Electrodynamics, 3rd ed., ch. 9; Novotny & Hecht). Faithful transcription."
integrity: green
source_format: html
extraction_confidence: high
locator_ambiguity: false
human_checked: true
human_check_reason: "Standard dipole-field expression transcribed and checked by hand."
---

# Field of an oscillating electric dipole

An oscillating electric dipole of moment p radiates an electric field. At a point separated from the
dipole by the vector R (magnitude R, unit vector n_hat = R/R), with wavenumber k = 2*pi/lambda in the
surrounding medium, the complex field amplitude for a dipole oscillating at optical frequency is

    E_dip(R) = (1/(4*pi*epsilon_0)) * { k^2 (n_hat x p) x n_hat * exp(i k R)/R
              + [3 n_hat (n_hat . p) - p] * (1/R^3 - i k/R^2) * exp(i k R) }.

For two dipoles whose moments are aligned perpendicular to the separation vector R (the case of two
traps with the same linear polarization, polarized transverse to the line joining the particles), the
component of the field of one dipole at the location of the other that is parallel to the dipole
moments is

    E_perp(R) = (p/(4*pi*epsilon_0)) * (k^2/R + i k/R^2 - 1/R^3) * exp(i k R).

The three terms are the radiative (far-field, ~1/R), intermediate (~1/R^2), and near-field
(~1/R^3) contributions.
