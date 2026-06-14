---
id: F-ising-metropolis
type: finding
kind: evidence
claim_role: generative
claim: "A single-spin-flip with energy change dE is accepted if dE <= 0, otherwise with probability exp(-dE/(kT))."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-scicode-ising
    locator: metropolis
    excerpt_sha256: "3543b2084956eb3dd13fc0005fa7050edcab89410ab4b3bc09dd9810f3729084"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
---
The Metropolis acceptance rule (detailed balance).
