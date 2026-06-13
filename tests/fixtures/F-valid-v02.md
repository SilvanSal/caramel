---
id: F-test-001
type: finding
kind: evidence
claim_role: generative
claim: "The Courant number must be <= 1 for explicit Euler time-stepping stability."
verifiable: true
status: draft
namespace: build
created_at_graph: "2026-06-13"
supported_by:
  - id: S-001
    locator: "§3.2"
---

This finding establishes the CFL stability criterion for explicit Euler integration.
A Courant number (u * dt / dx) exceeding 1 causes unbounded error amplification
in explicit finite-difference schemes.
