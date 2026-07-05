# Handoff — P5-S07 → P5-S08

_Phase P5 · 2026-07-05 · Rigor: standard_

## Delivered
Independent-verification record. `model.py` gains optional `Verification {checked_by, independent}`
+ `Finding.verification`. `GateResult` gains a non-blocking `review_notes` channel;
`verify_eligibility` emits `verification_self_checked_only` when a finding records
`independent: false` — eligibility unchanged, never blocks. `caramel gate verify` prints the note.
`demo/_protocol/VERIFY-PROMPT.md` documents the fresh-context second-agent review (claim + excerpt
only). **186/186 green** (181 + 5). Reviews PASS.

## Deferred (do NOT write demo/mcu_errata/)
- Annotating F-same70-029..034 with `verification:` blocks (and running the second-agent protocol
  live) is a demo-corpus write blocked by the concurrent agent — rides with D1/D2.

## For P5-S08 (knowledge report — `caramel report` — standard, core — FINAL core slice)
- Deterministic, user-readable **per-slice** markdown report rendered from EXISTING artifacts only
  (route result, findings, sources, gate verdicts, gap-loop state). **No LLM, no synthesis** — the
  content must come only from verified artifacts (that is the audit-trail guarantee).
- For each domain-critical unit / routed claim, show: the claim, quoted evidence (source + locator +
  reliability tier + scope/validity), flagged assumptions, gaps + how each was resolved (which rung,
  who/what answered, when — from the gap-loop state + the source's `reliability`/citation), overrides
  (supersedes/errata edges), and **every outstanding warning in plain language**:
  - weak source (S01 `check_reliability` `review_required` + the `confidence_exceeds_source_reliability`
    cap),
  - self-checked-only verification (S07 `review_notes`),
  - deduced/low-confidence content, scope-excluded/quarantined claims (S02),
  - single-uncorroborated-source flag ("this decision rests on a single uncorroborated source: <link>").
- Reuse everything already built: `load_corpus`/`load_manifest`/`route` (+ `task_scope`),
  `validate` (warnings), `verify_eligibility` (`review_notes`), `check_reliability`,
  `render_layout_lines`, the gap-loop state JSON. The report is a **renderer** over these.
- **Eval:** a golden report over a SAME70-T1-shaped **fixture** slice (use fixtures — the live T1
  slice is a demo-corpus read; keep the golden self-contained): shows F-029..034-style claims with
  cites + scope, a resolved gap with its history, and the weak-source flag when a low-tier source is
  present. Deterministic across runs (R-01 style — byte-identical).
- CLI `caramel report --slice --findings-dir [--sources-dir] [--out] [--device/--revision/--as-of]`.

## Carried advisories
- (S03) stalemate labels `budget_exhausted`. (S01) reliability cap scoped to direct sources.

## Next: P5-S08 — knowledge report (standard, core, final).
