# Caramel Startup Strategy Notes

_Internal/private strategy memo. Do not copy this file into public repos, course repos, demos, pitch materials, or sanitized IfcOracle artifacts without rewriting it for that audience._

## Core Position

Caramel should be treated as a startup-grade private truth layer for hard-domain coding agents, not as an open-source workflow framework.

**Sharpened competitive thesis:** "KG + coding agent" is becoming obvious. Caramel's moat is not having a graph; it is the private warrant engine that decides what a coding agent may rely on, routes only eligible claims, and mechanically checks whether the diff honored them.

The strongest version of the company is not "another agentic pipeline." It is:

> The managed knowledge-control layer that makes AI coding agents safe enough to use in hard domains.

That means caramel's defensible asset is not the chat interface, the agent loop, markdown files, or a LangGraph-style orchestrator. Those are reproducible. The defensible asset is the integrated system of:

- domain evidence ingestion
- atomic claim extraction
- source-entailment validation
- contradiction and stale-evidence lifecycle
- per-slice routing
- cite-or-flag gating
- code/test obligation mapping
- project/domain memory
- benchmark and audit infrastructure
- customer-specific accumulated knowledge

## Base44 / Lovable Analogy

Base44 and Lovable are useful analogies at the pattern level:

- They do not win because "an LLM writes code" is impossible to copy.
- They win by packaging a messy chain of planning, code generation, backend, auth, deployment, repair, hosting, and iteration into one magical product surface.
- Users see the generated app and the outcome; they do not see the internal planner, heuristics, evals, routing, infra, repair loops, or telemetry.

Caramel's analogous move:

- Users and coding agents should see narrow task packets, generated code/tests, citations, assumptions, and audit verdicts.
- They should not see the full ontology, extraction prompts, routing graph, entailment machinery, contradiction propagation, benchmark harness, or orchestration strategy.

Base44's magic moment:

> Describe an app; minutes later, you have a working product.

Caramel's magic moment:

> Give a coding agent a hard-domain task; caramel turns messy evidence into verified, slice-relevant knowledge that makes the agent stop hallucinating domain logic.

Concrete demo shape:

1. Run the same coding agent on a hard-domain task without caramel.
2. It produces plausible code that compiles but bakes in a wrong domain premise.
3. Run with caramel.
4. Caramel validates/loads atomic findings, routes only relevant verified claims, flags assumptions, and requires citations.
5. The agent writes code/tests against those claims.
6. The gate catches uncited or dirty domain logic.
7. The diff and audit report show the silent wrong answer was prevented.

The emotional reaction should be:

> This is not another agent workflow. This is the missing truth layer.

## Product Boundary

The agent should consume outputs of the ontology, not the ontology itself.

Expose:

- selected verified claims
- citations and locators
- visible assumptions
- flagged dirty/disputed claims
- generated code/tests
- gate verdicts
- audit reports

Keep private:

- ontology schema internals
- extraction and claim-splitting prompts
- evidence ranking and source-selection heuristics
- entailment adjudication machinery
- route graph logic
- contradiction propagation details
- benchmark/eval harness
- model orchestration
- project memory/indexing strategy
- customer-specific accumulated knowledge

If the full ontology is shown directly to the coding agent or user, a serious competitor can reconstruct too much. The product should provide narrow, task-specific packets and accept code/diff outputs for checking.

## V2 Moat To Establish

The competitive landscape is now clearly moving toward "knowledge graph plus coding agent." That phrase is not defensible by itself. DomAgent, Prometheus, RepoDoc, Neo4j GraphRAG, formal-verification KGs, and grounded-document coding workflows all show that graph-backed retrieval, memory, and workflow enforcement are becoming normal.

Caramel's tight moat should therefore be:

> A private warrant engine that turns external domain evidence into atomic, status-aware claims, routes only eligible claims into coding tasks, and mechanically gates whether the resulting diff honored them.

That moat is specific enough to be buildable and hard enough that generic agent frameworks will usually skip it.

### What Must Become Excellent

1. **Atomic claim extraction:** split messy sources into minimal domain claims with stable IDs, scopes, units, modalities, assumptions, and applicability conditions. Do not let the ontology drift into arbitrary entity/relation triples.
2. **Local source entailment:** every verified claim must point to a stored passage/excerpt hash and an adjudicated entailment verdict. Retrieval provenance is not enough.
3. **Confidence basis:** confidence must be derived from evidence quality, agreement/contradiction, source type, recency, and adjudication status, not from embedding similarity or model confidence.
4. **Contradiction and stale lifecycle:** claims need explicit states such as `verified`, `partial`, `contradict`, `assumption`, `dirty`, and `superseded`, plus propagation rules when source evidence changes.
5. **Slice eligibility:** route packets should contain only claims that are relevant, allowed, and current for the specific code slice. The agent should never browse the full private ontology.
6. **Code/test obligation mapping:** domain claims must compile into obligations: invariants, tests, assertions, validation cases, parameter constraints, forbidden assumptions, or review flags.
7. **Cite-or-flag gate:** changed domain logic must cite eligible claims or be flagged. This is the product's hard edge.
8. **Non-vacuity checks:** generated tests and invariants must fail against a known-bad or ablated implementation when feasible. Passing tests alone are not proof.
9. **Stale-use prevention:** the gate must catch diffs that rely on claims that were valid at route time but became dirty, contradicted, or superseded before merge.
10. **Expert promotion path:** human/domain-expert review should promote, downgrade, or retire claims without rewriting the whole graph by hand.
11. **Private project memory:** customer-specific claims, adjudications, failure cases, and route history should compound privately. This is the sticky SaaS asset.
12. **Benchmark proof:** the company needs adversarial demos where vanilla agents produce plausible domain-wrong code and caramel prevents or flags it.

### V1 Versus V2 Boundary

V1 should stay brutally small:

- files as source of truth
- in-memory typed graph
- small FINDINGS-SPEC
- validator/router/gate CLI or service
- one hard-domain magic demo
- cite-or-flag on changed domain logic
- mechanical non-vacuity where feasible

V2 should deepen the warrant engine, not broaden into a generic agent platform:

- stronger claim atomization and adjudication
- contradiction/retraction propagation
- codebase graph integration for impact analysis
- managed backend graph storage if needed
- cross-project domain memory
- domain-pack lifecycle
- team/audit dashboard
- provider orchestration hidden behind "Caramel Managed"
- enterprise export/import without exposing the internal ontology

### The Seven-Question Competitive Test

When evaluating competitors, ask:

1. Is the domain claim atomically stated?
2. Is it entailed by a specific locally stored source passage?
3. Is its confidence basis evidence-derived?
4. Does it track dirty, stale, contradicted, assumption-only, and superseded states?
5. Is it routed only when eligible for the current slice?
6. Does it impose a concrete code/test obligation?
7. Does a gate mechanically check whether the diff cited or satisfied that obligation?

If yes, the competitor is in caramel's core market. If no, it is probably a retrieval layer, memory layer, workflow layer, code graph, or integration partner.

### Moat Ranking

Most defensible:

- private accumulated project/domain memory
- benchmark corpus of known domain traps
- entailment and contradiction adjudication data
- route/gate telemetry across real coding tasks
- expert-reviewed domain packs
- polished magic demo and enterprise trust/audit surface

Less defensible:

- markdown files
- graph database choice
- LangGraph-style orchestration
- generic agent loops
- simple citation requirements
- high-level ontology diagrams

The v2 rule is simple: do not add ceremony unless it makes one of the seven warrant questions harder to fake.

## Hosted / Managed Default

For a startup-first path, caramel should not default to a fully local open protocol.

Prefer:

- managed service or closed-source CLI/service
- server-side knowledge graph / evidence store
- user repo contains only lightweight annotations/manifests
- agents receive scoped task packets
- gate returns pass/fail/audit

This keeps the durable truth engine and its learned project memory private.

Possible product flow:

1. User connects repo or uploads task/context.
2. Caramel builds/stores a private project knowledge graph.
3. User starts a coding task.
4. Caramel routes a narrow verified task packet.
5. Coding agent writes code/tests.
6. Caramel gate checks the diff.
7. Audit report records cited claims, assumptions, stale evidence, and open risks.

## Provider/IP Boundary

Do not make the default onboarding "bring your FutureHouse/Kosmos/PaperQA2 key."

That leaks architecture by implying caramel is a wrapper around known research backends. Even if the actual value is elsewhere, the perception weakens defensibility.

Default product model:

- subscription includes caramel-managed research/evidence credits
- provider mix stays hidden behind "Caramel Managed"
- users buy verified knowledge packs, audit reports, and safer coding workflows, not a research-backend wrapper

Enterprise/BYOK model:

- allow "Organization Managed" research backend for compliance/privacy
- expose generic backend categories, not specific recipe names by default
- support institution-provided credits for academics without making FutureHouse/Kosmos the headline

Suggested UI wording:

```text
Research backend:
- Caramel Managed
- Organization Managed
```

Avoid:

```text
FutureHouse API key
Kosmos API key
PaperQA2 backend
```

## Claude Code Loops And Persistent Agents

Persistent loops and background coding agents increase caramel's urgency, but they do not change the moat.

If many agents run overnight, the core problem becomes:

- what is each agent allowed to rely on?
- what evidence changed since the loop began?
- what assumptions did it introduce?
- what claims became dirty, disputed, or superseded?
- what did the final diff cite?

Caramel should not become a loops framework. Claude Code, Superpowers, and similar hosts can own orchestration.

Caramel should be the knowledge-control layer underneath loops:

```text
caramel route --loop <task-or-slice>
caramel propagate --since <git-sha>
caramel gate --diff <changed-files>
```

The strategic point:

> Loops make stale or ungrounded knowledge more dangerous. That makes caramel more valuable.

## Public / Private Strategy

Given the goal of building a strong startup, do not publish the full caramel ontology, validator, router, or gate architecture publicly now.

Do not open:

- FINDINGS-SPEC implementation details beyond what is necessary for demos
- validator/router/gate internals
- entailment mechanism
- project memory design
- benchmark harness
- domain packs
- provider orchestration
- customer workflows

Potentially public later:

- carefully staged demo videos
- benchmark results
- narrow hosted examples
- a very thin SDK/API client
- generic Jacquard-style workflow tooling, if separated from caramel

The public story can be:

> Caramel makes coding agents safer in hard domains by supplying verified, cite-backed task knowledge and auditing whether generated code honors it.

The private reality remains:

> Caramel owns the knowledge-code ontology and the machinery that builds, validates, routes, invalidates, and audits that knowledge.

## Jacquard Strategy

Current Jacquard should remain private.

Reason: the current Jacquard is entangled with private strategy, caramel, research workflows, and the way the private engine is built.

A sanitized public Jacquard may make sense later, comparable to Superpowers, but only as a generic workflow product:

- staged files
- planning and review loops
- TDD discipline
- handoff files
- hooks
- generic role skills
- local developer workflow

It should not include:

- caramel ontology
- source-entailment validation
- route/gate internals
- benchmark harness
- domain research machinery
- startup strategy

Short version:

1. Keep current Jacquard private now.
2. Later publish a narrowed Jacquard if it helps distribution.
3. Never ship the private ontology/verification/routing moat as part of Jacquard.

## IfcOracle Relationship

IfcOracle and caramel share architectural instincts, but they should remain distinct.

IfcOracle:

- vertical construction-compliance product/course artifact
- input: regulation plus IFC/BIM model
- output: compliance verdict/result sheet
- truth source: expert oracle cases and deterministic checks
- runtime: no LLM on verdict path
- moat: domain workflow, oracle cases, IFC representation, regulatory audit

Caramel:

- horizontal/private infrastructure layer for hard-domain coding agents
- input: sources/research plus coding task/repo slice
- output: verified knowledge packet, code/test obligations, gate verdict
- truth source: source entailment, contradiction lifecycle, confidence basis
- runtime: controls what coding agents may rely on
- moat: knowledge-code ontology, routing/gating, stale-evidence handling, project memory

Shared DNA:

- files as auditable state
- explicit trust tiers/status
- expert/human promotion
- no silent assumptions
- deterministic gates around LLM work
- provenance/citations
- separation of "what is true/required" from "how code implements it"

Boundary rule:

> IfcOracle can validate the market and provide domain lessons, but caramel code should not be copied from IfcOracle. Reimplement privately where needed.

## Sprint Target

Do not sprint toward a generic platform first.

Sprint toward a magic hard-domain demo:

> Same coding agent, same task, same repo slice. Without caramel: plausible wrong code. With caramel: verified claims, cited assumptions, generated tests, and a gate that catches the silent domain error.

Minimum viable magic:

- 3-5 source excerpts
- 1 known trap claim
- 3-8 atomic findings
- one routeable code slice
- one generated implementation
- one generated test/invariant
- one gate verdict
- one before/after comparison

The demo should be five minutes, not a multi-day pipeline. It can be hosted and closed-source.

## Business Model Direction

Best initial model:

- hosted subscription
- managed research/evidence credits
- private project knowledge base
- audit reports
- team/project memory
- domain packs as paid add-ons
- enterprise privacy/BYOK only as advanced option

Possible wedge markets:

- life-science / pharmacometrics coding
- scientific computing
- clinical scoring / medical rules
- construction compliance as a separate vertical
- regulated engineering workflows

The product should sell:

- fewer silent domain errors
- faster expert review
- traceable audit trails
- safer agentic coding
- institutional memory that compounds

It should not sell:

- a prompt
- an agent framework
- a markdown schema
- a wrapper around a research API

## Main Strategic Risks

1. **Ontology exposure risk:** if the full ontology and routing logic are visible, competitors can reconstruct too much.
2. **Wrapper perception risk:** if onboarding asks for named research-provider keys, users infer the architecture is commodity.
3. **Open-source leakage risk:** publishing the validator/router/gate too early may hand over the real moat.
4. **Demo complexity risk:** if the first demo takes hours/days, users will not feel magic.
5. **Vertical confusion risk:** IfcOracle and caramel share DNA but must not be presented as the same thing.
6. **Research-cost risk:** deep evidence validation can be expensive; hide provider details and package costs into managed plans.
7. **Trust overclaim risk:** "verified" must mean passed caramel's evidence/faithfulness gate, not absolute truth.

## Current Recommendation

For startup-first execution:

1. Keep caramel private.
2. Build a closed hosted/managed core.
3. Create a five-minute magic demo.
4. Keep IfcOracle as a separate vertical validation bed.
5. Sanitize any course/public repo aggressively.
6. Do not expose provider names or ontology internals by default.
7. Use public material for positioning and proof, not implementation disclosure.
