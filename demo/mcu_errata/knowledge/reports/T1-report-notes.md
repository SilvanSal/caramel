# T1 knowledge report — exhibit notes & recorded gaps (B-post B4)

_2026-07-05. Companion to `T1-report.md`, the first live `caramel report` over the migrated (B2)
mcu_errata corpus. `T1-report.md` is a reproducible rendered artifact:_

```
caramel report --slice demo/mcu_errata/knowledge/manifests/T1-core.md \
  --findings-dir demo/mcu_errata/knowledge/findings \
  --device "SAM E70/S70/V70/V71" --revision A \
  --out demo/mcu_errata/knowledge/reports/T1-report.md
```

## What the exhibit demonstrates (positive)
- **The corpus is now core-readable.** `route`/`report` load all 34 T1 findings under the core
  `Finding` schema and run to completion — the W1/W4 `ValidationError` blocker is gone (B2).
- **The gate withholds honestly.** Every claim lands in *Withheld — not routable (dirty/unverified)*
  because no local source passage resolves its `excerpt_sha256`. This is the cite-or-flag pillar
  working as designed: nothing is silently certified as verified without resolvable evidence.

## Recorded gaps (B4 asked for four things; here is what the renderer can and cannot express)

**1. Evidence-floor DATA gap (not a renderer gap) — blocks the whole per-claim exhibit.**
`knowledge/sources/` was never committed for this corpus, so `compute_dirty` cannot resolve any
excerpt hash and marks all 34 findings dirty. The renderer *does* support the per-claim block
(`_claim_block` → claim/role/confidence + `_scope_lines` + `_source_line` + `_warning_lines`,
exercised by test_report), but it only renders for routable claims — of which there are zero here.
So the **scope blocks** B4 wanted are supported by the renderer but empty in this run. Fixing this
needs the original source passage text (cannot be reconstructed to match the frozen sha256 values;
fabricating text to a hash is impossible). Out of B-post scope; flagged for the operator.

**2. `supersedes_source` NOT rendered — renderer gap (S08). Confirms B3.**
The report's *Overrides applied* section keys on `finding.supersedes` (finding→finding). F-033/034
carry a `supersedes_source:` block (finding→**source**: "errata supersedes datasheet p1462/p1468"),
which both the core `Finding` model and the report **silently ignore**. So the errata-overrides-
datasheet provenance — exactly what B4 calls the "supersedes edges" — is not expressible today. This
is the concrete motivating case for the **B3 proposed `supersedes_source` edge** (current-decisions
§10): add the edge to the schema and an *Overrides source* section to `caramel report`.

**3. `verification` records NOT rendered — renderer gap (S08).**
F-029..036 carry `verification: {checked_by: opus-d-agent, independent: true}` (the W1b independent
second-agent check). `render_report`/`_claim_block` have no section for `finding.verification`, so the
independent-verification records B4 wanted cannot appear in the report. Fix = add a verification line
to `_claim_block` (and/or a report section). Small, self-contained S08 follow-up slice.

**4. Coverage note & FBTP-gap resolution history NOT rendered — renderer gap (S08).**
`render_report` does not emit `manifest.coverage`/`coverage_note`. The precisely-characterized FBTP
residual (rev-A MCAN_FBTP internal bit-field positions unknown) lives in the T1 `coverage_note`, so it
is invisible in the report. Its *resolution history* (targeted re-read → research rung NOT_FOUND
[W3] → ask_expert pending [B5]) has no home in the report at all except a `gap-loop-state.json`,
which this manual T1 arc never produced. Fix = render coverage/coverage_note, and (larger) let the
report ingest a resolution-history record for manually-resolved gaps.

## Net
The exhibit is real and honest: it proves core-readability and correct withholding, and it surfaces
one data gap (sources) plus three concrete `caramel report` (S08) renderer gaps. None were faked. The
supersedes_source gap (2) is the strongest single piece of evidence for the B3 recommendation.
