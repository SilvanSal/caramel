---
id: F-thermo-first-kick
type: finding
kind: evidence
claim_role: invariant
claim: "First thermostat half-kick: xi_half = xi + 0.5*dt*(K(v) - K*)/q using the OLD velocities."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-private-thermostat
    locator: update
    excerpt_sha256: "03e9b10c4fa29c11a5508149587c81d4b0f66d4a2c17c3a256f06c9974452156"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate using a full-step (dt instead of 0.5*dt) first kick fails the scorer."
implemented_by:
  - path: demo/private_thermostat/experiment/score.py
    symbol: reference_step
    relation: implements
---
This finding pins the first half-kick.
