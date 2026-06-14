# Pipeline Critique: knowledge-core

_Feature: knowledge-core · Phase: P1 · Written: 2026-06-14 · Slices analysed: 7 (S01–S07)_

---

## Quality signal summary

| Signal | This run | Prior avg | Target |
|---|---|---|---|
| Block reviews | 0 | n/a | 0 |
| Pass-with-notes reviews | 7/7 (all pass; advisory warns each) | n/a | ≤ 1/slice |
| Micro-research escapes | 0 | n/a | ≤ 1/feature |
| Step-spec deviations | 2 (test-premise corrections in S05, S06) | n/a | ≤ 1/feature |
| Error-registry entries added | 0 | n/a | ≤ 1/feature |

_First critique for this feature; no prior average._

---

## Per-slice analysis

### S01: full FINDINGS-SPEC v0.2 schema + Level-1 rules
- **Verdict:** pass. **Micro-research:** none. **Deviations:** none.
- **Sizing:** right (M). **Coverage:** E-01.8, E-02.1/E-02.4 (partial) green.
- **Note:** S01 implemented the five Level-1 cross-field rules as pydantic `model_validator`s —
  more than "schema fields only." This was correct but **not anticipated by the slice-plan**, which
  later assigned the same rules to S03 (see Gap 1).

### S02: deterministic confidence derivation (max)
- **Verdict:** pass (code + security). **Deviations:** none. **Sizing:** right (S).
- **Coverage:** E-04.1–.4, E-02.4, G-08 green. Clean RED/GREEN×3. Operator confirmed K_high=2 at
  the start (good early gate).

### S03: entailment/status structural validators
- **Verdict:** pass. **Deviations:** none, but required a **reconciliation**: E-01.2/.6/.9 were
  already enforced by S01, so S03 added canonical-named confirmation tests instead of duplicate
  logic, and spent its real work on E-01.3 + E-02.2. Documented in the step-spec. (Gap 1.)
- **Sizing:** right (M). **Coverage:** E-01.2/.3/.6/.9, E-02.2 green.

### S04: atomicity (`split-required`)
- **Verdict:** pass. **Deviations:** none. **Sizing:** right (S).
- **Coverage:** E-01.5, G-03 green. Heuristic deliberately conservative; prose conjunctions
  documented as deferred to the Tier-3 judge (P4).

### S05: excerpt_sha256 floor + difficult-source metadata (max)
- **Verdict:** pass (1 footgun fixed in-slice: case-insensitive hash compare).
- **Deviation (1):** a test premise was wrong (an excel source with a local passage but no hash
  legitimately fails `excerpt_hash_required`); the test was corrected to supply a valid hash. The
  implementation was right.
- **Scope event:** the operator added a "difficult-source / human-check" requirement mid-feature
  (`831390f`) not in the slice-plan. Resolved via an operator decision recorded in
  current-decisions §9 and folded into S05 (declarative-only). (Gap 2.)
- **Sizing:** large but justified (trust boundary + folded scope). **Coverage:** E-01.4, E-01.10,
  G-01, G-02, G-13 green.

### S06: non-vacuity + verified-eligibility gate (max)
- **Verdict:** pass. **Deviation (1):** a fixture used `claim_role: invariant` without a
  non-vacuity check, which the new rule correctly flagged; the S05 hash-floor tests were updated to
  supply one. Implementation correct.
- **Design bug found at test time:** `validate` exited non-zero on gate *ineligibility*,
  conflating "structurally invalid" with "not yet verified-eligible" — masked until the real gate
  replaced the always-eligible skeleton stub. Fixed in-slice. (Gap 3.)
- **Sizing:** right (M). **Coverage:** E-01.7, E-01.11, E-02.1, E-02.3, G-05 green.

### S07: CLI wiring + golden corpus + perf budget
- **Verdict:** pass. **Deviations:** none. **Sizing:** right (M, integration-only).
- **Coverage:** E-01.1, G-01/02/03/05/08, R-01, performance budget green. Single-pass optimization
  correctly deferred (budget met with large headroom).

---

## Pipeline instruction gaps

- **Gap 1 — Slice-plan / delivery mismatch on already-satisfied criteria.** The slice-plan assigned
  E-01.2/.6/.9 to S03, but S01 had already enforced them as schema rules, making a validator-layer
  re-check dead code. Root: the Slice-Planner assumed S01 = "schema fields only" and did not account
  for the Coder reasonably implementing cross-field rules at the schema layer. → *Recommendation:*
  Stage 06 (Step-Researcher) should **diff planned eval criteria against what prior handoffs report
  as already-real**, and explicitly re-scope (as S03 did) rather than the Coder discovering the
  overlap. Evidence: `slices/03/step-spec.md` §"Reconciliation", `slices/01/handoff.md`.

- **Gap 2 — No defined path for a mid-feature requirement addition.** The operator added the
  difficult-source requirement after the slice-plan was frozen. There was no pipeline instruction
  for "operator introduces a new acceptance criterion mid-phase." We improvised: recorded it as a
  canonical decision (current-decisions §9) + a slice-plan re-plan note + folded it into the natural
  owning slice. → *Recommendation:* add an explicit "requirement-addition" sub-flow to the drift
  check (sibling of fold-in/leave/undo) that routes a new criterion to a decision record + the
  owning slice or a Slice-Planner re-run. Evidence: `slices/03..05/handoff.md` re-plan notes,
  `current-decisions §9`.

- **Gap 3 — Skeleton stubs can mask integration bugs until the real component lands.** The
  walking-skeleton's always-eligible gate stub hid the `validate` exit-semantics conflation until
  S06 made the gate real. → *Recommendation:* when a slice replaces a skeleton stub that the CLI/
  another component consumes, the step-spec should require a test of the **consumer's** behavior
  change (here: `validate`'s exit code), not only the new component. Evidence: `slices/06/review.md`,
  `slices/06/test-run.md`.

---

## What worked well

- **Carried-notes discipline.** Advisories (evidence_count ≥ 0, double pydantic import,
  draft↔disputed, None-aggregate) were tracked across handoffs and resolved in the right later slice
  rather than as scope creep. Zero advisories dropped silently.
- **Max-rigor reviews caught real issues in-slice** (S05 hash case-sensitivity; S06 exit semantics)
  — adversarial review earned its cost on the two trust-boundary slices.
- **Offline/ASCII/determinism invariants held** across all slices; the no-network assertion stayed
  trivially true because every check was pure + local by construction.
- **TDD honesty:** RED commits genuinely failed on the thing under test; tests that merely locked
  already-shipping behavior (S03 confirmations, S07 golden/perf) were labeled as such, not dressed
  up with fake REDs.

## Recommendation summary (highest-value first)

1. Stage 06 should reconcile planned criteria against prior handoffs' "what's already real." (Gap 1)
2. Add a requirement-addition sub-flow to the drift check. (Gap 2)
3. Stub-replacement slices must test the consumer's behavior change. (Gap 3)
