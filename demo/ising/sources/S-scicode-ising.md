---
id: S-scicode-ising
citation: "SciCode benchmark — 2D Ising / Metropolis problem background (Huang et al., 2024)."
integrity: green
source_format: arxiv
extraction_confidence: high
human_checked: true
---

<!-- passage: metropolis -->
The Metropolis acceptance rule for a proposed single-spin flip with energy change dE is: accept if
dE <= 0, otherwise accept with probability exp(-dE / (kT)). Detailed balance requires this exact
acceptance probability.
<!-- /passage -->

<!-- passage: finite-size -->
On a finite L x L lattice with periodic boundary conditions the sharp phase transition is rounded;
the apparent critical temperature drifts toward the exact value as L increases (finite-size effect).
<!-- /passage -->
