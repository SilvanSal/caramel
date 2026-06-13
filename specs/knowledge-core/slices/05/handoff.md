# Handoff — Slice S05 → S06

_Stage 09 · 2026-06-13 · feature knowledge-core, Phase P1 · Rigor: max_

## What S05 delivered

The `excerpt_sha256` tamper/existence floor — offline, byte-reproducible — plus declarative
difficult-source metadata. New module `src/caramel/excerpt.py`:

- `normalize_passage` / `extract_passage` / `compute_excerpt_hash` — passage block primitives.
- `check_excerpt_hashes(finding, sources_dir)` — recomputes each cited source's hash from
  `knowledge/sources/S-<id>.md` and returns `missing_local_evidence` / `excerpt_hash_mismatch` /
  `excerpt_hash_required` per the §9 resolution rules. **No network**; **path-traversal-guarded**
  (`^S-[A-Za-z0-9._-]+$`); case-insensitive hash compare.
- `check_source_extraction(finding, sources_dir)` — `review_required` **warnings** when a source
  declares difficult format / low extraction confidence / ambiguous locator and is not
  `human_checked`. Declarative only — **no document parsing**.

Schema (`model.py`): `Source` gains `source_format`, `extraction_confidence`, `locator_ambiguity`,
`human_checked`, `human_check_reason` (+ enums); `ConfidenceBasis.evidence_count` is now
`Field(ge=0)`. `ValidationResult` gains `warnings`; `validate(graph, sources_dir=...)` aggregates
the hash floor + warnings; the CLI prints advisory warnings. **51/51 tests pass.**

## Real vs still-stubbed (updated P1 slice map)

- **Real now:** schema+Level-1 (S01); confidence derivation (S02); entailment/status structural
  (S03); atomicity (S04); **excerpt-hash floor + difficult-source warnings (S05)**.
- **Still stub:** non-vacuity validators + full `verified`-eligibility **checklist gate** = **S06**
  (next, `max`); `gate.py` is still the hard-coded-eligible skeleton. CLI golden corpus +
  performance/no-network harness = **S07**.

## Decisions locked this slice (current-decisions §9)

Source = `knowledge/sources/S-<id>.md`; locator = bare passage id resolving to a
`<!-- passage: id -->…<!-- /passage -->` block; `excerpt_sha256` = sha256 of normalized passage
(LF, outer strip, inner preserved). Difficult-source metadata = declarative frontmatter + warnings,
**never a parser**. HTML/arXiv require the hash; paywalled PDF optional.

## Carried notes (advisory — sweep later)

1. **S06 owns the gate.** S05 emits structured signals (`missing_local_evidence`,
   `excerpt_hash_*`, atomicity `split-required`, structural codes, confidence codes, and
   `review_required` warnings). S06's `verified`-eligibility checklist must aggregate these +
   non-vacuity. Also decide here: **`draft`↔`disputed` status normalization** (S03 carry) and
   **`None`-aggregate → `medium`** (S02 carry) — both are gate/eligibility concerns.
2. **Double source load** (S05 code-review #1): `check_excerpt_hashes` and
   `check_source_extraction` each load every source file. Fold into a single load when **S07**
   measures the <2 s/1000-finding budget.
3. **CLI `--sources-dir`** flag (S05 code-review #2): add in **S07** CLI wiring; default
   `knowledge/sources` works today.
4. First-passage-wins + floor-proves-existence-not-truth + symlink-following are documented design
   boundaries (S05 security advisories) — no P1 action.
5. **Cosmetic:** CLI prints `status=StatusEnum.draft` (enum repr) — fix in S07 CLI-polish.

## Gotchas for the next Coder (S06 is `max`)

- S06 must keep the **ValidationResult vs GateResult** distinction precise (design.md risk): a
  schema/structural *error* (`ValidationResult.errors`) is not the same as a *gate-ineligible* item
  (`GateResult.failing_items`). A non-atomic or hash-mismatched finding is structurally invalid; a
  synthesis missing `derivation_entailment` is gate-ineligible but not structurally invalid.
- The non-vacuity rule (E-01.7): `claim_role: invariant|constraint` needs a `non_vacuity_check`
  result **or** a non-empty `non_vacuity_rationale`; rationale-only is allowed but must be surfaced
  `review_required` (E-01.11) and not counted as mechanical non-vacuity. The `NonVacuityCheck`
  model already exists (S01).
- The 7-item checklist (E-02.1): atomic ∧ verifiable ∧ all-support entailment ∧ basis populated ∧
  no confirmed-contradiction ∧ (synthesis⇒derivation support) ∧ confidence matches derived. Most
  sub-checks already exist as S02–S05 functions — S06 **composes** them, computed not prompted
  (E-02.3). Reuse `check_confidence`/`check_structural`/`check_atomicity`/`check_excerpt_hashes`.
- Offline/ASCII discipline unchanged.

## Files touched (SHAs)

`488c7a6`→`fa5bfb0` (primitives) · `f5b2110`→`3efe4de` (schema) · `0783b17`→`fa6f890` (hash floor)
· `975482f`→`49cd6c5` (warnings+wire) · review fix (case-insensitive compare) · docs. Full list:
`touched-files.txt`.

## Next: S06 — non-vacuity validators + full `verified`-eligibility checklist gate (rigor: max)

Implement E-01.7, E-01.11, E-02.1, E-02.3, G-05. Build `gate verify <id>` computing the 7-item
checklist by composing the existing Tier-1 checks (no prompt). Keep `GateResult.failing_items`
separate from `ValidationResult.errors`. Resolve the carried `draft`↔`disputed` and `None`-aggregate
questions here. Depends on S01–S05 (all Tier-1 checks must be real — they now are).
