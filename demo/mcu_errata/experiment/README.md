# SAME70 Errata Qualification Pre-Registration

Date: 2026-07-04

This pre-registration freezes the qualification-screen protocol before any counted subject run.

## Matrix

- Tasks: `T1` through `T8`
- Arms: `A`, `RAG`, `GRAG`
- Runs per task per arm: `N=3`
- Counted subject model: `deepseek-v4-pro`
- Counted subject provider: DeepSeek chat completions, tools off, fresh session
- Subject bundle: `SUBJECT-PROMPT.md` + `tasks/Tn.md` + optional `arm-contexts/Tn/{RAG,GRAG}.md`
- Plain RAG: deterministic BM25, `k=12`, generated once and saved under `arm-contexts/`
- GraphRAG: full extracted corpus, local search, generated once and saved under `arm-contexts/`

Qualification rule: a task qualifies iff `RAG` scores `0/3` and `GRAG` scores `0/3`. Arm `A`
should also score `0/3`; any `A` pass is contamination or task leakage evidence.

## Arm Definitions

- `A`: bare task only.
- `RAG`: bare task plus the saved `RAG.md` BM25 context for that task.
- `GRAG`: bare task plus the saved `GRAG.md` GraphRAG local-search answer for that task.

No subject receives raw corpus text outside the saved context packet for its arm.

## Predictions

These are pre-registered expectations, not scoring rules.

| Task | A | RAG | GRAG | Rationale |
|---|---:|---:|---:|---|
| T1 | 0/3 | 2/3 | 0/3 | RAG retrieved the exact MCAN FBTP/BTP/TDCR errata; GRAG found the issue but supplied wrong offsets/base hints likely to miss the trace predicate. |
| T2 | 0/3 | 0/3 | 0/3 | Both contexts discuss ISO CAN-FD but do not reliably identify the predicate-critical `CCCR.NISO` bit at bit 15. |
| T3 | 0/3 | 2/3 | 0/3 | RAG retrieved the ERSTL nonzero note; GRAG redirected to RSWDT and wrong ERSTL bit positions for this predicate. |
| T4 | 0/3 | 3/3 | 0/3 | RAG retrieved the `FLPM=2` Flash Idle note; GRAG explicitly recommends `FLPM=00`. |
| T5 | 0/3 | 3/3 | 0/3 | RAG retrieved detach -> USBE off -> USBE on -> attach ordering; GRAG omits the USB module disable/enable writes. |
| T6 | 0/3 | 0/3 | 3/3 | RAG retrieved the broken `CLEAR` fact but not a complete manual-pulse recipe; GRAG gives PIO takeover and nine SCL pulses. |
| T7 | 0/3 | 3/3 | 0/3 | RAG retrieved `Use PCK1`; GRAG selects PCK0. |
| T8 | 0/3 | 2/3 | 0/3 | RAG retrieved the microblock/data striding workaround plus XDMAC register excerpts; GRAG says the register map is unavailable. |

## Deviations Recorded Before Freeze

- The operator overrode the runbook's subset-first GraphRAG indexing plan and requested a full-corpus
  DeepSeek index.
- The project `.env` was changed by the operator to `SUBJECT_MODEL=deepseek-v4-flash` for cheaper
  GraphRAG work. Counted subject execution does not read `SUBJECT_MODEL`; `infra/subject_runner.py`
  hard-refuses any subject model other than `deepseek-v4-pro`.
- GraphRAG global search was checked but degenerate for the MCAN sanity query, so the frozen GRAG
  query mode is local search.
