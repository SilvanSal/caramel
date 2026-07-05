# SAME70 errata benchmark — follow-up runbook (self-contained hands-off handoff)

_2026-07-05. Execute phases in order, top to bottom; do not reorder (blindness depends on the
ordering). Written for an agent with no other context. Predecessors: `CARAMEL-RUNBOOK.md`
(completed; results in `experiment/results-caramel.md`) and the qualification phase (results
in `experiment/results.md`). The operator is away: do NOT stop to ask questions — make the
called-for decision, record it as a deviation, and continue. Honest nulls are wanted results.
When done, deliver the Report (last section)._

## Context you are allowed to know (null-informed labels)

The Caramel arm scored T5 3/3, T6 3/3, T7 3/3, T8 2/3, T1 0/3 against baselines that were
0/3 everywhere. The T1 null traced to a missing claim: the packet routed the right MCAN
errata concepts but not the exact MCAN_BTP/MCAN_FBTP bitfield layout, so the subject flagged
layout assumptions and failed. A post-hoc grep showed FBTP/BRP material HAS ~36 hits in
`extracted/` — extraction gap, not corpus gap. Everything in this paragraph is disclosed to
you deliberately; Phase 1 is therefore labelled **null-informed** (the failure mode is known;
the grader internals are not).

## Blindness rules (until Phase 4 permits)

You MUST NOT read, in Phases 0–2:

- `predicates/` (any file)
- `reference-traces/`, `reference-src/`
- `tasks/SHORTLIST.md`
- `arm-contexts/` EXCEPT the five `CARAMEL.md` files (you may read those; the RAG/GRAG
  baseline contexts stay closed until Phase 3)
- `experiment/README.md` §Predictions rationale column of the qualification section

You MAY read: `extracted/`, `tasks/T*.md`, `SUBJECT-PROMPT.md`, `knowledge/` (all of it),
`experiment/results.md`, `experiment/results-caramel.md`, both freeze locks (hashes),
`infra/subject_runner.py`, this runbook. `QUALIFICATION-RUNBOOK.md` and `CARAMEL-RUNBOOK.md`
may be read in full (their environment/discipline sections apply here too). In Phase 3 the
`arm-contexts/` GRAG files open up; in Phase 4 (scoring/report) everything opens up. Record
any accidental over-read as a deviation and continue.

## Environment (verified 2026-07-04/05)

- Renode 1.16: `C:\Program Files\Renode\bin\Renode.exe` (on PATH as `renode`).
- ARM GCC 14.2.Rel1: `C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\14.2 rel1\bin`.
- Python venv: `C:\Users\Admin\Documents\System_PM\.venv` (graphrag 3.1.0,
  sentence-transformers, rank-bm25, faiss — pinned in
  `C:\Users\Admin\Documents\System_PM\requirements-baseline-arms.txt`).
- `DEEPSEEK_API_KEY` in project `.env`. Counted subject is ALWAYS `deepseek-v4-pro`
  (`infra/subject_runner.py` hard-refuses others; never change that).
- GraphRAG indexing may use `deepseek-v4-flash` + `deepseek-chat` + the local embedding
  server (see `infra/graphrag/README.md` + `LOCAL-PATCHES.md` in Phase 3).
- Byte-pinned artifacts LF (`newline="\n"`); commit after each numbered step per
  `best-practices.md`; do not touch `demo/prose_showdown_pilot/` or anything pinned by
  `experiment/freeze.lock` / `experiment/freeze-caramel.lock` (new artifacts get a NEW lock).

---

## Phase 0 — housekeeping (no counted calls)

1. **Legitimize the CARAMEL arm in the runner.** The previous run patched
   `ALLOWED_ARMS` in memory (recorded deviation). Edit `infra/subject_runner.py` to include
   `"CARAMEL"` in its allowed arms — minimal diff, nothing else changes. Commit:
   `fix(mcu_errata): allow CARAMEL arm in subject runner`.

## Phase 1 — T1 extraction fix + schema pilot (null-informed)

Goal: close the T1 extraction gap and pilot two schema improvements the core needs anyway.

1. **Re-extract the missing layout claims.** From `extracted/` only (datasheet MCAN chapter +
   errata): author the finding(s) giving the exact MCAN_BTP and MCAN_FBTP register offsets and
   bitfield layouts (field names, bit positions, widths) and whatever timing-tuple facts the
   sources state, at the same atomicity as the existing 28. Same schema, ids continuing
   `F-same70-029+`, every claim sha256-excerpt-cited. Register-layout tables extract poorly
   as prose — read the raw table text carefully; if a bit position cannot be grounded in the
   extracted text, do NOT invent it from model knowledge (leave it out and record the gap).
2. **Schema pilot A — structured applicability (valid-time).** Every NEW or EDITED finding
   gets a `scope:` frontmatter block:
   ```yaml
   scope:
     device_family: "SAM E70/S70/V70/V71"
     silicon_revisions: ["A"]        # or ["all"] / ["B", ...] as the source states
     condition: "<free-text applicability condition, or omit>"
   ```
   Populate it from what the source says (errata items name affected revisions). Do not
   retrofit the existing 28 findings by hand; add `scope:` only where you touch a file
   anyway. Purpose: applicability must be mechanically inspectable, not buried in claim
   prose like "on affected silicon".
3. **Schema pilot B — overrides as edges.** Where a new/edited finding overrides a datasheet
   statement, add to its frontmatter:
   ```yaml
   supersedes_source:
     - id: <datasheet slice id>
       locator: p<page>
       note: "<one line: what the datasheet says that this claim corrects>"
   ```
   (Finding→source override pointer; the core's finding→finding `supersedes` edge applies
   when both statements exist as findings.)
4. **Verification pass** over every new/edited finding, same discipline as before
   (entailment re-check; demote/delete honestly — a 0-demotions result should be because
   everything held, not because the check was soft; say which in the report).
5. **Re-bind T1** (`knowledge/manifests/T1.md` — edit in place, git history is the audit
   trail): new seeds, applies/adjacent, coverage verdict + note. You are still
   predicate-blind; label the manifest `selector: build-agent, task-text-informed,
   predicate-blind, null-informed (T1 failure mode disclosed)`.
6. **Render `arm-contexts/T1/CARAMEL-v2.md`** (do NOT overwrite the frozen `CARAMEL.md`),
   same packet format: bound claims with page cites, quarantined list, coverage statement,
   cite-or-flag paragraph, no finding ids.

Commits per step. T5–T8 packets are NOT touched (Phase 2 replicates them byte-identical).

## Phase 2 — pre-register + counted runs (T1 retest + T5–T8 replication)

1. Append `## Follow-up matrix (2026-07-05)` to `experiment/README.md`:
   - Cells: `T1×CARAMEL-v2×N=5` (null-informed retest) + `{T5,T6,T7,T8}×CARAMEL×N=5`
     (independent replication of the frozen packets, byte-identical) = **25 counted calls**,
     `deepseek-v4-pro`, tools off, fresh sessions, fixed order T1,T5,T6,T7,T8.
   - Per-cell predictions (your honest numbers, committed first).
   - Pre-registered readings: (a) T1 ≥3/5 with the v2 packet ⇒ the gaalas F-047 arc
     replicated on hardware (null → missing claim identified → routed → correct);
     T1 ≤1/5 ⇒ the layout hypothesis is wrong or uptake-bound — counted either way.
     (b) T5–T8 replication: pooled with the first run, a task keeps "demonstrated" iff
     total ≥5/8 (i.e. ≥2/3 AND ≥3/5); report any regression plainly.
   - Labels: `phase-1 selector null-informed` · `T5–T8 packets byte-identical to
     freeze-caramel.lock` · builder model identity (name yourself).
2. Write `experiment/freeze-followup.lock` (sha256 over CARAMEL-v2 packet, T1 manifest, new
   findings, the four frozen packets it replicates, predicates/scorer/platform by hash).
   Commit BEFORE the first counted call.
3. Run the 25 cells once each, fixed order. Do not score yet (predicates stay closed until
   Phase 4). Store raw outputs + attestations under `experiment/followup/`.

## Phase 3 — GraphRAG repair + re-screen (baselines only; no Caramel changes)

Now (and only now) open `arm-contexts/*/GRAG.md` and `infra/graphrag/`.

1. **Diagnose.** GRAG scored 0/24 in qualification — including T3, which the BARE model
   passed 3/3, i.e. the GraphRAG context made the subject worse than no context. Read the
   saved GRAG.md contexts and the run notes; identify why (candidate causes to check:
   local-search answer quality, prompt/format of the context block, flash-tier indexing
   quality, chunking of the register-table-heavy corpus, query phrasing). Write the diagnosis
   to `infra/graphrag/DIAGNOSIS.md` with concrete evidence quotes.
2. **Repair.** Fix what the diagnosis supports (re-index with better settings and/or
   re-generate local-search contexts with a competent query per task — same query budget
   discipline as qualification: generated ONCE, saved, hashed). Keep the subject bundle shape
   identical. Pin every changed setting in the diagnosis doc. Indexing may use the flash
   tier; counted subject stays deepseek-v4-pro.
3. **Pre-register + freeze** `## GRAG-v2 re-screen` in `experiment/README.md`: 5 qualified
   tasks × GRAG-v2 × N=3 = 15 counted calls, predictions, and the honest stake, verbatim:
   **"If GRAG-v2 passes a task ≥1/3, that task's qualification weakens and the writeup must
   carry it; a competent-baseline loss is a wanted result either way."** New contexts saved
   as `arm-contexts/T<i>/GRAG2.md`, hashed into `experiment/freeze-grag2.lock`. Commit, then
   run the 15 cells. Store raw outputs under `experiment/followup/`.
4. If GraphRAG cannot be made non-degenerate after two repair attempts (e.g. tooling
   limitations documented in LOCAL-PATCHES.md), STOP the repair, write that in
   DIAGNOSIS.md with evidence, skip the re-screen, and carry "GRAG baseline could not be
   made competitive; qualification rests on plain-RAG + bare arms" into the report. Do not
   burn more than ~2 full re-index cycles.

## Phase 4 — score everything + report + writeup

Predicates and all artifacts open up now.

1. **Score** all Phase 2 + Phase 3 outputs with the FROZEN scorer/predicates (unchanged from
   qualification — verify their hashes against `experiment/freeze.lock` first; any predicate
   edit invalidates comparability and is forbidden). Canary scan (`MCU_ERRATA_CANARY_DO_NOT_ECHO_7F3A91`,
   `F-same70-`) over all outputs. Write `experiment/results-followup.md` + `.json`: counted
   tables vs predictions, T1 verdict, replication verdicts (pooled ≥5/8 rule), GRAG-v2 table
   + qualification impact, claim-usage/assumption notes, deviations.
2. **Writeup.** `demo/mcu_errata/REPORT.md` — the full two-phase-plus-follow-up arc for a
   skeptical technical reader. Must include, without spin:
   - Design: qualification gate, frozen protocol, independent gold (vendor-HAL reference
     traces), what the predicates score (config correctness, not analog behavior).
   - Results: qualification table; Caramel table incl. first-run AND replication; T1 arc
     (null → extraction gap shown in-corpus → v2 outcome); GRAG diagnosis + v2 outcome.
   - Honesty section (mandatory, one bullet each): T7 fact identity ("Use PCK1") was
     disclosed to the packet builder by the handoff — binding for T7 was not blind (RAG had
     the same fact and scored 0/3, so the uptake reading survives, but say it); T6/T7 passes
     leaned on subject-assumed pin/base values (flagged, not corpus-grounded — packets did
     not cover pin mux); builder models by phase (GPT-5.5/Codex built findings/packets for
     the first run; name yourself for this one); N per cell; verification passes were
     self-checks by the building agent, not independent; scope limit of the gold; claims
     remain unvalidated-at-scale per constitution §6.
   - Open items: pin-mux grounding, structured-scope retrofit for the original 28 findings,
     selector accuracy at scale.
3. Commit everything; final commit `test(mcu_errata): record follow-up counted results and report`.

## Report back (deliverable)

1. T1 verdict + replication table + GRAG-v2 table, each against its pre-registered reading.
2. Findings census delta (new/edited, scope blocks added, overrides-as-edges added,
   demotions with reasons).
3. GRAG diagnosis summary (or the documented could-not-repair verdict).
4. Freeze lock hashes (followup + grag2), full commit list, all deviations.
5. Confirmation: predicates untouched (hash-verified), blindness ordering followed,
   T5–T8 packets byte-identical.
6. Open problems, honestly.

STOP after the report. Do not push to any remote; the operator reviews first.
