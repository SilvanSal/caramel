# Knowledge: Slice S05 — excerpt_sha256 local-recompute floor (+ difficult-source metadata)

_Feature: knowledge-core · Slice: S05 · Created: 2026-06-13 · Rigor: max (trust boundary)_

> Step-Researcher output. Authoritative convention: `specs/current-decisions.md §9`.

## What this slice delivers

The tamper/existence floor for cited evidence: recompute `excerpt_sha256` from the local passage
in `knowledge/sources/S-<id>.md`, offline, byte-reproducible. Plus declarative difficult-source
metadata that surfaces `review_required` **warnings** (never a parser).

## Source-file convention (current-decisions §9)

```md
---
id: S-onsager
citation: "Onsager, L. (1944). Phys. Rev. 65, 117."
integrity: green
source_format: html
extraction_confidence: high     # optional
locator_ambiguity: none         # optional
human_checked: true             # optional, default false
---

<!-- passage: p1 -->
The critical temperature of the 2D square-lattice Ising model is kT_c/J = 2/ln(1+sqrt(2)).
<!-- /passage -->
```

- `supported_by[].id` = `S-onsager` → file `knowledge/sources/S-onsager.md`.
- `supported_by[].locator` = `p1` → the `<!-- passage: p1 -->...<!-- /passage -->` block.
- `excerpt_sha256` (on the `supported_by` entry) = hex sha256 of the **normalized** passage text.

## Normalization (must be exact — it is the hash preimage)

1. Take the text strictly between `<!-- passage: p1 -->` and `<!-- /passage -->`.
2. Strip leading/trailing whitespace of the whole block.
3. Normalize line endings to `\n` (replace `\r\n` and `\r` with `\n`).
4. Encode UTF-8. **Do not** collapse or alter internal whitespace (tampering must not be maskable).
5. `hashlib.sha256(normalized.encode("utf-8")).hexdigest()`.

## Resolution rules (precise — see step-spec for the full decision table)

Per `supported_by` entry, with `excerpt_sha256` possibly `None`:

- **Source file absent:** hash present → `missing_local_evidence`; else **skip** (keeps pre-S05
  fixtures, which cite sources that have no `S-*.md` yet and carry no hash, valid).
- **Source present, passage absent:** hash present → `missing_local_evidence`; elif `pdf` → ok;
  else → `missing_local_evidence`.
- **Source present, passage present:** hash present & ≠ recompute → `excerpt_hash_mismatch`;
  hash present & == → ok; hash absent & `pdf` → ok; hash absent & non-pdf → `excerpt_hash_required`.

Required-ness: a source is hash-**optional** only when `source_format == pdf` (paywalled). All
other formats (html/arxiv/excel/ocr/diagram/other/None) are hash-**required**.

## Warnings — review_required (declarative only)

For a present source, append a `review_required:` **warning** (not an error; `ok` stays True) when
**not `human_checked`** and any of: `extraction_confidence ∈ {low, unknown}`,
`locator_ambiguity == ambiguous`, or `source_format ∈ {excel, ocr, diagram}`. caramel reads these
flags; it never inspects the underlying document.

## Critical implementation constraints (max rigor)

- **NO NETWORK.** `check_excerpt_hashes` does only local file reads (`pathlib` + `frontmatter.load`)
  and `hashlib`. No `requests`, no `urllib`, no socket. E-01.10's test monkeypatches
  `socket.socket` to raise and asserts the check still succeeds — keep the path import-clean of any
  network library.
- **Path-traversal guard.** Validate `id` against `^S-[A-Za-z0-9._-]+$` **before** building the
  path; reject (treat as `missing_local_evidence`) anything else. Build the path as
  `sources_dir / f"{id}.md"` only after the id passes. Never join a raw locator into a path.
- **Determinism.** Normalization + hashing are pure; identical inputs → identical digest
  (reproducible benchmarking precondition).
- **Backward-compat.** The "source absent + no hash → skip" rule is load-bearing: S02–S04 fixtures
  cite `S-001`/`S-onsager` with no source file and no `excerpt_sha256`; they must keep passing.
  Verify the full suite stays green after wiring.

## Existing code this builds on

- `model.py`: `Source(id, citation, doi, retrieved_at, integrity, full_text_ingested)`;
  `SupportedBy(id, locator, excerpt_sha256: str|None, entailment)`; `SourceIntegrity`. S05 adds
  the format/extraction enums + fields to `Source`.
- `validate.py`: `validate(graph)` aggregates check_confidence/structural/atomicity per node and
  returns `ValidationResult(ok, errors)`. S05 adds `warnings` and a `sources_dir` parameter
  (default `Path("knowledge/sources")`), and reads the source files (the finding graph does not
  carry sources — load them by id from `sources_dir`).
- `cli.py`: prints `result.errors`; S05 adds a warnings print block (e.g. `  ! <warning>`).
- `python-frontmatter` 1.x: `frontmatter.load(path)` → `.metadata` (dict) + `.content` (body str).
  Use `.content` to scan passage blocks. Default `SafeLoader` (S01 best-practice — no `Loader=`).

## Carried notes (status)

- `draft`↔`disputed` normalization, `None`-aggregate → `medium` → **S06** gate.
- `evidence_count ge=0`: S05 edits `model.py` — **opportunistically add `Field(ge=0)`** here since
  the schema is open (small, security-advised). Add a quick test.
- S01 `_minimal_finding`/double-import: S05 touches `test_model.py` (Source fields) — **fold in the
  double `from pydantic import` merge** while there; leave `_minimal_finding` (different concern).

## Test corpus shape

- `tests/test_excerpt.py` — pure unit (normalize/extract/hash) + `check_excerpt_hashes` over
  fixtures in `tests/fixtures/sources/` + no-socket test.
- `tests/fixtures/sources/S-onsager.md` (html, passage `p1`), a PDF-source fixture, and a G-01
  finding fixture whose `excerpt_sha256` matches the normalized passage (compute it during T3 and
  paste the digest into the fixture).
- `tests/test_validate.py` — e2e: warnings carried; G-02 fails via the full pipe.

## See also

- `specs/current-decisions.md §9` (authoritative convention)
- `specs/knowledge-core/design.md` §"Tier 1" (hash floor), §"Difficult-source / human-check boundary"
- `specs/knowledge-core/eval-spec.md` E-01.4, E-01.10, G-01, G-02, G-13
- `specs/knowledge-core/slices/04/handoff.md` (S05 gotchas)
