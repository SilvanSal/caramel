# Competitor-landscape research brief (tracker §D1)

_2026-07-05, operator-requested. Self-contained brief for a research agent (any window).
Motivation (operator, verbatim in spirit): "once smth gets open sourced that is better than what
we did, our whole project probably becomes useless" — we need to know if we're actually
differentiated before deciding on open-sourcing (tracker §D4 / current-decisions §0b.8)._

## Question

Is anything (open source or commercial) already doing what Caramel does — a **verified atomic
domain-claim layer that gates code generation** (cite-or-flag, contradiction/override/scope
semantics, audit trail) — as opposed to merely retrieving better (PageIndex-class)?

## Deliverable

`specs/strategy/competitor-landscape.md` with, per tool/project:
- name, repo/company, license, stars/adoption, activity;
- one-paragraph mechanism summary;
- **the verdict column that matters: "retrieval" vs "verification" vs "both"** — does it have
  (a) atomic verified claims with provenance/entailment gating, (b) mechanical cite-or-flag at
  generation time, (c) contradiction/override/temporal-scope semantics, (d) user-facing audit
  trail, (e) hard-domain codegen focus (vs QA/chat);
- threat assessment: does it erode Caramel's thesis, complement it, or neither;
- a final ranked "closest three" section with an honest paragraph each.

## Where to look

- GitHub topic sweeps: structure-aware / vectorless / reasoning RAG (PageIndex, RAPTOR, GraphRAG
  derivatives, LlamaIndex/LangChain doc-agents); knowledge-base-grounded codegen; claim
  extraction + verification (fact-checking pipelines, scientific claim verification, e.g.
  SciFact-style); "grounded generation with citations" products; nanopublications/structured
  knowledge for engineering; requirements-traceability tooling (the audit-trail angle);
  hardware-specific codegen assistants (register/HAL generators, SVD-based tooling — the
  mcu_errata domain has its own niche: SVD files are machine-readable register maps, check
  whether anyone couples them with errata semantics).
- Literature/industry: verified RAG / attribution benchmarks, "hallucination-free" enterprise
  RAG vendors (check what they actually verify), FinanceBench leaderboard entrants.
- For each candidate: read the docs enough to fill the verdict column honestly — do not rate on
  marketing copy.

## Benchmark strategy context (tracker §D3 — settled reasoning, don't relitigate without data)

FinanceBench-style QA benchmarks measure the retrieval layer (find passage → answer). Caramel's
claim is the verification layer (verified claims → gated codegen → audit). Therefore:
1. FIRST: PageIndex as a baseline arm on OUR qualification screen (equal-source; does standard
   structure-aware tooling solve our qualified tasks?). Cheap — tree build is light; no
   GraphRAG-class indexing cost.
2. ONLY THEN consider running Caramel on an external benchmark, and pick one where relations
   (overrides, temporal validity, precedence) decide answers — not passage-finding. If no such
   public benchmark exists, that absence is itself a positioning fact (and a publishable one).
3. Contamination note: public benchmarks with public gold (FinanceBench) are weak evidence for
   frontier-model-adjacent pipelines; prefer the pre-registered equal-source discipline we
   already use.

## Strategy addendum — buyers + named competitor (operator input, 2026-07-05)

Extend the deliverable with a **"who would pay"** section:

1. **Industrial-buyer hypothesis.** Could this sell to Bosch-, Siemens-class organizations
   (embedded/industrial software groups)? Research who actually buys correctness tooling in that
   world: silicon vendors' tools/enablement teams, tier-1 automotive suppliers, industrial
   automation (PLC/motion/drives), and safety-certification consultancies. Note the natural
   product hook: Caramel's audit-trail pillar maps onto **certification evidence** (IEC 61508 /
   ISO 26262 style traceability — every register write traces to a datasheet clause or flagged
   assumption). Assess whether that framing has existing competitors (requirements-traceability
   vendors like Jama/Polarion count as adjacent — do they touch codegen?).
2. **Arctory (TUM startup — "Lovable for industrial machines").** Research: what they actually
   build (machine/PLC code generation from specs/docs?), team, funding, stage, and overlap with
   hard-domain codegen from vendor documentation. Verdict needed: competitor, potential channel
   partner, or unrelated hype-adjacent. If they generate industrial code WITHOUT a verified-claim
   layer, they are also a candidate *customer/partner* for exactly the silent-residual problem —
   say so explicitly if the evidence supports it.

## Rules

Read-only research; no purchases, no signups requiring payment; log every source URL; honest
"nothing close found" is a valid result. Update specs/EXECUTION-TRACKER.md §D1 when done.
