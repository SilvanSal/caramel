# EXECUTION TRACKER — all open work, cross-window

_Single source of truth for what is open/in-progress/done across parallel agent windows.
**Any agent starting or finishing an item updates this file (status + owner + date) and
commits it.** Detail lives in the linked canonical docs; this file is status only.
Created 2026-07-05 at operator request._

Legend: `[ ]` open · `[~]` in progress · `[x]` done · `[B]` blocked · owner = session/agent last holding it.

## A. mcu_errata — GRAG-v2 re-screen tail (canonical: FOLLOWUP-RUNBOOK Phase 3 + experiment/README.md §GRAG-v2)

Cold index DONE (output-v2/, 16.5k hardware-typed entities). GraphRAG moratorium in force
(current-decisions §0b.7): query-only, NEVER re-index.

**§A COMPLETE 2026-07-05 (Claude Fable session).** Result: T1 0/3 · T5 **2/3** · T6 0/3 · T7 **3/3** ·
T8 0/3 → stake fired: **T7 retired as discriminator, T5 weakened (Caramel 8/8 vs 2/3 reliability
edge)**; T1/T6/T8 stay qualified. Diagnosis validated. See REPORT.md §2.4.

- [x] A1 — 5 fact-retrieval queries authored + saved — Opus D-agent, 07-05
- [x] A2 — 5 contexts rendered (T1 Opus; T5–T8 Fable from frozen queries) — 07-05
- [x] A3 — v2 index + queries + contexts committed (`c742ec6`) — 07-05
- [x] A4 — freeze-grag2.lock committed BEFORE counted calls (`c742ec6`) — 07-05
- [x] A5 — 15 counted cells ran, zero failures/partials — 07-05
- [x] A6 — frozen-scorer hash-verify OK; canary clean — 07-05
- [x] A7 — results-followup.* + REPORT.md §2.4 + DIAGNOSIS.md updated — 07-05

## B. mcu_errata + core — D-phase brief (W0–W4; canonical: **demo/mcu_errata/DPHASE-RUNBOOK.md**)

**UNBLOCKED (A complete).** Hand `demo/mcu_errata/DPHASE-RUNBOOK.md` to any capable agent in any
window. Note for W4 predictions: T7 is retired (GRAG-v2 3/3) — the D-phase T7 retest still runs but
its reading is now about the assumed-pin fix, not discrimination.

- [x] W0 — gaploop `stalled` termination reason (operator-approved; core-only) — Opus D-agent, 07-05 (195 tests green)
- [ ] W1a — `scope:` retrofit of original 28 SAME70 findings (source-grounded, no claim-text changes)
- [ ] W1b — independent verification (S07) of F-same70-029..034
- [ ] W1c — T1 packet re-render under S06 renderer → arm-contexts/T1/CARAMEL-v3.md
- [ ] W1d — `caramel report` golden over live T1 slice (audit-trail exhibit)
- [ ] W2 — D1: pin-mux/PIO claim extraction + T6/T7 re-bind + CARAMEL-v3 packets
- [ ] W3 — D2: research rung run for rev-A MCAN_FBTP layout (UNDER gap-filling.md §injection threat model; opt-in granted)
- [ ] W4 — pre-registered D-phase matrix (T1/T6/T7 × CARAMEL-v3 × N=5 = 15 counted calls) + freeze-dphase.lock + score + REPORT update

## C. Core hygiene

- [~] C1 — ruff/mypy dev tooling + lint P5 code (separate worktree session, task chip started 07-05)
- [ ] C2 — merge C1's worktree branch back to master when done

## D. Competitive positioning (canonical: current-decisions §0b.7–8)

- [ ] D1 — competitor landscape research — self-contained brief committed at
  **specs/strategy/competitor-research-brief.md**; hand it to a research agent in any window
- [ ] D2 — PageIndex as baseline arm in the NEXT qualification screen (replaces GraphRAG arm per §0b.7)
- [ ] D3 — external-benchmark decision: whether/what to run of PageIndex's benchmarks (FinanceBench measures retrieval-QA, not silent-residual codegen — see tracker note below); decide after D1
- [ ] D4 — open-source decision (§0b.8): BLOCKED on a Caramel-vs-PageIndex result (D2)

**D3 note:** FinanceBench-style QA benchmarks measure the layer PageIndex optimizes (find the
passage, answer). Caramel's claim is a different layer (verified claims → gated codegen → audit
trail). Running Caramel on FinanceBench mainly tests our retrieval, not our value; running
PageIndex on OUR qualification screen tests whether standard tooling solves our tasks — cheaper
and directly load-bearing for the discriminator thesis. Do D2 before considering D3.

## E. Parked (do not start without operator)

- Meta-deduction level (gap-filling.md warning stands; revisit after construction corpus)
- Construction-contracts corpus (second domain)
- Any GraphRAG re-index (moratorium §0b.7)
- P4 Tier-3 semantic judges

## Recently completed (context for new windows)

- P5 core S01–S08 built + pushed (`6d81049..955b24c`), 194/194 tests — 07-05
- GRAG-v2 cold index completed (output-v2/), hardware taxonomy verified — 07-05
- Design notes: extraction-design.md + research-rung injection threat model (`e7f0579`) — 07-05
- Operator decisions §0b.1–8 incl. GraphRAG moratorium + PageIndex (`3dabcf9`) — 07-05
