---
id: F-meels-denominator
type: finding
kind: evidence
claim_role: invariant
claim: "Private MEELS benchmark denominator is q^2+0.17^2."
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-06-14"
confidence: medium
supported_by:
  - id: S-private-meels
    locator: conversion
    excerpt_sha256: "c2c925eb4c5f5a2e75acad8fc02a9a13ffc0f4186fe14d9e3e45dfd7900d8c07"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found
non_vacuity_check:
  result: "A candidate dividing by q^2 without the 0.17^2 regularizer fails near q=0."
implemented_by:
  - path: demo/meels_private/experiment/score.py
    symbol: reference_loss
    relation: implements
---
This finding pins the low-momentum regularizer.
