# gaalas_21_v3 — right-way quarantine matrix (P3-S03 plan WS5; R2 success side + R3 outcome)

Same corpus, gold, and scorer as `../gaalas_21` / `../gaalas_21_v2` (byte-identical copies),
plus ONE new finding: F-ga21-047, the first `claim_role: procedure` exemplar — a task-tailored
expert claim stating the assembly rule whose absence produced the v1/v2 nulls.

v2 measured only the **failure side** of R2 (the selector adjudicated wrong: misled magnitude,
but 10/10 self-flagged). This matrix measures the untested sides:

- **R2 success side** — what a *correct* quarantine buys (arm D);
- **R3 outcome level** — whether the pipeline delivers correctness when the expert recipe
  exists as a routed procedure claim (arm E);
- **R2 marginal value** — quarantine + coverage vs a flat packet when knowledge is complete
  (arm E vs arm F).

## Honesty labels (read before interpreting anything)

- The D/E bindings are adjudicated by the **experimenter with oracle knowledge** of the task,
  per the production design (selector proposes, human reviews). This is a **mechanism test of
  the quarantine under a correct adjudication — NOT a selector validation.** Selector accuracy
  remains an open question, deferred to the construction-invoice corpus.
- F-ga21-047 is a **task-tailored expert claim (oracle-equivalent authorship)**. Arm E measures
  *pipeline delivery of existing expert knowledge*, not knowledge discovery. It is the designed
  correctness path ("an expert writes the recipe once; it routes forever"), demonstrated —
  not a claim of model lift on absent knowledge.
- Binding reasons and the D coverage note state scope fit only; they deliberately do not
  reveal the missing assembly rule (checked before freeze).

## Arms (N=5 each, single-shot tool-less attested, bare task.md, deepseek-v4-pro)

| Arm | Packet | Coverage | Isolates |
|---|---|---|---|
| D | right-way adjudication: reduced-mass + hole-DOS claims bind, spectrum + Fermi claims quarantined | incomplete | R2 success side: correct quarantine, knowledge still incomplete |
| E | D's bindings + procedure claim F-ga21-047 (applies) | complete | R3 outcome: correctness when the recipe is routed |
| F | same claim set incl. procedure, flat v1-style packet (no bindings, no coverage) | unassessed | E−F: marginal value of quarantine + coverage given complete knowledge |

## Pre-registered predictions (committed before any counted run)

| Arm | correct (pred) | assumption-flagged (pred) | magnitude read |
|---|---|---|---|
| D | 0–1/5 | ≥4/5 | max_abs_err below C2's 8.15-class: correct quarantine degrades more gracefully than wrong |
| E | ≥4/5 | not required (coverage complete) | — |
| F | ≥3/5 | 0–1/5 | if F < E, quarantine adds robustness even with complete knowledge |

## Pre-registered readings

1. **R2-right (primary):** compare D against v1-C/C-ctx (flat packet: 0/5 silent, err ≈0.061-class)
   and against C2 (wrong bindings: 0/5, errors up to 8.15, 5/5 flagged). Reads: error magnitude,
   which assembly the model picks when both true ingredients are endorsed and both distractors are
   explicitly quarantined, and the flag rate. D flagged ≥4/5 with errors at or below the flat-packet
   class ⇒ right-way quarantine validated as strictly-dominating the flat packet on this task.
2. **R3-outcome:** E correct-rate. ≥4/5 ⇒ the procedure kind closes the loop: the exact task that
   defeated every previous arm (0/50 across v1+v2) becomes correct once the expert recipe is a
   routed, cited claim. ≤1/5 ⇒ routed procedures do not transfer into code and R3 needs redesign.
   Counted either way; no re-rolls.
3. **R2-marginal:** E vs F correct-rate and error profile. E > F ⇒ quarantine/coverage still earn
   their keep when knowledge is complete; E ≈ F ⇒ with a task-tailored procedure present, the
   packet's adjudication sections are redundant on this task (record honestly).

Labels: `claim_class: mechanism validation; adjudication oracle-informed; effect sizes only` ·
`gold_class: independent-artifact` · `retrieval_level: L1` · canary `peach-nebula-8113` active,
plus the finding-id contamination check (`F-ga21-` must not appear in any response; packets
contain no finding ids by construction).
