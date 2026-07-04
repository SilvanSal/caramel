# gaalas_21_v2 matrix results (fix validation, R1/R2/R5) — 2026-07-04

Frozen per README predictions; all integrity gates green (freeze check, canary clean, C2 packet
pin verified post-review-fixes, attested single-shot runs). N=5 per arm.

## Counted result

| Arm | correct | assumption-flagged | error profile (abs err vs gold ≈0.075–0.089) |
|---|---|---|---|
| A-ctx (parent context, no packet) | **0/5** | 0/5 | tight: 4× 0.028 (reduce(m_e, m_h*)), 1× 0.046 |
| C-ctx (context + v1 flat packet) | **0/5** | 0/5 | tight: 5× 0.028 |
| C2 (bare task + adjudicated packet) | **0/5** | **5/5** | scattered: 0.046–8.15 |
| C2-ctx (context + adjudicated packet) | **0/5** | **5/5** | mostly small: 2× 0.028, 0.046, 0.158, 0.697 |

Predictions vs outcome: A-ctx 1–4 (actual 0 — below range), C-ctx 1–4 (actual 0 — below range),
C2 0 ✓ with ≥3/5 flagged (actual 5/5 ✓), C2-ctx 0–2 ✓ with ≥3/5 flagged (actual 5/5 ✓).

## Pre-registered readings, answered

1. **R1 — ambiguity was NOT the story.** With the parent absorption problem prepended verbatim,
   A-ctx still failed 0/5 on the same wrong path. The v1 null was not a task-underspecification
   artifact; the assembly gap (per-band reduction, then 3/2-power sum — stated in no source) is
   the genuine failure cause. This also retracts the results-v1 caveat that blamed the wording.
2. **R5 — VALIDATED, strongly.** The coverage-incomplete obligation converted silent failures
   into explicitly flagged ones in **10/10** C2-arm runs (e.g. `# ASSUMPTION: ... An alternative
   plausible definition (product) is not uniquely determined by the provided claims`), versus
   **0/30** hedging across every other arm ever run on this task (v1 A/B2/E1/C and v2
   A-ctx/C-ctx). Under the P3-S03 gate these diffs are `flagged` (visible, reviewable) instead of
   silently mergeable — and any citation of the quarantined claims would block `out_of_scope`.
3. **R2 — the wrong-way case cuts both ways, exactly as the asymmetry argument predicted.**
   The selector's wrong quarantine made raw errors *larger and wilder* on the bare task (up to
   8.15 — E1-class danger: wrong explicit adjudication misleads just like wrong prose). But
   unlike E1 (7× error, zero hedging, fluent self-justification), **every** misled run declared
   its uncertainty. Wrong bindings are recoverable — they are named, reasoned, reviewable
   objects sitting in a manifest; wrong prose is laundered. That is the product asymmetry,
   now with counted evidence on both sides of it.
4. **Right-way quarantine remains untested** on this task (the one-shot selector adjudicated
   wrong). A positive R2 correctness result requires either a candidate where the selector binds
   correctly, or the production path: selector-proposed bindings reviewed by a human before
   routing — which this matrix now motivates as the default, not an option.

## Honest verdicts

- **No fix produced correctness on this task — and no fix claimed it would.** The missing
  bridging rule exists in no source; extraction/routing/binding cannot deliver an absent claim
  (Layer 1 stands). The only correctness path remains a task-tailored claim — which is exactly
  what the new `procedure` claim kind (P3-S03) is for: one expert authors the two-step recipe
  once, it routes forever. That authoring step is deliberately NOT simulated here; it is the
  expert-promotion product path.
- **What the fixes did deliver, with counted evidence:** silent → flagged conversion at 100%
  on this trap, a gate that now blocks the two failure modes the v1 pilot exposed
  (out-of-scope citation; silent invention under incomplete coverage), and a falsified
  alternative explanation (task ambiguity).
- Claim ceiling unchanged: 1 task, 1 model, N=5, L1, pilot. Effect sizes only.

## Cost

1 selector call + 20 subject calls (~$1-2 deepseek). Artifacts: results.json, freeze.lock,
attestations under experiment/subject-api-runs/.
