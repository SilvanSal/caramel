# Caramel Startup Strategy Notes

_Internal/private strategy memo. Do not copy this file into public repos, course repos, demos, pitch materials, or sanitized IfcOracle artifacts without rewriting it for that audience._

## Core Position

Caramel should be treated as a startup-grade private truth layer for hard-domain coding agents, not as an open-source workflow framework.

**Sharpened competitive thesis:** "KG + coding agent" is becoming obvious. Caramel's moat is not having a graph; it is the private warrant engine that decides what a coding agent may rely on, routes only eligible claims, and mechanically checks whether the diff honored them.

The strongest version of the company is not "another agentic pipeline." It is:

> The managed knowledge-control layer that makes AI coding agents safe enough to use in hard domains.

The ambition should be Base44-level in spirit: ship incredibly fast, make the first experience feel obvious and magical, and turn a messy technical workflow into a product that feels inevitable. The window is short. Agentic coding infrastructure, knowledge graphs, and verified memory are converging quickly; caramel must prove its unique warrant layer before the category hardens around someone else's language.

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

## Human Trust Boundary

Caramel should be candid about where automation ends. Complex spreadsheets, nested tables, scans, diagrams, ambiguous locators, conflicting evidence, and safety-critical judgments may still need human checking. The product promise is not "AI understands every file"; it is "the system makes uncertainty visible and refuses to launder hard cases into fake certainty."

This is strategic, not cosmetic. In hard domains, knowing when a human must check the source is part of trust and part of the moat.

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

## Defensibility Thesis

Be honest: the high-level idea is not impossible to copy.

"Map domain knowledge into an ontology for coding agents" is technically understandable once stated. A strong team with Neo4j, LangGraph, codebase indexing, LLM judges, and good engineers could reproduce a visible approximation. The defensibility is therefore not the existence of a graph, schema, or prompt chain. The defensibility has to come from execution speed, product sharpness, private data accumulation, benchmark proof, and trust earned in a narrow hard-domain wedge.

### What Is Copyable

Competitors can copy these quickly once the category is obvious:

- a graph of sources, claims, and code artifacts
- YAML/Markdown schemas
- simple citation requirements
- graph traversal over dependencies
- Neo4j/GraphRAG-backed retrieval
- LLM entailment prompts
- a dashboard showing evidence and claims
- a generic "verified knowledge for agents" slogan
- a basic code annotation convention

None of that should be treated as the moat. If caramel exposes only those ideas, the product becomes a feature that a larger agent platform can absorb.

### What Is Harder To Copy

The harder part is the integrated operating system around warranted code generation:

- a tuned atomic-claim authoring discipline that creates useful claims without drowning users in ontology work
- passage-to-claim entailment adjudication that is strict enough to matter but cheap enough to run
- deterministic confidence derivation that users trust because it is explainable
- contradiction, dirty, stale, and superseded lifecycle semantics that actually propagate through tasks
- slice routing that gives agents just enough knowledge, not a graph-browsing playground
- code/test obligation mapping that turns claims into implementation pressure
- cite-or-flag enforcement that works on real diffs without creating intolerable friction
- non-vacuity checks that catch tests which pass for the wrong reason
- expert promotion/downgrade workflows that domain people can use without becoming schema mechanics
- saved audit reports that make a domain expert say "yes, this is reviewable"
- benchmark corpora of known hard-domain traps, with before/after evidence
- private accumulated project/domain memory from real use

These are not individually impossible. The defense is that they are painful to combine, tune, benchmark, and package into a product that feels fast instead of bureaucratic.

### Compounding Assets

The company should deliberately build assets that improve with use and are not fully visible from the outside:

1. **Trap corpus:** hard-domain examples where generic agents write plausible but wrong code.
2. **Adjudicated entailment data:** passage/claim/verdict examples, including edge cases and rejected claims.
3. **Domain packs:** curated claims, source locators, assumptions, tests, and failure modes for narrow verticals.
4. **Gate telemetry:** where agents invent domain logic, where gates false-block, and where reviewers override.
5. **Expert-reviewed memory:** customer/project-specific findings that compound privately.
6. **Non-vacuity library:** known-bad mutants, ablations, and invariants for recurring domain patterns.
7. **Route-packet design data:** examples of how much context is enough for coding without graph overreach.
8. **Trust UX:** language, audit formats, and review flows that domain experts actually understand.

These assets matter more than the schema diagram.

### Why Speed Matters

The current window is short because adjacent systems are converging:

- Neo4j makes graph-backed agents easy.
- Prometheus-style systems make codebase KGs normal.
- ElephantBroker/Kumiho-style systems make verifiable memory a research category.
- TechGraphRAG-style systems make evidence-scored technical research normal.
- Claude Code, Codex, and agent loops make long-running coding automation mainstream.

If caramel moves slowly, a larger platform can add a shallow "verified claims" layer and define the language of the category first. The answer is not secrecy alone. The answer is to ship the narrow proof fast: one hard-domain bug prevented, one gate that bites, one benchmark delta that is difficult to dismiss.

### Defensibility Strategy

1. **Stay private on machinery:** do not publish the full ontology, router, gate, extraction prompts, entailment adjudication details, benchmark harness, or accumulated memory.
2. **Be public only on proof:** publish demos, benchmark deltas, and narrow audit screenshots when they are strong enough.
3. **Own a narrow wedge first:** "verified domain-code gate for AI coding agents" beats generic GraphRAG, generic memory, or generic workflow.
4. **Make the demo magical:** five minutes, same agent, same task, wrong without caramel, caught with caramel.
5. **Benchmark brutally:** vanilla/prose/atomic/caramel arms; silent-domain-error rate is the key metric.
6. **Integrate, do not replace:** run under Claude Code, Codex, CI, GitHub PRs, and later Neo4j if useful.
7. **Hide provider recipe:** sell "Caramel Managed" verification/research, not a visible bundle of known APIs.
8. **Accumulate private memory:** the SaaS product should get stickier as it reviews more code and claims.
9. **Keep human trust explicit:** human-check escalation is part of the trust model, not a disclaimer.
10. **Build category language:** keep repeating the sharp distinction: connected knowledge is not warranted knowledge.

### Honest Risk

The idea may be less original than the product needs to be. That is acceptable only if execution is unusually good. A technically decent clone can appear once the category is legible. Caramel therefore needs to become defensible through speed, proof, data, domain trust, and product feel before the architecture becomes obvious to everyone.

Short version:

> The ontology is copyable. The compounding warrant engine, benchmark corpus, private domain memory, expert trust workflow, and five-minute product experience are the defense.

## Shipping Roadmap

This roadmap is product-facing. The technical phase plan lives in `specs/knowledge-core/phase-plan.md`; this section answers when caramel should be able to do specific things, what evidence must exist, and what is required to compete seriously.

### Roadmap Principle

Ship in proof layers, not feature layers.

Ship fast, but do not ship fake confidence. The right tempo is aggressive on product loops and conservative on epistemic claims.

The first credible product is not a full research pipeline. It is a hard, fast, embarrassing-to-ignore demo that proves:

> Same agent, same task, same repo. Without caramel: plausible domain-wrong code. With caramel: verified route packet, generated tests/invariants, and a gate that catches or prevents the silent error.

Every milestone should strengthen one of these proof surfaces:

- **Correctness:** fewer domain-wrong implementations.
- **Attribution:** every domain decision traces to a claim/source or explicit assumption.
- **Non-vacuity:** tests/invariants actually fail on known-bad code.
- **Staleness:** dirty, contradicted, or superseded claims are not routed.
- **Human-check clarity:** difficult parsing and expert-judgment cases are surfaced, not laundered into green checks.
- **Adoption:** the demo runs in minutes, not hours.
- **Privacy:** users see packets and verdicts, not the full ontology engine.

### Stage 0: Private Spine And Demo Corpus

**Target:** immediate pre-alpha.

**Capability:** caramel can validate a tiny curated evidence pack and show the before/after magic manually.

Must exist:

- 3-5 source excerpts stored locally with excerpt hashes.
- 3-8 atomic findings covering one real hard-domain trap.
- one deliberately wrong baseline implementation.
- one corrected implementation.
- one invariant/test that fails on the wrong version and passes on the corrected version.
- one audit note explaining which claim prevented the error.
- one deliberately difficult-source example showing that caramel does not overclaim on hard parsing.

Benchmark/evidence:

- manual before/after demo with the same coding agent and task.
- wall-clock demo target: under 5 minutes once the corpus is prepared.
- no claim of automation yet; the point is proving the shape of value.

Do not build yet:

- hosted app
- full research ingestion
- generic graph database backend
- broad dashboard
- public SDK

Exit criterion:

> A skeptical engineer sees one silent domain bug caught by the warrant layer and understands the product in under five minutes.

### Stage 1: Local Deterministic Core

**Target:** v0.1 private CLI.

**Capability:** `caramel validate` and `caramel gate verify` enforce FINDINGS-SPEC validity, confidence derivation, source hash floors, non-vacuity obligations, and verified eligibility offline.

Maps to:

- P1 in `specs/knowledge-core/phase-plan.md`

Must exist:

- full pydantic schema for FINDINGS-SPEC v0.2.
- deterministic confidence derivation with `K_high=2`.
- local excerpt hash recomputation.
- structural validators for evidence, assumptions, entailment verdicts, and verifiability.
- atomicity check.
- non-vacuity required for invariant/constraint claims.
- `verified` checklist gate.
- golden-case corpus.

Benchmark/evidence:

- P1 golden cases pass.
- 1000-finding synthetic validation under 2 seconds.
- zero network and zero LLM calls in Tier-1.
- tests prove wrong stored confidence is rejected.
- tests prove rationale-only non-vacuity is visibly escalated for review.
- tests prove difficult-source findings can force human-check status without blocking unrelated deterministic validation.

Why it matters:

> This is the smallest private artifact that proves caramel is not a prompt. It has a deterministic trust floor.

### Stage 2: Routing And Staleness

**Target:** v0.2 private CLI.

**Capability:** `caramel route --slice <manifest>` returns only verified, eligible, slice-relevant claims; `caramel propagate` dirties dependents when support changes.

Maps to:

- P2 in `specs/knowledge-core/phase-plan.md`

Must exist:

- typed dependency graph over finding edges.
- generative vs invariant route sets.
- flagged dirty/unverified claims surfaced, not silently hidden.
- JTMS-style propagation for disputed, superseded, red-integrity, and retracted evidence.
- cycle rejection.
- byte-identical deterministic route output for identical inputs.

Benchmark/evidence:

- closure-router tests pass.
- JTMS tests pass.
- stale-evidence golden case passes.
- route and propagate on 1000 findings under 1 second each.
- benchmark one "stale claim" scenario where vanilla/context-only agent uses outdated knowledge but caramel refuses to route it.

Why it matters:

> This is where caramel becomes a knowledge-control layer instead of a validator.

### Stage 3: Cite-Or-Flag Code Gate

**Target:** v0.3 private CLI and first usable internal product.

**Capability:** `caramel gate cite-or-flag <diff-or-paths>` blocks changed domain logic that lacks an eligible claim citation or an explicit assumption flag.

Maps to:

- P3 in `specs/knowledge-core/phase-plan.md`

Must exist:

- declared domain-critical symbols via manifest/annotation/touched refs.
- `implements` / `implemented_by` enforcement.
- dirty/disputed finding references block.
- machine-readable gate verdict.
- review notes for honor-verdict signals.
- CI-friendly exit codes.

Benchmark/evidence:

- uncited domain-symbol test fails.
- dirty-finding implementation test fails.
- cited verified implementation passes.
- no hidden semantic scanner in v1; domain-critical scope is declared.
- run the full magic demo end-to-end with a real coding agent and a real diff.

Why it matters:

> This is the first product-shaped version. The gate is the hard edge users can understand.

### Stage 4: Semantic Judge Proposals

**Target:** v0.4 private beta.

**Capability:** local or BYOK judges propose passage-to-claim entailment verdicts and draft contradiction links, but deterministic gates remain the authority.

Maps to:

- P4 in `specs/knowledge-core/phase-plan.md`

Must exist:

- judge backend abstraction.
- local Ollama path at zero paid external cost.
- entailment proposal writer.
- schema-valid judge outputs.
- graceful degradation when no judge is configured.
- contradiction proposals never auto-confirm.
- human-check escalation for low parser confidence, ambiguous locators, and subtle table/spreadsheet/PDF evidence.

Benchmark/evidence:

- NLI mini-set agreement target at least 0.75.
- malformed judge output rejection.
- no judge path still validates deterministic floors.
- compare judge-assisted authoring speed against manual authoring on the demo corpus.

Why it matters:

> This makes the workflow less manual without weakening the deterministic trust boundary.

### Stage 5: Benchmark-Grade Proof

**Target:** private beta credibility package.

**Capability:** caramel can run against an adversarial benchmark suite and produce numbers that make the market take it seriously.

Must exist:

- SciCode integration or a comparable hard-domain coding benchmark harness.
- caramel-specific adversarial trap set.
- vanilla/prose/atomic/caramel comparison arms.
- cost, latency, and pass-rate tracking.
- non-vacuity checks for generated tests.
- saved audit reports for every benchmark run.

Minimum benchmark arms:

1. **Vanilla agent:** task plus repo only.
2. **Prose context:** task plus unstructured research summary.
3. **Atomic findings only:** task plus findings without gate.
4. **Caramel route + gate:** task plus routed claims, generated tests/invariants, cite-or-flag gate.

Metrics:

- domain-correct pass rate.
- compile/test pass rate.
- silent-domain-error rate.
- uncited-domain-logic rate.
- stale-claim-use rate.
- human-check precision: how often the human-check flag catches genuinely difficult/ambiguous cases.
- human-check burden: how often the system escalates cases a user considers obvious.
- assumption disclosure rate.
- cost per solved task.
- wall-clock time per solved task.
- reviewer minutes saved.

Targets before external pitching:

- caramel beats vanilla and prose on silent-domain-error rate by a visible margin.
- caramel reduces uncited-domain-logic to near zero on declared critical surfaces.
- false-block rate is low enough that a serious developer would keep the gate on.
- benchmark run is reproducible from a clean checkout.
- audit report is legible to a domain expert.

Why it matters:

> Big players can copy a diagram. They cannot easily fake a ruthless benchmark corpus plus repeatable audit evidence.

### Stage 6: Private Alpha With One Wedge Domain

**Target:** first external users under tight trust.

**Capability:** one domain user can bring a small repo/task, get a route packet and gate verdict, and understand what caramel caught.

Best initial wedge:

- scientific computing or pharmacometrics-style code if domain expertise is available.
- construction compliance remains useful as a separate validation bed, but should not expose caramel internals through course artifacts.

Must exist:

- onboarding script or closed hosted flow.
- private project knowledge store.
- narrow task packet API.
- CI gate integration.
- audit report export.
- safe failure modes and clear review-required states.

Alpha success criteria:

- at least 3 real tasks run end-to-end.
- at least 1 meaningful domain issue caught or forced into explicit assumption.
- user can explain the value without seeing the ontology internals.
- setup takes under 30 minutes with help, under 10 minutes once packaged.

### Stage 7: Managed Product

**Target:** serious startup v1.

**Capability:** hosted or closed-source managed caramel runs as the private warrant layer for hard-domain coding teams.

Must exist:

- managed evidence/claim store.
- private project memory.
- team audit dashboard.
- subscription covering research/evidence costs.
- "Caramel Managed" provider abstraction.
- enterprise/privacy mode.
- domain pack lifecycle.
- benchmark report generation.
- integration with Claude Code, Codex, GitHub PRs, and CI.

Do expose:

- route packets
- citations
- explicit assumptions
- gate verdicts
- audit reports
- benchmark summaries

Do not expose:

- full ontology schema
- internal routing graph
- extraction prompts
- entailment adjudication machinery
- contradiction propagation details
- benchmark harness internals
- provider recipe
- accumulated private memory

### What It Takes To Play With The Big Boys

Caramel cannot win by looking like a nicer agent workflow. It needs a proof package that a senior engineer, domain expert, and investor can all understand.

Required assets:

1. **Five-minute magic demo:** one hard-domain silent bug prevented.
2. **Ruthless benchmark:** vanilla/prose/atomic/caramel arms, repeatable results, saved audits.
3. **Tiny but hard gate:** cite-or-flag works on real diffs and is annoying only when it should be.
4. **Private memory compounding:** repeated work gets better because the project knowledge base grows.
5. **Expert trust path:** domain experts can promote/downgrade claims without becoming YAML mechanics.
6. **Low-friction integration:** works with existing coding agents rather than asking users to switch religions.
7. **Cost story:** managed credits hide provider complexity; local deterministic tiers keep routine checks cheap.
8. **Security/IP story:** users see packets and reports, not the full engine.
9. **Category clarity:** "verified domain-code gate for AI coding agents," not generic GraphRAG, not generic workflow, not generic memory.
10. **Founder fluency:** the founder can explain the ontology, gates, benchmarks, and tradeoffs from first principles.

The company should not seek broad adoption before these are true. Broad launch without benchmark proof would make caramel look like another framework. Private alpha with sharp proof is stronger.

### Kill Or Pivot Signals

Pause and rethink if:

- route packets do not improve correctness over a well-written prose context.
- the gate blocks too much legitimate work.
- source-entailment remains too manual to scale.
- domain experts cannot understand or trust the audit report.
- the benchmark advantage disappears with frontier model upgrades.
- users value the workflow only as documentation, not as a safety/correctness layer.

Do not pivot just because:

- the local v1 feels small.
- competitors use graph databases.
- the first demo corpus is tiny.
- Tier-3 judges are imperfect.
- the product starts as a gate rather than a full autonomous research system.

### Founder Learning Phase

The founder needs a short, deliberate learning phase before broader pitching or architecture delegation.

Goal:

> Be able to explain caramel from first principles: why claim atomization exists, why source hashes are insufficient, how entailment differs from retrieval, why routing matters, what the gate actually checks, and where humans must remain in the loop.

Curriculum:

1. FINDINGS-SPEC basics: findings, sources, evidence, status, confidence, assumptions.
2. Evidence mechanics: excerpt hashes, locators, local material, parser limits, difficult files.
3. Entailment: why "source contains related text" is weaker than "source supports this claim."
4. Confidence derivation: why confidence is computed, not self-reported.
5. Routing: generative vs invariant route packets, slice eligibility, dirty/flagged claims.
6. Gates: `verified`, cite-or-flag, non-vacuity, stale-use prevention.
7. Benchmarks: vanilla/prose/atomic/caramel arms, silent-domain-error rate, false-block rate.
8. Product strategy: what is exposed, what stays private, why the magic demo matters.

Format:

- one teaching session per concept cluster
- examples before abstractions
- small exercises where the founder classifies claims, spots bad evidence, and predicts gate outcomes
- final test: founder gives the five-minute caramel pitch and answers skeptical technical questions

This is not procrastination. It is founder leverage. The product cannot be sold, scoped, or defended well if the founder cannot explain the trust model without leaning on an agent.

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
