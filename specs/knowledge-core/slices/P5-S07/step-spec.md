# Step Spec: P5-S07 — independent verification pass

_Phase P5 · Rigor: standard · 2026-07-05_

## Outcome
A finding records **who checked its entailment and whether the check was independent of the
author** via an optional `verification: {checked_by, independent}` block. `caramel gate verify`
surfaces a **self-checked-only** finding (`independent == false`) as a **review note** — it never
blocks (constitution #3: gates stay mechanical). This closes the errata report's honesty bullet
"the verification passes were self-checks": the fact is now recorded in the schema and surfaced,
instead of being an unstated caveat.

## Schema delta
- **`Verification`**: `checked_by: str | None`, `independent: bool` (default `false`).
- **`Finding.verification: Verification | None = None`** (optional; absent ⇒ no claim of any check).

## Gate behavior
- `GateResult` gains `review_notes: list[str]` (non-blocking, distinct from `failing_items` which
  gates eligibility — the same separation citegate already uses).
- `verify_eligibility` adds `verification_self_checked_only: …` to `review_notes` when
  `finding.verification` is present with `independent == false`. `eligible` is **unchanged** — a
  self-checked finding can still be verified-eligible; the note is the honesty signal, not a gate.
- An **absent** `verification` block adds no note (no claim was made — that gap is the S08 report's
  concern), so the existing corpus stays quiet.

## Protocol
- `demo/_protocol/VERIFY-PROMPT.md` — a fresh-context second-agent review prompt: the reviewer sees
  the finding claim + the cited source excerpt **only** (not the design docs, not the author's
  reasoning) and independently judges whether the excerpt entails the claim, emitting a verdict.
  Recording `verification: {checked_by: <reviewer>, independent: true}` is the operator step that
  clears the note.

## Eval
- E-P5-07.1 `test_self_checked_only_surfaces_review_note` — `independent=false` ⇒ note; still eligible.
- E-P5-07.2 `test_independent_verification_no_note` — `independent=true` ⇒ no note.
- E-P5-07.3 `test_absent_verification_no_note` — absent ⇒ no note (existing corpus quiet).
- E-P5-07.4 `test_review_note_never_blocks` — a self-checked but otherwise-eligible finding stays
  `eligible=True`; a self-checked ineligible finding stays ineligible for its real reason.
- E-P5-07.5 `test_cli_gate_verify_prints_review_note` — the note appears on `caramel gate verify`.
- R-01: full suite green; `failing_items` semantics unchanged.

## Design — files
- `src/caramel/model.py`: `Verification`, `Finding.verification`.
- `src/caramel/gate.py`: `GateResult.review_notes`; self-check note in `verify_eligibility`.
- `src/caramel/cli.py`: `gate verify` prints review notes (exit code still keys off eligibility).
- `demo/_protocol/VERIFY-PROMPT.md`.
- `tests/test_verification.py`.

## Scope guards / deferrals
Note only — no gate weakening, no new blocking condition. **Deferred (do NOT write
demo/mcu_errata/):** annotating F-same70-029..034 with `verification:` blocks is a demo-corpus
write blocked by the concurrent agent; the protocol may be smoke-tested read-only, the live
annotation rides with D1/D2.
