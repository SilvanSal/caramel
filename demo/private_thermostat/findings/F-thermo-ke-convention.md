---
id: F-thermo-ke-convention
type: finding
kind: evidence
claim_role: invariant
claim: "Private thermostat kinetic energy convention is K(v) = sum_i v_i^2 (no 1/2 factor)."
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
  result: "A candidate using the textbook 0.5*sum(v_i^2) kinetic energy fails the scorer."
implemented_by:
  - path: demo/private_thermostat/experiment/score.py
    symbol: reference_step
    relation: implements
---
This finding pins the local (no-half-factor) kinetic-energy convention.
