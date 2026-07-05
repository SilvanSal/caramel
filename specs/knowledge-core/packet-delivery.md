# Packet delivery & uptake — open research question (operator, 2026-07-05)

_Operator question, verbatim in spirit: "do we have to have a deep look at how the atomic
findings, sequences etc from caramel are actually fed into the agent? or is our way of doing
that (dumping) genuinely the best way?" Answer as of today: **unknown — and we now hold direct
evidence that presentation details matter at the margin.** Design note + candidate experiments;
not scheduled._

## What we currently do

The packet is a rendered markdown document (bound claims with cites, quarantined list, coverage
statement, cite-or-flag paragraph) **prepended once** to the task in a single-shot bundle
("dumping"). Deliberate properties: deterministic (freezable, hashable), auditable (the subject
saw exactly X), subject-agnostic (any BYOK model), no tool round-trips.

## Evidence that presentation matters (all measured, this repo)

1. **S06 worked-example regression (strongest).** D-phase W4: adding a worked packing example
   rendered from register *reset* values regressed T1 from 2/5 to 0/5 — the subject anchored on
   the example's NSJW=3 over the claim-stated target. A format feature intended to help actively
   taught a wrong value. (Fix: BPOST-RUNBOOK B1.)
2. **Uptake variance with claims present.** T1 v2 retest: two inspected failures missed the
   *nominal* NSJW==0 packing although the claim was in the packet — routed ≠ taken up.
3. **Format ties at the use-step when knowledge is complete.** gaalas v3: E (routed claims) ≈ F
   (flat packet) at 5/5; v4: atomic vs prose tie — *what* is delivered dominates *how*, until
   the margin cases above.
4. **Prose can launder wrong content more confidently than scoped claims** (gaalas v4 E1 7×
   error) — format interacts with wrongness, not just correctness.

## Confound to control in any future experiment (operator note, 2026-07-05)

**Builder-model heterogeneity.** Findings/packets/bindings were authored by GPT-5.5/Codex
(qualification + run 1), Claude Opus 4.8 (follow-up + D-phase), Claude Fable (GRAG-v2 tail) —
never controlled. The counted subject was always frozen (deepseek-v4-pro), so per-cell results
stand, but cross-phase comparisons of packet effectiveness are builder-confounded. Rule going
forward: fix one builder per experiment (or randomize and record), and state builder identity in
every pre-registration (already house practice — keep it load-bearing).

## Candidate experiment axes (cheap → expensive)

1. **Salience/ordering:** task-critical claims first vs corpus order; per-claim "obligation"
   checklist the subject must echo (forces uptake) vs plain prose.
2. **Structured vs prose rendering per claim kind** (S06 did this for layouts; measure per-kind).
3. **Position:** packet before vs after the task text; repetition of the 2–3 load-bearing claims
   adjacent to the task.
4. **Dump vs tool-retrieval:** subject queries the knowledge layer as a tool instead of receiving
   a dump. WARNING: this trades away determinism/auditability (which claims were seen becomes
   run-dependent) and breaks the freeze discipline — if ever tested, log retrievals verbatim and
   treat the retrieval log as the packet for audit purposes. Constitution pressure: the context
   compiler is the identity; tool-retrieval is a different product shape. Test only as a
   comparison arm, not as a redesign.
5. **Two-pass self-check:** subject writes code, then re-reads the packet and diffs its own code
   against each claim (uptake enforcement at generation time; complements the post-hoc gate).

Payoff test: uptake failures are now the binding constraint on T1-class tasks (knowledge was
routed and correct); improving delivery is cheaper than improving corpora.
