# Knowledge: P3-S01 — cite-or-flag

Reuse: `model.Finding.implemented_by[]` ({path, symbol, relation: ImplementedByRelation
implements/constrains/tests/assumes, honor_verdict}); `Finding.type` (NodeType.assumption);
`propagate.compute_dirty` (verified-and-not-dirty); `route.load_corpus`. `json` for the verdict file
(sort_keys + sorted lists -> deterministic, E-06.4).
- Cited = verified, non-dirty finding whose implemented_by matches (path,symbol), relation !=
  assumes. Flagged = match with relation assumes OR finding type assumption. Blocked = implementers
  exist but all dirty/non-verified.
- honor_verdict surfaced as a review note, never blocks (E-06.3, RF-021).
- Symbols only from manifest (E-06.5); never scan code. Offline; ASCII; sorted outputs.
