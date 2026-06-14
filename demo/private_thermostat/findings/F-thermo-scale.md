---
id: F-thermo-scale
type: finding
kind: evidence
claim_role: invariant
claim: "Velocities are scaled by exp(-dt*xi_half) using the half-updated thermostat variable, not the old xi."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-private-thermostat
    locator: return
    excerpt_sha256: "d90f81106024d38d28b9bbb7fe615a8a18608c8679a38157615b71f85360795a"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate scaling by exp(-dt*xi) (old xi) instead of xi_half fails the scorer."
implemented_by:
  - path: demo/private_thermostat/experiment/score.py
    symbol: reference_step
    relation: implements
---
This finding pins the velocity scaling factor.
