# Handoff — Slice S04 → S05

_Stage 09 · 2026-06-13 · feature knowledge-core, Phase P1 · Rigor: standard_

## What S04 delivered

`caramel validate <path>` now flags non-atomic claims. New module `src/caramel/atomicity.py`:

- `is_atomic(claim) -> bool` — `False` iff the claim joins two **operator-bearing** predicates
  with a bare top-level coordinating conjunction (` and ` / `;`). Pure regex on the claim string.
- `check_atomicity(finding) -> list[str]` — emits `split-required` (status-independent) when the
  claim is non-atomic.

Wired into `validate()` alongside `check_confidence` (S02) and `check_structural` (S03).
**33/33 tests pass.** CLI flags G-03 (`F-ising-bad-atom`) end-to-end with `split-required`.

## Real vs still-stubbed (updated P1 slice map)

- **Real now:** schema + Level-1 (S01); confidence derivation (S02); entailment/status structural
  (S03); **atomicity / `split-required` (S04)**.
- **Still stub / not implemented:**
  - `excerpt_sha256` local-recompute floor = **S05** (next, `max`) — trust boundary; **also owns
    the deferred difficult-source extraction metadata** (see re-plan note).
  - Non-vacuity + full `verified`-eligibility checklist gate = **S06** (`max`); `gate.py` still the
    hard-coded-eligible stub.
  - CLI golden corpus + performance/no-network assertions = **S07**.

## ⚠ Slice-plan re-plan note — STILL OPEN, action before S05 starts

The operator's "Difficult-source / human-check boundary" (requirements/design, commit `831390f`)
adds a US-01 acceptance criterion (extraction-difficult / low-confidence / locator-ambiguous
source → surface `review_required` / human-check-required) plus optional source-extraction
metadata fields. **Deferred from S03 per operator instruction; S04 also does not touch it.** S05 is
the source-handling slice (excerpt hash floor) and is the natural home. **Before S05 is researched,
the Slice-Planner should fold this requirement into S05's scope (or insert a dedicated slice)** —
the current S01–S07 plan does not cover it. The operator's `TODO.md` (untracked) reaffirms: *"Finish
P1 ... without expanding scope into difficult-source extraction metadata"* and lists a difficult-
source escalation example in the demo corpus, so the requirement is real and wanted, just sequenced.

## Carried notes (advisory — sweep later, not blocking)

1. **Prose conjunctions escape the atomicity heuristic** (S04 code-review #1): a claim like "the
   temperature is 2.269 and the exponent is 1/8" (no relational symbols) is not flagged. Intentional
   — Tier-1 stays conservative; prose conjunctions go to the **Tier-3 atomicity judge (P4)**.
2. **`draft`↔`disputed` status normalization** (S03 carry) and **`None`-aggregate → `medium`** (S02
   carry) → **S06** gate / status management.
3. **`evidence_count ge=0`** schema constraint (S02 security advisory) → fold in when the schema is
   next edited (S05/S06).
4. **S01 `_minimal_finding` fragility / double pydantic import** → still open; address when
   `test_model.py` is next edited (S04 created a new test module, did not touch it).
5. **Cosmetic**: CLI prints `status=StatusEnum.draft` (enum repr) — fix in S07 CLI-polish.

## Gotchas for the next Coder (S05 is `max` — trust boundary)

- S05 is the highest-rigor slice: the `excerpt_sha256` recompute floor is the tamper/existence
  proof. **No network fetch** during validation (design.md: "validator must not fetch the web").
  The "no socket" assertion is part of S05's eval (E-01.10). Keep the deterministic checks pure as
  S02–S04 did.
- `implemented_by.path` / source locator must be **constrained within the project root** (path-
  traversal guard, eval-spec security check). This is the first slice with real filesystem reads —
  treat the locator/excerpt path as untrusted input.
- Source body/locator convention (how a locator like `§3.2, Table 2` maps to a stored passage) may
  be **underspecified** — slice-plan flags this as S05's top risk. Confirm the S-*.md passage
  storage format before implementing; if undefined, surface to the operator (do not invent silently).
- `use_enum_values=False`; ASCII error strings; the `Source` model (`id`, `citation`, `integrity`,
  `full_text_ingested`, …) already exists from S01.

## Files touched (SHAs)

`72c73c7` test (RED) · `58ec4b6` feat (GREEN, heuristic) · `a8e92ad` test (RED, e2e) · `11d73ee`
feat (GREEN, wire) · docs commits. Full list: `touched-files.txt`.

## Next: S05 — `excerpt_sha256` local-recompute floor (rigor: max)

Recompute `excerpt_sha256` from locally stored source material under the finding's `locator`;
fail `missing_local_evidence` when absent, `excerpt_hash_mismatch` when it doesn't match; optional
for paywalled PDF; **zero network calls** in all cases (assert no socket). Constrain source paths
within the project root (path-traversal). Depends on S01 (typed source fields) and S03 (HTML vs PDF
source-type distinction for the optional/required split). **Fold in the deferred difficult-source
extraction metadata here** (or split it out) per the re-plan note above — confirm scope with the
Slice-Planner first.
