# Step Spec: P5-S04 — ask_expert capture path

_Phase P5 · Rigor: standard · 2026-07-05_

## Outcome
The ask_expert queue entry from S03 is answered **once** and captured as durable, routable
knowledge — never as bare model text. `caramel gaps answer` takes the expert's answer and writes
two git-versioned files:

1. **A Source** `S-expert-<slug>.md`, `reliability.tier: expert_attestation`, `human_checked: true`,
   `citation: "Expert attestation by <who>, <when>"`. The answer text is the source's `p1` passage
   (the recorded words the claim rests on).
2. **A draft claim** `F-<slug>.md` (`kind: evidence`, default `claim_role: generative`) citing that
   Source with the passage's real `excerpt_sha256` and `entailment: support`, `confidence: medium`,
   a populated `confidence_basis`.

**The gate verifies, capture proposes.** `capture_answer` runs `verify_eligibility` on the
candidate claim; it writes `status: verified` **iff** the gate passes, else `status: draft` with the
failing items reported. It never weakens the gate to force a pass. On the next `caramel gaps run`
(after the operator re-adjudicates the manifest to bind the new claim), the verified claim routes.
`expert_attestation` caps its confidence at `medium` (S01) — an attestation is not primary
documentation — and that flag rides through packet, verdict, and report.

Offline and deterministic: writing files from a supplied answer string is not an LLM call.

## Eval
- E-P5-04.1 `test_capture_writes_attestation_source_and_claim` — both files written; source tier is
  `expert_attestation`; claim cites it with a matching excerpt hash.
- E-P5-04.2 `test_captured_claim_is_gate_eligible_and_validates` — passes `verify_eligibility` +
  Tier-1 `validate`; stored `verified`.
- E-P5-04.3 `test_captured_claim_provenance_is_attestation_not_model_text` — the claim's evidence
  resolves to the expert source's recorded passage (hash matches the answer), not free text.
- E-P5-04.4 `test_answered_gap_routes_on_rerun` — golden: capture + re-adjudicated manifest ⇒ the
  claim routes and `caramel gaps run` reaches fixpoint.
- E-P5-04.5 `test_non_atomic_answer_stays_draft` — a claim the gate rejects is written `draft`, not
  laundered to `verified`.
- E-P5-04.6 `test_capture_deterministic_and_offline` — byte-identical files across runs; no socket.

## Design — files
- `src/caramel/askexpert.py` (new): `build_attestation_source`, `build_answer_claim`,
  `capture_answer(...) -> CaptureResult(source_path, claim_path, status, failing_items)`. Pure
  builders + an edge writer; gate via `verify_eligibility`. Slug is validated to a safe id
  component (reuse the `S-…`/filename allow-list discipline).
- `src/caramel/cli.py`: `caramel gaps answer --answer --by --at --slug [--claim] [--question]
  [--role] [--findings-dir] [--sources-dir]`.
- `tests/test_askexpert.py`.

## Scope guards
Captures a **declarative** claim (generative default; invariant/constraint accept a
`--rationale` for non-vacuity). Procedure capture (ordered steps, F-ga21-047 template) is a
documented manual protocol step, not a steps-parser — YAGNI, keep S04 to one command. No new
infrastructure beyond S01's schema + S03's queue. No gate weakening.
