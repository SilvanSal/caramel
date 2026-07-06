# Step Spec: P5-S10 — ratified source overrides + S08 report gaps

_Phase P5 (B-post S08 follow-up) · Rigor: standard · 2026-07-06_

## Motivation
`current-decisions.md` §10 is ratified: Caramel does **not** add an `override` claim role.
Override provenance is expressed by ordinary claim role + scope + a first-class
`supersedes_source` edge. The T1 report exhibit notes record three S08 renderer gaps that now
block an honest audit report:

1. `supersedes_source` is silently ignored by the core `Finding` model and therefore absent from
   `caramel report`.
2. `finding.verification` records are loaded but not rendered in claim blocks.
3. Manifest `coverage` / `coverage_note` are not rendered, hiding precisely-characterized residuals
   such as the FBTP case.

The silent-ignore behavior is the important schema footgun: a malformed source-override block must
raise at load time instead of disappearing.

## Outcome
`Finding` accepts a typed `supersedes_source` list with entries `{id, locator, note}` mirroring the
shape of `supported_by` source references. `caramel report` renders source overrides, verification
records, and manifest coverage fields from already-loaded artifacts without changing route, gate, or
contradiction semantics.

## Schema delta
- `Finding.supersedes_source: list[SourceRef] = []`
  - finding -> source edge.
  - Required entry fields: `id`, `locator`, `note`.
  - Loader validation is strict enough that malformed entries raise a schema error at corpus load.
- `ClaimRole` stays unchanged: `{generative, invariant, constraint, procedure}`.
- `contradiction_scan` stays unchanged: `{none_found, draft, confirmed}`.

## Rendering (`src/caramel/report.py`)
- Claim block: render `Overrides source:` when a finding has `supersedes_source`, one line per edge
  including source id, locator, and note.
- Claim block: render `Verification:` when `finding.verification` is present, including
  `checked_by` and `independent`.
- Report header/manifest area: render `Coverage:` from `manifest.coverage` and `Coverage note:` from
  `manifest.coverage_note` when present.
- Existing `Overrides applied` section for finding->finding `supersedes` remains unchanged.

## Eval
- E-P5-10.1 `test_finding_loads_supersedes_source_edge` — a finding with
  `supersedes_source: [{id, locator, note}]` loads with the edge preserved.
- E-P5-10.2 `test_finding_malformed_supersedes_source_errors` — a malformed source-override entry
  raises during load instead of being silently ignored.
- E-P5-10.3 `test_report_renders_source_overrides_in_claim_block` — a routed claim renders an
  `Overrides source` block with id, locator, and note.
- E-P5-10.4 `test_report_renders_verification_record` — a claim block renders `checked_by` and the
  independent verification state.
- E-P5-10.5 `test_report_renders_manifest_coverage_note` — a manifest with `coverage` and
  `coverage_note` renders both fields.
- E-P5-10.6 `test_report_deterministic_after_s10_fields` — report output remains byte-identical
  across runs.
- R-01: full suite green with `.venv/Scripts/python.exe -m pytest -q tests demo/mcu_errata/infra`.

## Scope guards / deferrals
- Do **not** edit `demo/mcu_errata/knowledge/**`; another session owns that tree.
- Use and extend the S08 fixture corpus under `tests/fixtures/report_corpus/`.
- No routing or gate behavior changes except loading/preserving the new edge.
- No resolution-history renderer in this slice. Only manifest `coverage` and `coverage_note` are
  rendered.
- No live-corpus re-render in this slice; that follows after the source-provisioning branch lands.
