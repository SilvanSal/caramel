# Step Spec: P5-S08 — knowledge report (`caramel report`)

_Phase P5 · Rigor: standard (rendering); content must come only from verified artifacts · 2026-07-05_

## Outcome
`caramel report` renders a deterministic, user-readable **per-slice** markdown report from EXISTING
artifacts only — route result, findings, sources, gate verdicts, gap-loop state. **No LLM, no
synthesis:** every line is transcribed or mechanically derived from a verified artifact. This is
the audit-trail pillar (`current-decisions §0b.4`) made concrete — today only machine artifacts
(packets, verdict files) exist.

For each domain-critical / routed claim the report shows: the claim (role, id, confidence); quoted
evidence (source, locator, **reliability tier**, excerpt-hash presence); scope/validity; the
register layout table when present; and **every outstanding warning in plain language** — weak /
single-uncorroborated source (S01), confidence-cap breach, self-checked-only verification (S07),
non-vacuity-rationale-only, difficult-source review. Plus: adjacent (binding-quarantined) claims,
task-scope-excluded claims (S02), withheld/not-routable claims, overrides (`supersedes`), and — when
a gap-loop-state file is supplied — the gap loop's termination and any unresolved gaps.

## Eval
- E-P5-08.1 `test_report_lists_claims_with_cites_scope_and_tier` — each routed claim shows its
  evidence source + locator + reliability tier + scope.
- E-P5-08.2 `test_report_surfaces_weak_source_flag` — a claim on a single uncorroborated/community
  source shows the plain-language weak-source warning.
- E-P5-08.3 `test_report_shows_self_checked_verification_warning` — a self-checked finding's note
  appears.
- E-P5-08.4 `test_report_shows_overrides_and_scope_excluded` — a `supersedes` edge and a
  task-scope-excluded claim are reported with reasons.
- E-P5-08.5 `test_report_shows_gap_resolution_from_loop_state` — termination + unresolved gaps from
  a supplied gap-loop-state dict.
- E-P5-08.6 `test_report_deterministic` — byte-identical across runs (R-01 style).
- E-P5-08.7 `test_cli_report_round_trip`.

## Design — files
- `src/caramel/report.py` (new): `render_report(corpus, sources, manifest, result, sources_dir, *,
  gap_state=None, title=None) -> str`; pure over loaded artifacts, deterministic (sorted, no
  wall-clock). Reuses `render_layout_lines`, `check_reliability`, `verify_eligibility`, `validate`
  (warnings). CLI wrapper `build_slice_report(...)` loads corpus/sources/manifest and routes.
- `src/caramel/cli.py`: `caramel report --slice --findings-dir [--sources-dir] [--out]
  [--gap-state] [--device/--revision/--as-of]`.
- `tests/test_report.py` + fixtures under `tests/fixtures/report_corpus/`.

## Scope guards / deferrals
Content is transcription only — no new facts, no inference (the audit guarantee). No routing/gate
change. **Deferred (do NOT write demo/mcu_errata/):** the golden over the *live* SAME70 T1 slice is
a demo-corpus read; the S08 golden uses a self-contained T1-shaped **fixture** slice instead. The
live-slice report rides with D2.
