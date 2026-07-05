# EXECUTION TRACKER — all open work, cross-window

_Single source of truth for what is open/in-progress/done across parallel agent windows.
**Any agent starting or finishing an item updates this file (status + owner + date) and
commits it.** Detail lives in the linked canonical docs; this file is status only.
Created 2026-07-05 at operator request._

Legend: `[ ]` open · `[~]` in progress · `[x]` done · `[B]` blocked · owner = session/agent last holding it.

## A. mcu_errata — GRAG-v2 re-screen tail (canonical: FOLLOWUP-RUNBOOK Phase 3 + experiment/README.md §GRAG-v2)

Cold index DONE (output-v2/, 16.5k hardware-typed entities). GraphRAG moratorium in force
(current-decisions §0b.7): query-only, NEVER re-index.

- [x] A1 — 5 fact-retrieval queries authored + saved (`infra/graphrag/queries-v2/`) — Opus D-agent, 07-05
- [~] A2 — render 5 contexts `arm-contexts/T<i>/GRAG2.md` (T1 done; T5–T8 pending) — Claude Fable session, 07-05
- [ ] A3 — commit v2 index artifacts + queries + contexts
- [ ] A4 — `experiment/freeze-grag2.lock` committed BEFORE counted calls
- [ ] A5 — 15 counted cells (T1,T5,T6,T7,T8 × GRAG2 × N=3, subject_runner, deepseek-v4-pro)
- [ ] A6 — score with frozen predicates (hash-verify vs freeze.lock first) + canary scan
- [ ] A7 — update results-followup.* + REPORT.md §2.4 (honest stake verbatim) + DIAGNOSIS.md outcome

## B. mcu_errata + core — D-phase brief (W0–W4; canonical: the D-phase prompt + slice-plan-P5.md §Demo work items)

Blocked until A is done (same corpus area). Full brief was issued to the Opus D-agent
(session-limited out; re-issue to any capable agent).

- [ ] W0 — gaploop `stalled` termination reason (operator-approved; core-only, could run any time)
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

- [ ] D1 — competitor landscape research (PageIndex-class structure-aware RAG, verified-claim/KB-codegen tools; GitHub + literature; output: specs/strategy/competitor-landscape.md with per-tool "retrieval vs verification" verdict) — research-agent prompt available from the Fable session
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
