# Code Review — P5-S04

_Code-Reviewer · 2026-07-05 · standard_

**PASS.** Capture proposes, the gate verifies — `capture_answer` builds the claim as a `verified`
*candidate*, runs `verify_eligibility` against the just-written attestation Source, and writes
`status: verified` **only** when the gate passes, else `draft` with `failing_items` recorded
(`test_non_atomic_answer_stays_draft` confirms an ineligible invariant stays draft). The gate is
never weakened.

Provenance is real, not decorative: the answer becomes the Source's `p1` passage, the claim's
`excerpt_sha256` is the hash of that passage, and `test_...provenance_is_attestation_not_model_text`
round-trips passage→hash→claim. So the durable record is the expert's recorded words, verifiable
offline via the existing S05 excerpt floor. `expert_attestation` caps confidence at `medium` (S01)
— the golden asserts it, so an attestation is never laundered to `high`.

Determinism/offline: frontmatter is emitted via `yaml.safe_dump(sort_keys=False)`, LF-pinned;
two captures of the same answer are byte-identical (`test_capture_deterministic_and_offline`, with
a socket trap). Slug is validated against a filename-safe allow-list before any path is built.

No advisory. Procedure capture is correctly deferred to a documented manual step (not built).
