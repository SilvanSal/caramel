# Step Spec: Slice S05

_Feature: knowledge-core · Slice: S05 · Created: 2026-06-13 · Rigor: max_

## User-visible outcome

`caramel validate <path>` recomputes each cited source's `excerpt_sha256` from the locally stored
passage in `knowledge/sources/S-<id>.md` and: passes when it matches (G-01); fails
`excerpt_hash_mismatch` when the stored hash no longer matches the passage (G-02); fails
`missing_local_evidence` when the source file or named passage block is gone but a hash is claimed
(G-13) or a non-PDF source lacks local evidence; requires the hash for HTML/arXiv sources and
treats it as optional for paywalled PDF (E-01.4) — **making zero network calls** in every case
(E-01.10). It also surfaces `review_required` **warnings** when a source declares its extraction
as low-confidence/unknown, locator-ambiguous, or a difficult format (excel/ocr/diagram) and is not
`human_checked` — without parsing any document itself.

## Eval criteria this step satisfies

Copied verbatim from `eval-spec.md`:

- **E-01.4** — `excerpt_sha256` required for HTML/arXiv source, optional for paywalled PDF | unit | `test_excerpt_hash_required_for_html_optional_for_pdf` | RF-005/Impl.10
- **E-01.10** — `excerpt_sha256` recomputed from local material; missing local evidence fails deterministically **without network access** | unit | `test_excerpt_hash_requires_local_evidence_material` | Kage; no hidden web fetch
- **G-01** — `F-ising-tc` with matching `excerpt_sha256` (HTML source) → `validate` passes the hash floor | golden | `test_g01_matching_excerpt_hash_passes` | Onsager 1944
- **G-02** — G-01 with altered `excerpt_sha256` → `validate` fails `excerpt_hash_mismatch` | golden | `test_g02_altered_excerpt_hash_mismatch` | tamper floor
- **G-13** — source passage/material removed while `excerpt_sha256` remains → surfaced as stale/missing-evidence, no network | golden | `test_g13_removed_evidence_is_missing_local_evidence` | Kage stale suppression
- **(operator) Difficult-source** — declared difficult/low-confidence/ambiguous + not human-checked → `review_required` warning | unit | `test_difficult_source_surfaces_review_required` | current-decisions §9

(`verified`-eligible truth in G-01 is the S06 gate; S05 owns the hash-floor pass/fail.)

## Rigor

`max` — trust boundary. The hash floor is the tamper/existence proof that cited evidence is real
and local; a bypass enables supply-chain attacks. **Hard rules:** zero network in the deterministic
path (assert no socket); source paths constrained within `knowledge/sources/` (path-traversal
guard via id pattern). Separate RED/GREEN commits; maximally-adversarial Code + Security review.

## Operator-fixed convention (current-decisions §9 — authoritative)

- Sources: `knowledge/sources/S-<id>.md`, resolved from `supported_by[].id`. Id validated
  `^S-[A-Za-z0-9._-]+$` (no traversal).
- Locator = bare passage id (no `§3.2` parser). Passage block:
  ```md
  <!-- passage: p1 -->
  exact excerpt text
  <!-- /passage -->
  ```
- `excerpt_sha256` = hex sha256 of normalized passage text: between delimiters, outer whitespace
  stripped, line endings → LF, UTF-8, **internal whitespace preserved**.
- Difficult-source metadata = **declarative source frontmatter + warnings only**. NO Excel/PDF/
  OCR/table parsing.

## Resolution rules (precise — this is the trust boundary)

For each `supported_by` entry `(id, locator, excerpt_sha256)`:

1. **Source file `knowledge/sources/<id>.md` absent:**
   - `excerpt_sha256` present → `missing_local_evidence` (a claimed hash with no source — G-13).
   - else → **skip** (no hash claimed, no source record; defer — keeps pre-S05 fixtures valid).
2. **Source file present** → parse its frontmatter (`Source`, incl. `source_format`) + body passages:
   - **Passage named by `locator` absent:**
     - `excerpt_sha256` present → `missing_local_evidence` (G-13).
     - elif `source_format == pdf` → ok (paywalled, optional, no local passage).
     - else → `missing_local_evidence` (HTML/arXiv must have local evidence — E-01.10).
   - **Passage present** → recompute hash of the normalized passage:
     - `excerpt_sha256` present and ≠ recomputed → `excerpt_hash_mismatch` (G-02).
     - `excerpt_sha256` present and == recomputed → ok (G-01).
     - `excerpt_sha256` absent and `source_format == pdf` → ok (optional — E-01.4).
     - `excerpt_sha256` absent and not pdf → `excerpt_hash_required` (E-01.4 HTML fail).

**Warnings (review_required):** for a present source, if (`extraction_confidence` in {low, unknown})
OR (`locator_ambiguity == ambiguous`) OR (`source_format` in {excel, ocr, diagram}) AND NOT
`human_checked` → append a `review_required: ...` **warning** (not an error; does not set ok=False).

## Sub-tasks (TDD pairs)

### T1 (RED→GREEN) — passage extraction, normalization, hashing (pure)

- [ ] **T1 RED:** `tests/test_excerpt.py`: `normalize_passage` (strip outer ws, LF newlines,
  preserve internal ws); `extract_passage(body, "p1")` returns the block text or `None`;
  `compute_excerpt_hash(text)` == known sha256 of the normalized text.
- [ ] **T1 GREEN:** `src/caramel/excerpt.py` with those three pure functions.

### T2 (RED→GREEN) — Source schema: source_format + difficult-source fields

- [ ] **T2 RED:** `tests/test_model.py` (or `test_excerpt.py`) — a `Source` parses
  `source_format`, `extraction_confidence`, `locator_ambiguity`, `human_checked`,
  `human_check_reason`; unknown enum values rejected; all optional except where noted.
- [ ] **T2 GREEN:** add `SourceFormat` (`html|arxiv|pdf|excel|ocr|diagram|other`),
  `ExtractionConfidence` (`high|medium|low|unknown`), `LocatorAmbiguity` (`none|possible|ambiguous`)
  enums and the five fields to `Source` in `model.py`.

### T3 (RED→GREEN) — hash floor: G-01/G-02/G-13/E-01.4/E-01.10

- [ ] **T3 RED:** `tests/test_excerpt.py` + fixtures under `tests/fixtures/sources/`:
  `check_excerpt_hashes(finding, sources_dir)` returns `[]` for a matching hash (G-01),
  `excerpt_hash_mismatch` for a tampered one (G-02), `missing_local_evidence` when the
  passage/source is gone but a hash remains (G-13) and for a non-PDF lacking local material,
  `excerpt_hash_required` for an HTML source with no hash and ok for a PDF source with no hash
  (E-01.4). A no-socket test (E-01.10) monkeypatches `socket.socket` to raise and asserts the
  check still works.
- [ ] **T3 GREEN:** implement `check_excerpt_hashes` per the resolution rules; id-pattern guard.

### T4 (RED→GREEN) — review_required warnings + wire into validate + CLI

- [ ] **T4 RED:** `tests/test_excerpt.py::test_difficult_source_surfaces_review_required` and a
  `tests/test_validate.py` end-to-end: `ValidationResult` carries `warnings`; a difficult source
  yields a `review_required` warning but `ok=True`; G-02 fixture validates to `ok=False` via the
  CLI pipe.
- [ ] **T4 GREEN:** add `warnings: list[str]` to `ValidationResult`; `check_source_extraction`;
  thread `sources_dir` (default `knowledge/sources`) through `validate`; print warnings in
  `cli.py`.

## Files this step will touch

- `src/caramel/excerpt.py` (new) — passage/hash + `check_excerpt_hashes` + `check_source_extraction`
- `src/caramel/model.py` (modify) — Source enums + 5 fields
- `src/caramel/validate.py` (modify) — `warnings`, `sources_dir`, wire
- `src/caramel/cli.py` (modify) — print warnings
- `tests/test_excerpt.py` (new), `tests/test_validate.py` (modify), `tests/test_model.py` (modify)
- `tests/fixtures/sources/S-onsager.md`, `S-onsager-pdf.md` (new) + G-01 finding fixture

## Scope guards (do NOT implement here)

- **No document parsing** (Excel/PDF/OCR/table). Declarative frontmatter only.
- No `§3.2` locator parser (bare passage id only).
- No `verified`-eligibility checklist gate (S06) — S05 emits the hash/warning signals it consumes.
- No Tier-2 routing (G-13's "not routable" half is P2 routing; S05 owns the `validate` half).

## Definition of done

- Named tests pass; full suite green. **No network** in the deterministic path (no-socket test green).
- `caramel validate` on a tampered-hash fixture exits non-zero with `excerpt_hash_mismatch`;
  pre-S05 fixtures (no source files, no hashes) still pass (skip rule).
- Source path resolution cannot escape `knowledge/sources/` (id pattern enforced).
- `test-run.md` + `touched-files.txt` written. Error/warning strings ASCII.
