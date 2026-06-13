# Shipped: proof that cited evidence is real and unaltered

_2026-06-13 · slice S05 · follows "one claim, one fact" (S04)_

## What you can now do

When a finding cites a source, the validator now **recomputes that source's fingerprint from the
locally stored passage** and checks it against the fingerprint recorded in the finding. Three
outcomes:

- **Match** → the cited evidence is present and unaltered (pass).
- **Mismatch** → the stored fingerprint no longer matches the local passage — the evidence was
  changed after it was cited (`excerpt_hash_mismatch`).
- **Gone** → the source file or the cited passage has been removed while the finding still claims a
  fingerprint (`missing_local_evidence`).

All of this happens **with zero network access** — it reads only local, git-versioned files. That's
the point: it's a tamper/existence proof you can trust offline, and it can't be fooled by a source
that changed on the web after the fact.

## How sources are stored

Each source is a small markdown file at `knowledge/sources/S-<id>.md`, with the exact quoted
passage wrapped in markers:

```
<!-- passage: p1 -->
the exact source text
<!-- /passage -->
```

A finding points at it by source id + passage name. HTML/preprint sources must carry a fingerprint;
paywalled PDFs (where we can't store the text) may omit it.

## Your difficult-source requirement — built in

This is also where your "hard-to-extract source needs a human check" requirement landed. A source
can now declare how it was extracted (`source_format`, `extraction_confidence`,
`locator_ambiguity`, `human_checked`). If it's a messy format (spreadsheet, scan, diagram), or the
extraction was low-confidence or ambiguous, **and** no human has checked it, the validator raises a
`review_required` flag — a warning, not a hard failure. caramel never tries to parse the Excel or
PDF itself; it just honors what the source declares and refuses to pretend shaky extraction is
clean.

## Where we are

5 of 7 P1 pieces done. Next is the last logic piece: S06 — the full "is this finding *verified*?"
gate, which combines every check so far into one mechanical checklist (no AI in the loop). All 51
tests pass.

_Full detail: `specs/knowledge-core/slices/05/handoff.md`._
