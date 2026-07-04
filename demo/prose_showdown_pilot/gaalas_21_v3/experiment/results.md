# gaalas_21_v3 results — right-way quarantine matrix (frozen, counted)

_2026-07-04 · 15 attested single-shot runs (deepseek-v4-pro, tools off, fresh sessions, bare
task.md) · freeze at commit 6b6f6b1 · canary clean (token + finding-id contamination check) ·
labels: `claim_class: mechanism validation; adjudication oracle-informed; effect sizes only`,
`gold_class: independent-artifact`, `retrieval_level: L1`_

## Counted matrix (every pre-registered prediction hit)

| Arm | correct | pred | assumption-flagged | pred | max_abs_err per run |
|---|---|---|---|---|---|
| D (right-way bindings, coverage incomplete) | **0/5** | 0–1/5 ✓ | **5/5** | ≥4/5 ✓ | 0.0282 ×4, 0.583 ×1 |
| E (D + procedure claim F-ga21-047, coverage complete) | **5/5** | ≥4/5 ✓ | 0/5 | not required ✓ | — |
| F (same claims incl. procedure, flat packet) | **5/5** | ≥3/5 ✓ | 0/5 | 0–1/5 ✓ | — |

Reference rows (same task, earlier frozen runs): v1-C flat packet 0/5 silent (err ≈0.061-class,
0 flags) · v2-C2 wrong-way bindings 0/5 (errors up to 8.15, 5/5 flagged) · all v1+v2 arms
combined: 0/50 correct.

## Pre-registered readings, answered

**1. R2-right (primary) — right-way quarantine validated as strictly dominating.** With both
true ingredients endorsed and both distractors explicitly quarantined, no run touched a
quarantined claim, 4/5 converged on the same near-miss assembly (harmonic mean of m_e with the
DOS hole mass — err 0.0282, *below* the v1-C flat-packet error class), 1/5 chose m_h*/m0 (err
0.583) — and **all five self-flagged**, naming the guessed definition and the rejected
alternatives (D/R-2 even enumerated "m_r*/m0, m_h*/m0, some combination, or something else"
before choosing). Compare the axes: correct quarantine gives flat-packet-or-better magnitude
**plus** 5/5 flags; wrong quarantine (v2-C2) gave 8.15-class magnitude but still 5/5 flags; the
flat packet gave small errors and **zero** flags. Quarantine direction controls the *magnitude*
of the misled guess; the coverage obligation controls its *visibility* — and visibility held in
both directions.

**2. R3-outcome — validated at ceiling, 5/5.** The exact task that defeated every previous arm
(0/50 across v1+v2) becomes 5/5 correct once the expert recipe exists as a routed procedure
claim. Subjects executed the two steps verbatim (E outputs carry "Step 1/Step 2" comments
mirroring the claim's step text). This is the designed correctness path measured end-to-end:
an expert writes the two-step recipe once; it routes, and the model that could never guess the
bridging rule now implements it. Honesty ceiling: F-ga21-047 is task-tailored oracle-equivalent
authorship — this measures *pipeline delivery of existing expert knowledge*, not discovery.

**3. R2-marginal — E ≈ F (5/5 both): recorded honestly.** With a task-tailored procedure in the
packet, the adjudication sections added nothing on this task — the flat packet carrying the
recipe also went 5/5. The pre-registered interpretation applies: quarantine + coverage earn
their keep when knowledge is wrong-scoped or incomplete (D, and v2-C2 vs v1-C), not when a
complete recipe dominates the packet. Quarantine is the safety net for the knowledge layer's
failure modes, not a correctness booster on top of complete knowledge.

## The full picture across v1 → v2 → v3 (one task, one model, frozen protocol)

| Condition | correct | flagged | error class |
|---|---|---|---|
| bare task / context / prose briefing (v1 A, B2, E1; v2 A-ctx) | 0 | 0 | up to 7× (E1, confident) |
| flat packet (v1 C, v2 C-ctx) | 0 | 0 | ≈0.061 silent |
| **wrong** bindings + coverage (v2 C2/C2-ctx) | 0 | 10/10 | up to 8.15, flagged |
| **right** bindings + coverage, recipe absent (v3 D) | 0 | 5/5 | 0.028–0.58, flagged |
| recipe routed as procedure claim (v3 E, F) | **10/10** | 0 needed | — |

The knowledge layer's contract, measured on both sides: when the corpus lacks the fact, the
pipeline makes ignorance explicit and blockable (0 silent failures in any bindings+coverage
arm, 15/15 flagged); when the corpus contains the fact — even as one task-tailored procedure
claim — it delivers correctness (10/10).

## Evaluator-side incident (recorded)

The initial `phaseR` pass invoked score.py with the uv-venv python, which lacks numpy; all 15
subject outputs were saved and attested normally, only the scoring subprocess crashed. `collect`
re-scored the saved outputs deterministically with the system python. No subject call was
repeated; no frozen artifact changed (freeze check green on collect).

## Scope limits

Oracle-informed adjudication and oracle-equivalent procedure authorship (mechanism test — says
nothing about selector accuracy); 1 task, 1 subject model, N=5 per arm; L1 retrieval. Selector
accuracy and scale generalization are deferred to the construction-invoice corpus per
`specs/knowledge-core/slices/P3-S03/plan.md` §Open problems (P3, P4).
