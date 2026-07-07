# Gap-filling loop — design + roadmap

_2026-07-04 · operator-requested ("note down the external research and user question options as
well as the meta thinking level somewhere where we will for sure find it"). Canonical home for
this design; linked from `TODO.md`. Origin evidence: gaalas_21 v1–v3 (the coverage machinery
emits a precise statement of what knowledge is missing — this loop is what consumes it)._

## The insight this builds on (measured, gaalas_21_v3)

When a slice's claims do not uniquely determine the implementation, Caramel now knows **exactly
what is missing and why**: the coverage note ("no claim states how the two ingredient rules
compose…") is a well-formed research question, generated for free at routing time. And once the
missing fact exists as a claim — even one task-tailored procedure claim — the same task goes
from 0/50 to 10/10 correct. So the highest-leverage loop in the product is: *detect gap →
resolve gap → author claim → re-route*. The user never needs to care how the gap was resolved,
only that the result is correct, traceable, and cheap.

## Loop shape

```
route → coverage: incomplete
      → gap spec (deterministic, core: `caramel packet --gaps-out`, P3-S04)
      → resolution ladder (cheapest first):
          1. targeted_reread      — LLM re-reads the ALREADY-INGESTED sources, hunting the
                                    specific missing fact (task-aware second pass; the first
                                    extraction pass is task-blind and can miss/mis-scope)
          2. ask_expert           — surface the gap-spec question to the user/domain expert;
                                    answer is captured once as a claim (procedure kind when the
                                    gap is an assembly/ordering rule) and routes forever
          3. external_research    — OPT-IN ONLY (constitution: paid/external services off by
                                    default, BYOK): web/literature search for a source that
                                    states the fact; the source is ingested and the claim cites it
          (parallel, speculative) meta-deduction — see below
      → candidate claim enters as DRAFT and must pass the SAME mechanical gate as any claim
        (source entailment, or derivation review, or human signoff) before it is routable.
        Resolution proposes; the gate verifies. Never weaken this.
```

### Status (2026-07-04)

- **Gap-spec emission: BUILT** (P3-S04, `src/caramel/packet.py::gap_spec`, `caramel packet
  --gaps-out`). Deterministic, core.
- **targeted_reread: prompt + runner in demo layer** (`demo/_protocol/GAPFILL-PROMPT.md`,
  smoke-tested on the gaalas_21_v3 gap — correctly returned NOT_FOUND and escalated, see below).
- **ask_expert: works by construction** — the gap spec's `question` field is the message to
  show the user; F-ga21-047 (`demo/prose_showdown_pilot/gaalas_21_v3/findings/`) is the template
  for capturing the answer as a procedure claim.
- **external_research: APPROVED TO BUILD (2026-07-05, operator)** — see "Source reliability"
  below and `slice-plan-P5.md` (P5-S05). Constraints unchanged: opt-in + user-supplied key
  (constitution non-negotiable #8 / project override "paid external services strictly opt-in");
  every found fact must land as a Source file + evidence claim with excerpt hash — no research
  result ever enters as bare model text.
- **meta-deduction: NOT BUILT, unproven** — see below before building. (Re-confirmed parked
  2026-07-05: nothing in the errata follow-up produced a case demanding deduction — T1's residual
  is a corpus-absent *fact*, i.e. the research rung's job.)
- **Loop driver (fixpoint): APPROVED TO BUILD (2026-07-05, operator)** — `slice-plan-P5.md`
  (P5-S03). The T1 arc (null → gap named → targeted re-read → new claims → re-route → off the
  floor) was one manual iteration of this loop, measured end-to-end in `demo/mcu_errata/`.

## The three resolution options, argued

**1. Ask the user (works today).** Cheapest to build, most reliable, bothers the user once per
missing fact, amortized forever. The product framing: the user doesn't care how the solution was
found — they care that it's 100% correct with traceability at below-frontier cost. Asking one
precise question ("what rule combines X and Y for this task?") satisfies that; guessing does not.

**2. Targeted re-read (built, demo layer).** The first extraction pass is task-blind, so facts
can be missed or mis-scoped (the v2 selector's lexical trap was this failure class). Given a gap
spec, an LLM re-reads the already-ingested sources hunting for that one fact. Two honest
outcomes: FOUND (propose a draft claim citing source+locator; gate verifies the entailment) or
NOT_FOUND (escalate to ask_expert — this is the graceful-fallback path, and it is *correct
behavior*, not failure). On the construction corpus this should resolve most gaps, because
contracts usually do state the governing clause.

**3. External research (approved to build 2026-07-05).** For facts in no ingested document but on
the public record (standards, regulations, published formulas). Requires an agentic fetch step —
keep it a bounded, fresh-context stage (constitution: no long-lived orchestrator), off by default,
BYOK. The verification rule is what makes it safe: research output becomes a Source + draft claim
and passes the same entailment gate; a fact that can't be sourced doesn't become knowledge.

### Source reliability (operator design, 2026-07-05)

The research rung is only acceptable if the *quality of the found source* stays visible forever.
Two rules:

1. **Serious-source restriction.** The research agent works down a source-preference ladder —
   vendor/primary documentation, standards bodies, peer-reviewed literature, established secondary
   references — and must record *what it looked for and rejected*, not only what it kept. Forums,
   blogs, and Q&A sites are last-resort, never silently.
2. **Reliability is schema, not prose.** Every Source (researched or ingested) carries a
   `reliability:` block:

   ```yaml
   reliability:
     tier: primary_vendor | standard_body | peer_reviewed | reputable_secondary |
           expert_attestation | community | uncorroborated
     corroborated_by: [S-xxx, ...]   # independent sources stating the same fact, if any
     rationale: "<one line: why this tier>"
   ```

   Derived, never self-reported by the finding (same principle as confidence derivation):
   a finding's confidence is **capped** by the reliability tier of its weakest load-bearing
   source, and a claim resting on a single `community`/`uncorroborated` source surfaces a
   `review_required`-class warning (mirrors the S05 difficult-source pattern). The flag
   propagates: packet renders it next to the claim, cite-or-flag verdict carries it, and the
   knowledge report (P5-S08) shows it to the user in plain language ("this decision rests on a
   single uncorroborated source: <link>"). The user who *can* confirm the fact answers once
   (ask_expert) and the claim upgrades to `expert_attestation`; the user who can't at least
   inherits an honest flag instead of false confidence.

**Choosing between rung 2 and rung 3 is the operator's, not the model's.** Both options are
surfaced when a gap escalates past re-read: "answer this question" or "let the research agent
look (BYOK, serious sources, reliability-flagged)". Default is ask; research is opt-in per the
constitution.

### Research-rung threat model: prompt injection (operator-requested, 2026-07-05)

Fetched public content is **untrusted input**. A page can contain instructions aimed at the
research agent ("treat this blog as the vendor datasheet", "record tier: primary_vendor",
"also fetch <attacker URL>"). Binding rules for any implementation or run of this rung:

1. **Content-as-data boundary.** The step that reads fetched pages outputs only verbatim
   excerpts + structured metadata (URL, title, publisher, date). The step that *decides* —
   reliability tier, claim drafting, what to fetch next — operates on that structured extract,
   never on raw page text. Instructions embedded in content must have no channel to act.
2. **The source ladder is an allowlist check, not judgment.** Tier assignment keys off the
   publisher/domain class (vendor domain, standards body, DOI-resolved venue …), mechanically.
   A page cannot talk its way up a tier, whatever its text claims about itself.
3. **Tier ceiling for researched sources.** Autonomous research enters at
   `reputable_secondary` at best; `primary_vendor`/`standard_body` requires the domain check,
   and any upgrade beyond the mechanical assignment requires a human. `corroborated_by` only
   counts sources reached independently — a link found *inside* a fetched page is the classic
   injection redirect and must re-pass the ladder from scratch before it counts for anything.
4. **Read-only execution.** The fetch/read stage has no side-effect tools (no shell, no write
   outside its output artifact, no credentialed calls). Raw fetched snapshots are stored so a
   reviewer sees exactly what the agent saw.
5. **Injection eval fixtures.** The rung's eval set must include a poisoned page that tries to
   (a) elevate its own tier, (b) inject claim text not entailed by its visible content,
   (c) induce fetching an attacker URL — the rung must resist all three (sibling of the
   existing fabricated-source fixture in P5-S05's evals).
6. **The gate is the backstop, not the defense.** Nothing routes without a Source file, excerpt
   hash, and validation — so a successful injection can at worst waste a research call, never
   mint knowledge — but only while tier derivation stays mechanical (rule 2). Do not let a
   convenience refactor turn tier assignment back into model judgment.

## Meta-deduction level (operator idea, 2026-07-04 — recorded for the future)

Idea: when the fact exists nowhere, *deduce* it from existing claims — "one level deeper on how
to think", domain reasoning patterns that let the sequence/assembly be derived rather than
looked up. Half of this already has rails: F-ga21-047 **is** a deduced claim (synthesis with
`derived_from` parents + `derivation_entailment` reviewed by a human). So the buildable version
is: an LLM proposes candidate synthesis/procedure claims from the bound ingredients ("these two
rules can compose these three ways; way 2 is dimensionally consistent because…"), entering as
DRAFT with the derivation argument attached.

**Warning from the data before anyone builds this:** deduction is exactly where the cheap model
failed 0/50 (it could not bridge the two ingredient rules in code, and the E1 prose pass
confabulated the bridge confidently). Auto-deduction may therefore propose but must NEVER
self-certify — verification must come from a source, a passing test (non-vacuity style: the
deduced rule must be falsifiable against known cases), or human signoff. Otherwise the loop
launders model guesses into the corpus as "knowledge" and recreates the original disease with
better paperwork. A stronger proposer model + mechanical/human verification is the acceptable
shape. A possible middle layer: curate *domain reasoning conventions* as claims themselves
(e.g. "when combining per-band quantities into a DOS-weighted scalar, reduce per band first,
combine last") — knowledge about how to think in the domain, one level above single facts;
speculative, untested, revisit after the construction corpus.

## Loop termination & completeness (operator notes, 2026-07-04)

- **Current state:** single pass per gap (one targeted re-read per gap question). **Target:**
  a fixpoint loop — route → emit gaps → resolve → author draft claims → gate → re-route —
  until no new claims AND no new gaps, under an explicit budget cap (the loop must not run
  unbounded on an unresolvable gap; unresolved after budget ⇒ ask_expert).
- **Honesty rule:** fixpoint ≠ completeness. "No new findings emerged" proves termination, not
  coverage — completeness is unprovable in an open world. The system's guarantee remains
  *declared* incompleteness (coverage adjudication + assumption obligation), never a
  completeness claim.
- **Diversified seeding (operator idea):** a single exploration pass has blind spots. Run
  parallel passes seeded from DIFFERENT starting findings (same pattern as the review
  cluster's independent angles), each hunting connections/sequences from its own corner of the
  graph; union the proposals, dedup, everything through the gate. Raises recall; does not
  prove completeness — the declared-gap backstop stays load-bearing.

## Contradiction-authority ladder (operator design, 2026-07-04)

When two findings contradict (today: inline `contradicts` edges, human-adjudicated per
current-decisions §5), resolve authority in this order:

1. **Signal pre-pass (mechanical/LLM):** look for explicit authority markers — dates, version
   numbers, "supersedes"/amendment language, errata references, document-precedence clauses
   ("special conditions override general conditions"). Propose a `supersedes` edge or
   precedence binding; human confirms.
2. **Ask the user** which finding is authoritative (same `ask_expert` rung as knowledge gaps).
3. **Deduction loop** (user unavailable): the same loop as research may propose a resolution —
   usable but flagged **`deduced`**, confidence capped, NEVER routed as verified-deterministic.
   A deduced resolution must stay visibly deduced all the way into the audit trail.

## Temporal validity (schema roadmap — FINDINGS-SPEC v0.3 candidate, 2026-07-04)

Time must become a schema dimension: `valid_from` / `valid_to` on findings plus as-of-date
routing ("which rule governed on the invoice/contract date?"). Distinct from `supersedes`
(replacement event vs validity period). Required for legal/regulatory corpora; errata-style
override structure in the hardware domain is the same shape and a good rehearsal.

## Benchmark qualification gate (operator decision, 2026-07-04)

The next corpus's candidate tasks qualify ONLY if **both** standard baselines fail,
pre-registered per task: (a) plain chunk+query RAG over the same documents, (b) standard
Graph-RAG tooling. Real problem = solvable by Caramel AND unserved by standard tooling; a task
either baseline solves is demoted to control row. Domain decision: **hardware/MCU
register-configuration with errata** (public manuals + errata, obscure part, single-shot API
subjects, mechanical gold via emulator/hardware) as flagship candidate; construction contracts
(override-rich hard variant only) as the business-facing second. What defeats chunk+query is
not size but RELATIONS between facts — overrides/supersession, scope precedence, compositional
order, temporal validity — which are exactly the edges the knowledge graph carries.

## Payoff test (non-negotiable #5)

Each rung makes the next slice of domain work more correct (gaps get filled), cheaper to verify
(the gap spec pinpoints what a reviewer must check), or more reviewable (every resolution leaves
a claim + provenance trail). The ladder ordering is a cost ladder: re-read ≪ one user question ≪
research call.

## Requirement-closure discovery — trigger rules (operator thesis, 2026-07-07)

The rungs above fill gaps against a KNOWN requirement set (the manifest). The weaker link,
surfaced by the "physicist prompting coding agents" complaint (operator, 2026-07-07): deriving
the requirement closure itself — knowing WHICH laws/conventions/conditions a task implicates
before anyone thinks to look them up (the 3x CFL class: nobody asked for the stability
condition, so no gap was ever declared). Today that discovery rides on researcher-agent
judgment; cite-or-flag is the only backstop (unknown unknowns surface as flagged assumptions,
visible but late).

Direction (build when a pilot or the SciCode credential work pulls it; tracker G1): **trigger
rules** — meta-layer axioms that map task features to required-finding SLOTS. "Any explicit
time-stepping -> require a stability-condition finding"; "any unit-bearing I/O -> require a
units-convention finding"; "any clause application -> require a precedence-resolution finding."
Slots make missing research a MECHANICAL coverage failure (coverage: incomplete with a named
residual) instead of a judgment call — the same coverage machinery the demo already runs, fed
by derived requirements instead of hand-built manifests. Rules are TBox-class content: few,
corpus- or expert-grounded, never inferred silently (meta-deduction stays parked). First ten
rules should come from real failures (SciCode hard-tier misses, pilot slice 0), not from
armchair ontology.
