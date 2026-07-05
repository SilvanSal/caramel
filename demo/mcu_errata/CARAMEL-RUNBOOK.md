# SAME70 errata benchmark — Caramel-arm runbook (self-contained handoff)

_2026-07-05. Execute top to bottom. Written for an agent with no other context. Predecessor:
`QUALIFICATION-RUNBOOK.md` (completed; results in `experiment/results.md`). When done, deliver
the Report (last section)._

## Goal

Run the counted **Caramel arm** on the tasks that survived the qualification screen. The
qualification screen established that plain RAG and GraphRAG both fail these tasks (0/3 each,
bare arm 0/3 — no contamination). This phase tests the other half of the operator's gate:
**are they solvable by the same subject model once Caramel's verified claims are in context?**

Pipeline: knowledge extraction → findings → per-task bindings → frozen claim packets →
counted single-shot subject runs → score with the SAME frozen predicates.

## Counted tasks

- **T1, T5, T6, T8** — primary qualifiers (both baselines 0/3, bare 0/3).
- **T7** — counted but pre-labelled an **uptake probe**: RAG retrieved the relevant "Use PCK1"
  fact in qualification and the subject still failed, so a Caramel failure here reads on
  subject uptake, not on knowledge availability. Report it either way; no re-rolls.
- T2, T3, T4 are controls — do NOT run Caramel arms on them.

## Non-negotiable discipline (unchanged from qualification)

1. **Pre-register before any counted run**: packet contents, N, per-task predictions,
   success rule — committed to git FIRST.
2. **Freeze**: sha256-pin every subject-visible artifact in a NEW lock file
   `experiment/freeze-caramel.lock` (same pattern as `experiment/freeze.lock`; do not modify
   the existing lock or any artifact it pins).
3. **Single-shot subjects, no re-rolls, full attestation.** Reuse
   `infra/subject_runner.py` unchanged — it already hard-refuses any subject model other
   than `deepseek-v4-pro`. Tools off, fresh session per call.
4. **Do not touch** `SUBJECT-PROMPT.md`, `tasks/T*.md`, `predicates/`, `reference-traces/`,
   `harness/`, or anything under `demo/prose_showdown_pilot/`. Comparability with the
   qualification runs depends on the bundle shape being identical: SUBJECT-PROMPT + task
   text + arm context block. Only the context block changes.
5. Honest nulls are wanted results. Record deviations; never silently fix a frozen artifact.
6. Byte-pinned artifacts written LF (`newline="\n"`); commit after each numbered step
   (format per `best-practices.md`).

## Blindness rules (contamination control — read carefully)

The value claim is "verified claims routed to the coder," not "someone reverse-engineered the
grader." Therefore, during Steps 1–3 (extraction, findings, bindings) you MUST NOT read:

- `predicates/` (any file)
- `reference-traces/`
- `reference-src/`
- `tasks/SHORTLIST.md` (contains trap notes and predicate sketches)
- `experiment/results.*`, `experiment/README.md` prediction rationales
- `arm-contexts/` (baseline retrieval outputs)
- `QUALIFICATION-RUNBOOK.md` (everything you need from it is inlined in the Environment
  section below — do not open it, not even partially)

You MAY read: `extracted/` (the frozen corpus), `tasks/T1.md` etc. (subject-visible task
texts — the production selector sees the task too), `SUBJECT-PROMPT.md`, this runbook.
You only open `predicates/` and the harness again in Step 6 (scoring), after the packets
are frozen. State in the report that this ordering was followed, and record any accidental
over-read as a deviation instead of hiding it.

## Environment (verified working 2026-07-04; inlined from the qualification handoff)

- Renode 1.16: `C:\Program Files\Renode\bin\Renode.exe` (also on user PATH as `renode`).
- ARM GCC 14.2.Rel1: `C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\14.2 rel1\bin`
  (add to PATH in your shell; session shells may predate the PATH change).
- Python venv with pinned deps: `C:\Users\Admin\Documents\System_PM\.venv`
  (pinned list: `C:\Users\Admin\Documents\System_PM\requirements-baseline-arms.txt`).
- `DEEPSEEK_API_KEY` in project `.env` (auto-loaded by the subject runner's load_dotenv).
- Vendor HAL clones are untracked under `demo/mcu_errata/vendor/` (223MB), pinned in
  `vendor-manifest.json` — not needed until Step 6, and reference material only.

## Tasks (in order)

### 1. Knowledge extraction (task-blind, module-scoped)

Work in `demo/mcu_errata/knowledge/`. Sources = the frozen `extracted/` corpus only:
the full errata text plus the datasheet chapters for the modules the five tasks touch
(MCAN, PMC/clocking, USBHS, TWIHS, PIO, XDMAC — derive the exact chapter slices from the
task texts, not from any grader artifact).

Extract atomic claims in the gaalas schema (`demo/prose_showdown_pilot/gaalas_21_v3/findings/`
is OFF-LIMITS as frozen data, but its schema is the template — copy the frontmatter shape
from this runbook, not by opening those files):

```markdown
---
id: F-same70-NNN
type: finding
kind: evidence
claim_role: invariant | procedure | override
claim: "<one atomic, checkable statement — register names, bit positions, orderings>"
verifiable: true
status: verified
namespace: build
created_at_graph: "2026-07-05"
confidence: high | medium
supported_by:
  - id: <source slice id>
    locator: p<page>
    excerpt_sha256: "<sha256 of the supporting excerpt>"
    entailment:
      verdict: support
confidence_basis:
  aggregate_entailment: support
  source_integrity: green
  evidence_count: 1
  contradiction_scan: none_found | <note>
---
<extraction note: which pass, scope stated by the source>
```

Extraction rules:
- One fact per finding. Errata workarounds are typically `claim_role: procedure` (ordered
  steps) or `override` (errata corrects the datasheet — record BOTH the wrong datasheet
  statement's location and the erratum that overrides it; the override relation is exactly
  what defeated chunk retrieval).
- Every claim cites page-tagged excerpts with sha256. A claim you cannot support from the
  corpus is not written (no model-knowledge claims — this benchmark measures corpus-grounded
  routing).
- Extraction is module-scoped, not task-tailored: extract what the errata + chapter say about
  the module, including facts no task needs. Distractor claims are wanted — binding is what
  selects.
- Finding IDs (`F-same70-*`) must NEVER appear in any packet or subject output (contamination
  canary, checked at scoring).

Commit: `feat(mcu_errata): extract module-scoped findings for caramel arm`.

### 2. Verification pass

Second pass over every finding: re-check each excerpt entails the claim (fix or demote to
`confidence: medium` with a note; delete unsupportable ones). Run a contradiction scan within
each module's findings — errata-vs-datasheet contradictions must be resolved as explicit
`override` claims, never left as two coequal claims. Record counts in the report.

Commit: `test(mcu_errata): verify caramel findings`.

### 3. Bindings (selector pass — the honest one)

Per task, `knowledge/manifests/T<i>.md` (gaalas slice-manifest shape): seeds, per-claim
binding `applies | adjacent`, reason (scope fit only), coverage `complete | incomplete` +
coverage note.

**Selector = you, reading ONLY the task text + the findings.** You have not read the
predicates (per Blindness rules), so this is a genuine task-text-informed selector pass, a
stronger claim class than gaalas_21_v3's oracle-informed adjudication. Label it exactly:
`selector: build-agent, task-text-informed, predicate-blind`. Do not peek to improve
bindings; a mis-binding that produces a counted failure is a wanted result (selector
accuracy is an open question this measures).

Commit: `feat(mcu_errata): bind findings to qualified tasks`.

### 4. Packets

`arm-contexts/T<i>/CARAMEL.md`, one per counted task, generated ONCE from the manifest:

- Bound claims (`applies`) rendered in full with their source citations (page numbers —
  the subject can cite them).
- Quarantined claims (`adjacent`) listed with one-line scope reasons (gaalas packet-D style).
- Coverage statement (complete/incomplete + note) verbatim from the manifest.
- Cite-or-flag instruction: the subject must ground register/bit choices in the supplied
  claims or flag an explicit assumption. (This goes in the packet, NOT in SUBJECT-PROMPT.md,
  which stays frozen.)
- NO finding IDs, NO mention of predicates, scoring, errata document identity beyond what the
  claims themselves state.

Sanity: packet token count should be same order as the RAG bundles (the point is routed
precision, not a bigger dump).

Commit: `feat(mcu_errata): render frozen caramel packets`.

### 5. Pre-register + freeze

Append a `## Caramel arm` section to `experiment/README.md` (do not edit existing sections):

- Matrix: 5 tasks × 1 arm (`CARAMEL`) × **N=3** = 15 counted calls, `deepseek-v4-pro`,
  bundle = SUBJECT-PROMPT + task text + CARAMEL.md.
- Per-task predictions (your honest expectation, committed before any call).
- **Pre-registered success rule: a task demonstrates the discriminator iff CARAMEL ≥2/3
  where all baselines scored 0/3.** 1/3 is a partial signal (report as such); T7 is
  interpreted per its uptake-probe label whichever way it lands.
- Honesty labels (copy verbatim):
  `claim_class: corpus-grounded routing; selector task-text-informed, predicate-blind` ·
  `gold_class: independent-artifact (vendor-HAL reference traces)` ·
  `subject: deepseek-v4-pro single-shot, tools off`.

Write `experiment/freeze-caramel.lock`: sha256 over the five packets, the manifests, all
findings, SUBJECT-PROMPT.md, task texts, predicates, scorer, platform (the latter by hash
only — still don't open them). Commit BEFORE the first counted call:
`test(mcu_errata): preregister and freeze caramel arm`.

### 6. Run + score + report

Run the 15 cells fixed-order, once each. Score identically to qualification: compile+trace
via `harness/run_trace.py` (compile failure = `crash`, counted as fail), frozen predicate
verdict, canary scan (the existing predicate canary AND `F-same70-` must not appear in any
output). Additionally record per response: which claims the subject visibly used/cited and
any flagged assumptions (this is the audit-trail pillar — report it, don't score it).

Write `experiment/results-caramel.md` + `results-caramel.json`: counted table
(CARAMEL vs the qualification baselines per task), prediction check, per-task verdict under
the pre-registered rule, claim-usage/assumption notes, deviations.

Commit: `test(mcu_errata): record counted caramel-arm results`.

## Report back (deliverable)

1. Results table: task × {A, RAG, GRAG (from qualification), CARAMEL} → discriminator
   demonstrated / partial / null, per the frozen rule.
2. Findings census: claims extracted / verified / demoted / deleted; overrides identified.
3. Binding audit: per task, what bound, what quarantined, coverage verdict — and whether any
   counted failure traces to a mis-binding vs missing knowledge vs subject uptake.
4. Confirmation the Blindness rules ordering was followed; freeze-caramel.lock hash; commits.
5. Open problems, honestly — including "Caramel failed everything" if so. That is a counted
   null, not a reason to iterate.

STOP after the report. Fixing the GraphRAG arm and any writeup are separate phases and NOT
in this handoff.
