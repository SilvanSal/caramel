# Uptake runbook — packet-delivery experiment (tracker §D5, first counted test)

_2026-07-05. Self-contained brief for any capable agent. Design background:
`specs/knowledge-core/packet-delivery.md` (evidence that format matters; experiment axes).
This tests DELIVERY ONLY — the bound claims are frozen; no new knowledge, no re-binding.
Cost: ~20 counted single-shot calls (≈ cents; the expensive thing in this project was GraphRAG
indexing, not subject calls). Precondition: B-post merged to master (done, `8620b37`). git pull;
read specs/EXECUTION-TRACKER.md first; update it when starting/finishing._

## Question

Does packet **rendering/delivery** move counted correctness when claim content is held fixed?
Motivating result: the D-phase S06-format worked example REGRESSED T1 to 0/5 by anchoring on a
reset value (fixed in B1, `src/caramel/layout.py`, never counted-tested since).

## Protocol rules (unchanged house discipline)

Counted calls ONLY via `infra/subject_runner.py` (deepseek-v4-pro enforced). Pre-register
predictions + `freeze-uptake.lock` BEFORE any counted call. Predicates/score.py/harness are
FROZEN — hash-verify vs `experiment/freeze.lock` before scoring. Canary scan over all outputs.
Never overwrite frozen packets — new arm files. Contexts/packets rendered ONCE by committed
scripts (no hand-tuning after seeing outputs). Honest nulls wanted. Commit per step; do NOT push.

## Design — 2 arms × 2 tasks × N=5 = 20 counted calls

**Content held fixed:** the already-bound claims behind the frozen CARAMEL-v3 packets
(T1: F-029..034 set; T6: incl. F-035 pin-mux). Manifests untouched. All arm packets are produced
by `infra/render_packet.py` (extended mechanically — the "builder" is the committed script, which
controls the builder-heterogeneity confound; see packet-delivery.md).

**Arm V4 — B1-fixed rendering.** Re-render T1 + T6 packets with the fixed renderer (task-target
worked packing or none; reset values only labeled in tables) → `arm-contexts/T<i>/CARAMEL-v4.md`.
This is the B5(a) test the operator gated: does fixing the anchoring defect recover T1?

**Arm CHK — obligation checklist.** Same claims, V4 rendering, plus a mechanically derived
final section "## Constraints to satisfy (verify each before finalizing)" listing one line per
claim-stated register/field/value/ordering obligation. STRICT rule: every checklist line must be
derived 1:1 from a bound claim's fields by the renderer — zero new facts, zero rephrasing beyond
template slots (else the arm tests content, not delivery) → `arm-contexts/T<i>/CARAMEL-v4chk.md`.

Runner: add `CARAMEL-v4`, `CARAMEL-v4chk` to `ALLOWED_ARMS` (minimal diff, commit separately —
same precedent as CARAMEL-v2/GRAG2). Raw outputs under `experiment/followup/T<i>/<ARM>/r<N>/`.

## Pre-registered readings (commit before calls; add your honest per-cell predictions)

1. **T1 V4 vs the D-phase v3 result (0/5):** ≥2/5 ⇒ the regression was the reset-anchoring and
   B1 is counted-validated (T1 returns to its v2 level); ≤1/5 ⇒ format was not the binding
   factor — T1 is knowledge/subject-bound at the margin and STAYS THERE until the FBTP fact is
   grounded (BPOST B5 vendor-primary path). Counted either way.
2. **T1 CHK vs T1 V4:** difference ≥2 passes ⇒ the checklist axis is real and graduates to the
   next experiment tier; ≤1 ⇒ record as null, do not iterate further without operator.
3. **T6 V4 vs D-phase 4/5:** maintenance check (expect ≈4/5); a drop ≥2 is a red flag on the
   renderer change itself — investigate before concluding anything.
4. **T6 CHK vs T6 V4:** same ≥2 rule as (2).

## Steps

1. Extend `render_packet.py` (V4 + CHK modes, checklist derivation) + snapshot tests. Commit.
2. Render the 4 packets ONCE. Commit.
3. Append `## Uptake matrix (2026-07-05)` to `experiment/README.md` with cells + predictions +
   the readings above verbatim; write `experiment/freeze-uptake.lock` (packets, renderer,
   queries n/a, plus frozen predicates/scorer/tasks/SUBJECT-PROMPT by hash, same style as
   freeze-dphase.lock). Commit BEFORE any counted call.
4. Run 20 cells, fixed order T1×V4, T1×CHK, T6×V4, T6×CHK. Partial-on-failure rule as always.
5. Hash-verify scorer, score, canary scan. Update `experiment/results-followup.md` (+ .json) with
   an §Uptake section and REPORT.md with §2.6 + honesty updates (esp.: this is a delivery-only
   comparison; content identical to v3 by construction — state the diff files).
6. Update tracker §D5 with the verdicts. Deliverable: tables vs predictions, lock hash, commits,
   deviations. Do not push.
