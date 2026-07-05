# B-post runbook — S06 packing fix, corpus→core migration, live report exhibit

_2026-07-05. Self-contained brief for any capable agent. Precondition: D-phase (W0–W4) is DONE —
verify in `specs/EXECUTION-TRACKER.md` §B; update the tracker when starting/finishing items.
git pull first. House rules: CLAUDE.md triad reading order; step-spec + review cluster for every
core change; commit per sub-task (best-practices.md); all tests green via
`uv run python -m pytest tests/ -q` (195 at start); do NOT push (operator reviews); no GraphRAG
runs (moratorium); frozen experiment artifacts (freeze*.lock-pinned files, rendered CARAMEL*.md
packets, predicates, score.py, gold) are never edited._

## B1 — S06 worked-packing fix (core defect found by a counted experiment; highest priority)

The W4 counted retest REGRESSED T1 from 2/5 to **0/5**, root-caused to the S06-format worked
packing example anchoring the subject on the register **reset value** (`NSJW=3`) where the gold
requires the task-target value (`NSJW=0`). See `experiment/results-followup.md` §D-phase and
REPORT.md §2.5. Fix in `src/caramel/packet.py` (S06 renderer), with step-spec + tests:

- A worked packing example may ONLY be rendered from **task-target field values** (values the
  bound claims state for the task at hand). If no task-target values are known, OMIT the worked
  example entirely — render the field table alone. Reset values may appear only inside the field
  table, clearly labeled `reset`, never composed into a packed example value.
- Add a regression test reproducing the T1 case: layout claim with reset values ≠ target values →
  assert the rendered example uses targets or is absent, and reset values are never packed.
- Port the same fix to the demo renderer `demo/mcu_errata/infra/render_packet.py` (it copied the
  S06 format for W1c) and note the change in its header.

## B2 — migrate the mcu_errata corpus to the core Finding schema

Goal: `caramel validate` passes over all `demo/mcu_errata/knowledge/findings/` (first fully
core-readable real corpus). Known failures (34 findings, 21 failing): `claim_role: override` ×9 →
re-role (usually `constraint` or `generative`) + `supersedes`/`supersedes_source` edge + `scope:`;
`procedure` without `steps[]` ×11 → author steps[] from the existing claim text or re-role;
free-text `contradiction_scan` ×8 → enum {none_found,draft,confirmed} + move prose to a note field.

Discipline: **semantic-preserving reshape — claim text, cites, and excerpt hashes unchanged**;
one commit per failure class; a review pass over the full diff (this is knowledge surgery, treat
it like code); frozen packets are rendered artifacts and stay byte-identical; nothing here feeds
a counted run, so no freeze/pre-registration is needed — but record the census delta
(re-roles, edges added, steps authored) in `experiment/results-followup.md` §Census.

## B3 — FINDINGS-SPEC v0.3 decision draft: `override` as claim_role vs pure edge semantics

Using B2's migration experience as the evidence base, write a one-page recommendation into
`specs/current-decisions.md` as a new PROPOSED subsection (operator ratifies): does the core need
an `override` claim_role, or is override fully expressible as edge semantics
(`supersedes`/`supersedes_source` + `scope:` applicability)? State what the 9 migrated overrides
lost or kept under pure-edge treatment. Do not change the core enum in this phase either way.

## B4 — W1d: live `caramel report` exhibit (the audit-trail deliverable)

After B2 validates: bind/route the T1 slice through the core (`caramel route`/`packet`), then
render `caramel report` over it and commit the output as
`demo/mcu_errata/knowledge/reports/T1-report.md` — the first user-facing knowledge report over a
real corpus. It must visibly show: the FBTP gap with its resolution history (targeted re-read →
research rung NOT_FOUND → ask_expert pending), the scope blocks, the supersedes edges, and the
independent-verification records from W1b. If the report renderer cannot express any of these,
that's a finding — record it as an S08 gap, don't fake it.

## B5 — OPERATOR-GATED (skip unless explicitly authorized): T1 v4 counted retest

The ask_expert rung is CLOSED for this gap: the operator has no MCU-domain knowledge
(recorded 2026-07-05). The only remaining grounding path is a **deeper vendor-primary research
pass by an agent**: Microchip's own published device headers (CMSIS packs / ASF / MPLAB Harmony,
rev-A-era releases) are `primary_vendor`-domain sources — unlike the third-party mirrors the W3
run correctly rejected. If found there, the claim enters through the normal gate with the
mandatory caveat that vendor HAL material is **gold-adjacent** (the reference traces derive from
vendor HAL), fine for the product but flagged in the experiment writeup.
Run a T1 v4 retest only if the operator authorizes new counted calls, and state which
intervention is being tested: (a) the B1 S06 fix alone, and/or (b) a newly grounded FBTP claim.
Fresh pre-registration + freeze-t1v4.lock before any call, N=5, honest reading either way.

## Deliverable

Per-item summary; migration census; the v0.3 recommendation text; the T1 report exhibit (or its
recorded gaps); test counts before/after; deviations; tracker updated. Do not push.
