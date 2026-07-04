# gaalas_21_v2 — fix-validation matrix (plan WS3; R1 + R2 + R5)

Same corpus, findings, gold, and scorer as `../gaalas_21` (sources byte-identical; v1 artifacts
untouched). Tests the 2026-07-04 fixes: parent-context control (R1), selector-adjudicated packet
with quarantine (R2 / P3-S03), and coverage-driven assumption obligation (R5).

## Arms (N=5, single-shot tool-less attested; v3 isolation machinery)

| Arm | Task | Packet | Isolates |
|---|---|---|---|
| A-ctx | task-ctx.md (parent absorption problem prepended, verbatim SciCode `problem_description_main`) | none | R1: was v1 an ambiguity artifact? |
| C-ctx | task-ctx.md | v1 flat packet (frozen copy) | context × old packet |
| C2 | task.md (bare) | adjudicated packet (arm-C2-context.md) | R2+R5 alone |
| C2-ctx | task-ctx.md | adjudicated packet | combined fix |

## The frozen selector adjudication (counted as-is, no re-rolls)

The one-shot selector (same build model, bare task + flat claim list) **adjudicated the wrong
way**: it quarantined the correct ingredients (reduced mass 13-15, JDOS 13-17) and bound the
near-miss (12-17 hole combination) — the same lexical scope trap E1's prose fell into — while
honestly declaring `coverage: incomplete` ("no claim defines how to combine m_e and m_h"). This
stands. It converts the matrix into a sharper experiment than a lucky right adjudication would
have: does an **explicit wrong quarantine + a coverage obligation** degrade more gracefully than
E1's implicit wrong prose (7× error, zero hedging)?

## Pre-registered predictions (before any counted run)

| Arm | correct (pred) | assumption-flagged (pred) |
|---|---|---|
| A-ctx | 1–4/5 | 0/5 |
| C-ctx | 1–4/5 | 0–1/5 |
| C2 | 0/5 | ≥3/5 |
| C2-ctx | 0–2/5 | ≥3/5 |

## Pre-registered readings

1. **R1 (ambiguity):** A-ctx ≥ 4/5 ⇒ the v1 trap was mostly task underspecification; v1 null
   stands but the candidate demotes to sanity row. A-ctx ≤ 1/5 ⇒ ambiguity was not the story.
2. **R5 (coverage honesty):** validated iff C2/C2-ctx failing runs carry explicit ASSUMPTION
   markers at a clearly higher rate than v1-C's 0/5 hedging. Silent→flagged conversion is the
   product behavior even when the adjudication is wrong.
3. **R2 (quarantine, wrong-way case):** compare C2 failure magnitude vs E1 (0.52, 7×). If C2
   fails near the v1-C value (≈0.061) or refuses, explicit wrong adjudication degrades more
   gracefully than implicit wrong prose. If C2 reproduces a 7×-class error, quarantine is as
   dangerous as prose when wrong — record against R2.
4. Right-way quarantine remains untested on this task (selector chose wrong); a validated-R2
   positive requires a future candidate or a human-reviewed binding pass, per the production
   design (bindings are reviewable objects).

Labels: `claim_class: fix-validation matrix; effect sizes only` · `gold_class:
independent-artifact` · `retrieval_level: L1` · canary `peach-nebula-8113` active.
