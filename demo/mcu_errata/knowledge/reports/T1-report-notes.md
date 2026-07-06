# T1 knowledge report — exhibit notes & recorded gaps (B-post B4; refreshed B-src 2026-07-06)

_2026-07-05, refreshed 2026-07-06 after B-src. Companion to `T1-report.md`, the live `caramel
report` over the migrated (B2) + source-provisioned (B-src) mcu_errata corpus. `T1-report.md` is a
reproducible rendered artifact:_

```
caramel report --slice demo/mcu_errata/knowledge/manifests/T1-core.md \
  --findings-dir demo/mcu_errata/knowledge/findings \
  --sources-dir demo/mcu_errata/knowledge/sources \
  --device "SAM E70/S70/V70/V71" --revision A \
  --out demo/mcu_errata/knowledge/reports/T1-report.md
```

**`--sources-dir` added (B-src).** The original B4 command omitted it, so it defaulted to a
nonexistent `knowledge/sources` (relative to repo root) — that default is exactly why gap 1 below
existed (every finding read as dirty). With the B-src source files committed, this command now
resolves evidence and renders bound claims.

## What the exhibit demonstrates (positive)
- **The corpus is now core-readable.** `route`/`report` load all 34 T1 findings under the core
  `Finding` schema and run to completion — the W1/W4 `ValidationError` blocker is gone (B2).
- **Bound claims now render with evidence (B-src).** The report renders **11 bound claims**
  (generative F-001/003/004/006/007/032; invariant/constraint F-002/005/028/033/034), each with a
  resolvable `S-DS…@pXX — tier primary_vendor — hash present` evidence line. 17 findings are
  quarantined *Adjacent*, 3 (F-029/030/031, rev-B layout) are *Excluded by task scope* for the
  rev-A task, and 3 are honestly *Withheld* (see gap 1). This is the cite-or-flag pillar working:
  nothing is certified without resolvable evidence, and now the evidence resolves.

## Recorded gaps (B4 asked for four things; here is what the renderer can and cannot express)

**1. Evidence-floor DATA gap — CLOSED (B-src, 2026-07-06).**
`knowledge/sources/` is now committed: two document Source files (`S-DS60001527.md` datasheet,
`S-DS80000767J.md` errata) holding 24 S05 passage blocks copied verbatim from `extracted/`. All 41
`supported_by` cites were migrated to the two source ids and rehashed over the authored passages
(the frozen sha256 values were not preimages of `extracted/` spans and were replaced — sanctioned;
census `experiment/B-src-census.md` §4–5). Evidence-floor dirty findings dropped **36/36 → 3/36**,
so `compute_dirty` now clears the routable claims and the per-claim block renders with real evidence
+ scope + `hash present`. The **scope blocks** B4 wanted are now populated (11 bound claims).
Evidence-floor dirty is **0/36** and the report has **no Withheld section**.

_Locator errors found and corrected (operator-approved, 2026-07-06):_ F-015, F-016, F-021 originally
cited a datasheet page that did not contain the claim's evidence. With operator approval the three
locators were corrected to the pages that state the claim — F-015→**p326** (§32.5.2), F-016→**p327**
(§32.5.4), F-021→**p21-p23** (Signal Description List) — passages authored there and rehashed. All
three are `adjacent` in T1, so they moved from *Withheld* to *Adjacent* without changing the
bound-claim exhibit. See census §1.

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

## Renderer gaps 2–4 — re-confirmed and now TESTABLE (B-src, 2026-07-06)
With the corpus source-provisioned, the report renders real bound claims, so the three S08 renderer
gaps below are no longer latent — they can be verified against this live exhibit. Re-checked the
freshly rendered `T1-report.md`: **all three still reproduce.**
- **Gap 2 (`supersedes_source` not rendered).** F-033/034's finding→source override block is absent
  from the report (no *Overrides source* section). current-decisions **§10 is now RATIFIED
  (2026-07-06)**: `supersedes_source` becomes a first-class rendered edge — schema + report
  rendering + tests — as candidate slice **P5-S10**, which B-src explicitly unblocks (the p1462 /
  p1468 target passages now exist, so once schematized the edge is resolvable; census §6).
- **Gap 3 (`verification` records not rendered).** F-029..034 carry
  `verification: {checked_by: opus-d-agent, independent: true}`; the report shows no verification
  line. (The only "independent" string in the report is "revision-independent" inside a claim's
  scope text — not a rendered record.) Small S08 follow-up; folds into the P5-S10 renderer work.
- **Gap 4 (coverage / coverage_note not rendered).** The manifest's `coverage: incomplete` +
  FBTP-residual `coverage_note` are printed by `caramel route` but not emitted by `caramel report`.
  Also P5-S10 renderer scope.

## Net
The exhibit is real and honest: core-readable, **now with 11 bound claims resolving to
primary-vendor evidence** (data gap 1 CLOSED by B-src), correct quarantining of adjacent +
scope-excluded findings, and honest withholding of 3 locator-error findings. The three S08 renderer
gaps (supersedes_source, verification, coverage_note) still reproduce and are now testable against a
live claim-bearing report — the candidate **P5-S10** slice. Nothing was faked.

## Addendum 2026-07-06 (post P5-S10 + T1 v5, Fable review pass): gaps 2–4 CLOSED

Re-rendered with the P5-S10 renderer over the post-retest corpus (same command as above; the
manifest is now the F-037-inclusive version). All three renderer gaps are CLOSED in the live report:
- **Gap 2 (`supersedes_source`)**: F-033/034/037 render *Overrides source* blocks. The F-033/034
  edges were migrated in this pass from the pre-B-src cite-ids (`ds-mcan-dbtp`/`ds-mcan-nbtp`) to
  `S-DS60001527`, so they resolve to authored passages (p1462/p1468) — the B-src census §6 handoff.
- **Gap 3 (verification)**: per-claim *Verification* lines render, including F-037's honest
  `independent=false` (gold-adjacent, self-checked) vs the W1b `independent=true` records.
- **Gap 4 (coverage)**: *Manifest coverage* renders `incomplete` + the updated coverage_note (FBTP
  positions grounded via F-037; the concrete 40 MHz data-phase VALUES remain implementer-supplied).
Also fixed in this pass: the T1-v5 source `S-SAME70-DFP-3.0.10.md` declared `locator_ambiguity:
unambiguous` (not in the enum) — the raw-dict validators tolerated it but the CLI's typed `Source`
load crashed `caramel report`; corrected to `none`.
