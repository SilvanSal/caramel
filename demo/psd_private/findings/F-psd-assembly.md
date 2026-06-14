---
id: F-psd-assembly
type: finding
kind: evidence
claim_role: invariant
claim: "Helios one-sided PSD: with X = rfft(x*w) (length N//2+1), PSD[k] = G * factor[k] * |X[k]|^2 / (fs * U); returned length is N//2+1."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-helios-psd
    locator: assembly
    excerpt_sha256: "6e819506cb0d88de96590af4a0b9beb75a99f7516e68d335ce6b93c9fceddf4f"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate using a two-sided FFT or returning length N fails the scorer's shape check."
implemented_by:
  - path: demo/psd_private/experiment/score.py
    symbol: reference_psd
    relation: implements
---
This finding pins the rfft basis, the per-bin assembly, and the one-sided output length.
