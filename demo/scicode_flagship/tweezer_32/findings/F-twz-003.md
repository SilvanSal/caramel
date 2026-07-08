---
id: F-twz-003
type: finding
kind: evidence
claim_role: generative
claim: "The complex electric field amplitude `E_dip(R)` radiated by an oscillating point electric dipole of moment `p` with wavenumber `k` in the surrounding medium, at a point given by position vector `R` with magnitude `R` and unit vector `n_hat = R/R`, is `E_dip(R) = (1/(4*pi*epsilon_0)) * { k^2 (n_hat x p) x n_hat * exp(i k R)/R + [3 n_hat (n_hat . p) - p] * (1/R^3 - i k/R^2) * exp(i k R) }`."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-07"
confidence: high
supported_by:
  - id: S-002
    locator: p1
    excerpt_sha256: "644daa4b1f0fda01521873c817cc49a298ef74c85ba23cfc7cc0416d2d4088fb"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "Flagship: excerpt-hash floor + structural validation; no per-claim ablation authored."
---
Extracted task-blind from S-002 by the frozen EXTRACT-PROMPT pass.

Scope stated by the source: the electric field radiated by an oscillating point electric dipole
