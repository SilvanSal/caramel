# Concept-from-Intent: Caramel (Jacquard v2)

_Agent A — Intent lens · Conception pass: 2026-06-13_
_Sources: `specs/intake-brief.md`, `specs/intake-qa.md`, `input/caramel.md`, `input/FINDINGS-SPEC.md`, `input/landscape-report.md`, `specs/research/domain.md`, `specs/constitution.md`_

---

## 1. Core concept (operator's picture)

The operator is building a coding pipeline — called caramel, codename for Jacquard v2 — whose single differentiating mechanism is a **knowledge layer of atomic, verified domain claims that acts as a context compiler**. The picture is: before any slice of domain code is generated, a routing computation identifies exactly which verified claims that slice depends on and injects only those into the coder's context; the coder must then either cite a claim or surface a visible assumption, making hallucination structurally detectable. The operator's mental model is not a general AI coding tool but a precision instrument for a specific class of hard-domain software (clinical scoring, signal processing, pharmacometrics, scientific computing) where LLMs produce code that compiles, passes generic tests, and is silently wrong. The operator believes every existing pipeline — Superpowers, GSD, Spec Kit, OpenSpec, BMAD — has solved the process and context-health layers but left the domain-correctness layer entirely untouched; that untouched layer is what caramel claims. The architecture is a two-mode pipeline (Mode A cold build, Mode B warm loop) over independently-invocable, reusable stage units. State lives entirely in markdown files on disk; no database, no server, no graph engine in core. The delivery vehicle is a local CLI in Python. The operator pictures Phase 1 as a thin, testable core (FINDINGS-SPEC schema + validator, dependency-closure routing CLI, stage skeletons) and future phases building the full two-mode pipeline, then a comprehension-first interface, then an ecosystem play. The roadmap is explicitly gated: Phase 0 (now a deferred benchmark, not a hard gate) measures whether the atomic-findings arm outperforms the prose-dump arm; only then does the thesis earn a headline.

---

## 2. What the operator wants and why (goal behind the goal)

**Immediate goal:** Ship a working v2 pipeline that builds hard-domain software without hallucinating the domain, with an empirically validated mechanism, in a form that is open-source, free to run locally (including with a local model), and composable as skills inside existing ecosystems (Superpowers, Spec Kit, vanilla Claude Code).

**Goal behind the goal:** The operator wants to own the *one layer no other pipeline has* — verified, routable, comprehensible domain knowledge — and prove empirically (via the ablation benchmark) that it pays, so adoption is evidence-driven rather than pitch-driven. Sources: `caramel.md §1`, `landscape-report.md §Synthesis`, `specs/constitution.md §Two value pillars`.

**Why it matters to the operator (the deeper why):**

1. **The correctness gap is real and dangerous.** The operator's own prior work (IfcOracle, Nemos) has produced ground-truth cases where the mechanism was needed. The SciCode and PKGPT evidence in the research confirms the failure mode is frequent, domain-crossing, and not caught by standard tests. The operator's concern is not abstract. Source: `caramel.md §1`, `domain.md §4.3-4.4`.

2. **Cost-democratization is the durability bet.** The operator explicitly frames the second value pillar as the argument that the thesis is *durable as base models improve*: the knowledge layer lets a cheaper model reach frontier-grade domain correctness, so the product does not bet against scaling — it bets that affordable access to frontier-grade domain correctness lags raw frontier capability. Source: `specs/constitution.md §Two value pillars`, `specs/intake-brief.md §Stated constraints`.

3. **Free for every user is a design commitment, not a marketing claim.** Apache-2.0, BYOK, v1 Ollama path, paid services off by default — these are non-negotiable constraints the operator hardcoded into the constitution. The operator sees a world where correctness is not gated behind frontier-API spend as the target state, and the tool must exemplify it. Source: `specs/constitution.md §Non-negotiable #8`.

4. **Composable outward, not a rival ecosystem.** The operator explicitly does not want to compete on orchestration — "Superpowers/GSD/Spec Kit won that." The strategy is to compose *inside* those ecosystems and win the one layer they cannot cheaply retrofit. Source: `caramel.md §5`, `landscape-report.md §Superpowers`.

---

## 3. Going-in assumptions (named, testable)

Each is tagged `[stated]` (explicit in operator materials) or `[inferred]` (present in structure, not in explicit text).

### A-01: The atomic-findings arm beats the prose-dump arm on domain code correctness [stated]
**Assumption:** The core-compiler thesis holds — that distilling domain knowledge into atomic, typed, dependency-linked findings and routing only the relevant subset to the coder produces meaningfully more correct code than delivering the same research as a prose dump. The entire product rationale depends on this. If arm (c) ≤ arm (b), the operator states: "drop the knowledge layer and ship structured research documents instead."
**Source:** `caramel.md §6`, `specs/constitution.md §Non-negotiable #6`, `specs/intake-qa.md §Q1`
**Testability:** The deferred SciCode-native ablation benchmark (Phase 0, demoted from gate) measures this directly on the 2D Ising / popPK domains.

### A-02: Dependency-closure over frontmatter is computationally tractable and sufficient for routing at core scale [stated]
**Assumption:** The routing mechanism — computing which findings a code slice depends on by traversing `depends_on` edges over YAML frontmatter — works without a graph database, without a running server, and without Graphify. At 10²–10³ nodes, plain file reads + a NetworkX in-memory graph at invocation time are sufficient. The graph engine (Appendix A) is explicitly deferred.
**Source:** `caramel.md §2`, `input/FINDINGS-SPEC.md §Why this needs no graph DB`, `specs/constitution.md §Tech-stack locks`
**Testability:** Phase 1 CLI delivery (`route` command) either performs acceptably at realistic project scale or doesn't. The operator has not specified what "acceptable" latency is.

### A-03: Atomic findings are authorable at the quality FINDINGS-SPEC requires, within practical operator effort [stated]
**Assumption:** The research engine (Stage 01, PaperQA2-backed) — and in the deferred benchmark, a human author working from FINDINGS-SPEC's quality rubric — can produce findings that meet the spec's requirements: atomic (one claim per file), evidence-backed with locators and excerpt hashes, correctly typed, with real `depends_on` edges. The distillation step is feasible and not prohibitively expensive in tokens, time, or expertise.
**Source:** `specs/intake-qa.md §Q4`, `caramel.md §11 §Distillation friction`, `input/FINDINGS-SPEC.md §Finding schema`
**Testability:** The benchmark's arm (c) quality rubric derivation, and the operator's experience hand-authoring IfcOracle findings, are the evidence base. The operator acknowledged "distillation friction" as a real cost.

### A-04: The "cite-or-flag" gate is enforceable at code-review time and resistant to gaming [stated]
**Assumption:** Requiring every domain-critical code unit to link to a finding (`implemented_by`) or a flagged `assumption` is mechanically checkable and creates a real correctness signal — not easily gamed by sloppy citations. The gate is auditable: each accepted feature traces to a build-time correctness/verifiability gain.
**Source:** `specs/constitution.md §Non-negotiable #2`, `caramel.md §1`, `specs/intake-brief.md §Stated constraints`
**Testability:** The gate validator can be written and its false-negative rate measured (does a developer gaming the gate with a shallow `implemented_by` link get caught?). The operator has not specified what "domain-critical" means operationally — the boundary between domain-critical and plumbing code is an open aspect.

### A-05: The knowledge layer is the differentiator that existing pipelines cannot cheaply retrofit [stated]
**Assumption:** The operator holds that FINDINGS-SPEC's bundle — atomic, status-lifecycled, locator-hashed claims + per-slice dependency-closure routing + cite-or-flag gate at code-generation time — is not something Superpowers, GSD, Spec Kit, or OpenSpec can add in a sprint. The landscape report states this explicitly: "what it cannot cheaply retrofit is the findings ontology, the routing closure, and the comprehension interface built on them."
**Source:** `landscape-report.md §Synthesis`, `caramel.md §13`, `specs/intake-brief.md §Referenced prior art`
**Testability:** Round-2 research found 2026 prior art (GROUNDING.md, nanopublications, Spec Kit Agents, Tessl) for individual mechanisms. The operator updated positioning to "first to *bundle* X for per-slice build-time grounding" rather than "no one has cite-or-flag." The bundle claim is defensible; the individual-mechanism claim was stale. Source: `domain.md §Implication 7`.

### A-06: Mode B (warm loop) is practical and will be the everyday product experience [stated]
**Assumption:** The pipeline's warm-loop mode — complaint-driven or ingest-driven partial stage re-execution over only the affected finding neighborhood — is the mode most users will actually use most of the time, not the cold build. The cold build is "the impressive demo and the regulated-greenfield case"; the warm loop is "the everyday product." This assumption anchors the Stage-reusability non-negotiable and the Mode B design.
**Source:** `caramel.md §4`, `specs/constitution.md §Non-negotiable #7`
**Testability:** Localization quality is the gating risk — the mini-eval (correction rate of LLM-driven localization over the finding index) measures whether "map vague complaint to the right neighborhood" is reliable enough to trust. The operator identified this as a "keystone risk." Source: `caramel.md §8`, `domain.md §6`.

### A-07: PaperQA2 (self-hosted, Apache-2.0) is the right research-engine substrate — build only the integration layer [stated after Round 3]
**Assumption:** The agentic retrieval, full-text ingestion, RCS reranking, and citation-traversal capabilities (research excellence items 1–4) are solved by integrating `paper-qa>=5` as a library. Stage 01 becomes a thin driver + FINDINGS-SPEC adapter, not a from-scratch research engine. The operator accepted this explicitly in Round 3.
**Source:** `domain.md §Implication 14`, `specs/intake-qa.md §Q9`, `specs/research/build-vs-integrate.md`
**Testability:** PaperQA2's LiteLLM-backed design must work acceptably on Claude (Sonnet-class model) at practical cost. The operator noted PaperQA2 requires "high-performing LLMs" (GPT-4-Turbo / Claude-Opus class) for full accuracy; Sonnet-class performance on FINDINGS-SPEC-quality output is not yet validated.

### A-08: Free + BYOK + Ollama path makes cost-democratization real from v1 [stated]
**Assumption:** A user with only a local Ollama model and no paid API keys can run the full pipeline end to end. This is the auditable version of the cost-democratization value pillar. LiteLLM-class abstraction is sufficient to make Claude-default and Ollama-local both first-class paths from day one, without significant per-path engineering divergence.
**Source:** `specs/constitution.md §Non-negotiable #8`, `specs/intake-brief.md §Stated constraints`
**Testability:** Phase 1 delivery includes the Ollama path. Practically, PaperQA2's stated need for high-performing LLMs creates tension here — the research stage's quality on a local 7B–34B model is unvalidated.

### A-09: Markdown-frontmatter (no RDF, no graph DB) is the right representation format at project scale [stated]
**Assumption:** FINDINGS-SPEC's choice of YAML frontmatter over RDF triples is correct: it is human-readable, git-versioned, agent-readable, and sufficient for dependency-closure computation. No OWL/SHACL/RDF toolchain is needed; NetworkX over frontmatter handles the graph queries. The ontology hard caps (6 node types, 6 edge types, 5 provenance kinds) are right-sized.
**Source:** `caramel.md §2`, `input/FINDINGS-SPEC.md §Why this needs no graph DB`, `specs/constitution.md §Non-negotiables`
**Testability:** Round-2 research engaged the nanopublications prior art (20 years of RDF-based atomic claims) and confirmed the markdown-over-RDF choice is informed and defensible — but noted the schema should explicitly borrow nanopubs' facet-separation and versioning/retraction semantics. Source: `domain.md §Implication 12`.

### A-10: The build-time payoff test is the right filter for every design decision [stated]
**Assumption:** Every feature is evaluated by: "does it make the next slice of domain code more correct, or cheaper for a human to verify, *at build time*?" Ship-time-only payoffs (audit, provenance, traceability) are demoted to byproducts. This filter prevents scope creep into an "audit/traceability product" (which the operator named as a recurring positioning drift risk).
**Source:** `caramel.md §1`, `specs/constitution.md §Non-negotiable #5`, `caramel.md §11 §Positioning drift`
**Testability:** The Appendix items (D: audit queries, E: knowledge-as-source headline) are gates for this filter. The tension is that the audit byproduct is exactly what regulated-domain customers may ask for first and pay for soonest — the operator is deliberately resisting that pull.

---

## 4. Examples and specifics the operator anchored on

| Operator's example / anchor | Centrality to mental model | Source |
|---|---|---|
| **PKGPT tobramycin V2 = 149 L** (silently 11x wrong, code ran and converged) | Very high — the prototypical instance of "silent domain failure" that the whole product addresses | `caramel.md §1`, `domain.md §4.4` |
| **IfcOracle** (built with Jacquard v1; operator has ground truth) | High — primary deferred-benchmark arm; v1-vs-v2 comparison; operator's own existence proof | `specs/intake-qa.md §Q2` |
| **Nemos** (built with vanilla Claude Code; arm-(a)-style baseline) | High — a ready-made no-knowledge-layer contrast the operator already owns | `specs/intake-qa.md §Q2` |
| **SciCode 2D Ising / Metropolis** (exact answer kT/J ≈ 2.269; public harness) | High — locked as the primary benchmark domain for the deferred ablation | `domain.md §Implication 11` |
| **Superpowers skills as the delivery mechanism** | High — operator decided caramel's research/knowledge stage ships as skills inside Superpowers, not as a rival | `landscape-report.md §Superpowers`, `caramel.md §5` |
| **GSD state-in-files principle** | High — most of the pipeline mechanics (state on disk, per-phase coordinators, atomic commits) are directly borrowed from GSD | `landscape-report.md §GSD`, `caramel.md §5` |
| **OpenSpec `changes/` state machine** | Medium — Mode B warm loop's change management is OpenSpec's model "nearly verbatim" | `landscape-report.md §OpenSpec` |
| **PaperQA2 nine-point research bar** | Medium — the research excellence standard is set by FutureHouse's architecture; Stage 01 integrates PaperQA2 as a library | `caramel.md §3`, `domain.md §Implication 14` |
| **FINDINGS-SPEC F-017 sepsis example** (AUROC 0.80, vitals window < 6h) | Medium — the worked example in the schema that illustrates what an atomic finding looks like in practice | `input/FINDINGS-SPEC.md` |
| **ContraCrow contradiction detection pattern** | Medium — adopted for FINDINGS-SPEC Level-3 (deferred); confirms that contradiction detection is not novel but that caramel's routing integration is | `caramel.md §3`, `domain.md §4.1` |
| **Tessl evidence-as-adoption-currency norm** | Medium — the "publish the ablation delta" stance is directly modeled on Tessl's benchmarking culture | `landscape-report.md §Tessl` |
| **BMAD as cautionary tale** | Lower — validates the multi-role agent instinct from v1 but primarily used negatively (ceremony tax = what not to become) | `landscape-report.md §BMAD` |

---

## 5. Open aspects (where the operator is uncertain or left things implicit)

**O-01: What counts as "domain-critical" at the code-unit level.** The cite-or-flag invariant requires every "domain-critical code unit" to link to a finding or flag an assumption. The boundary between domain-critical code (e.g., a threshold computation) and plumbing code (e.g., a file writer) is not formally defined. The operator used "function/module granularity" as the marker, but the practical judgment about which functions are domain-critical is left to the coder and reviewer. Source: `caramel.md §13`, `specs/constitution.md §Non-negotiable #2`.

**O-02: How the "distillation tax" is measured and managed.** The operator acknowledged distillation friction as a real cost (research prose → atomic findings) but did not specify what an acceptable token/time budget per finding is, or at what point the cost exceeds the correctness gain. This is the central operational risk the Phase 0 benchmark is supposed to measure — but the benchmark only tests correctness, not cost. Source: `caramel.md §11`.

**O-03: In-phase checkpoint design.** The blueprint explicitly defers this ("exactly which phases get in-phase checkpoints, and how they're declared and surfaced, is deferred — it needs its own design pass") while making "declared interaction, not improvised blocking" a non-negotiable. Q8 resolved this as a hardcoded pre/post checkpoint per stage in Phase 1, with the full design revisited in Phase 2. The mechanism remains undesigned at this stage. Source: `caramel.md §4`, `specs/intake-qa.md §Q8`.

**O-04: Research stage quality on local / cheaper models.** The operator committed to a v1 Ollama local path as a non-negotiable (non-negotiable #8), but PaperQA2 (the research engine substrate) is documented to require high-performing LLMs (GPT-4-Turbo / Claude-Opus class) for its accuracy guarantees. The tension between "free for every user including local Ollama" and "research stage at quality sufficient for FINDINGS-SPEC-valid findings" is unresolved. Source: `domain.md §4.1 (stated limitations)`, `specs/constitution.md §Non-negotiable #8`.

**O-05: Mode B localization reliability threshold.** The warm loop depends on LLM-driven localization ("map a vague complaint to the right finding neighborhood"). The operator named this as the "keystone risk" and assigned it a mini-eval (correction rate as the metric). What correction rate is "reliable enough to trust" is not specified — the threshold for go/no-go on Mode B is implicit. Source: `caramel.md §8`, `domain.md §6`.

**O-06: FINDINGS-SPEC evolution governance.** The spec is versioned and explicitly anti-maximalist (6/6/5 hard caps, usage-driven evolution), but the process for evolving the spec — who proposes changes, what evidence is required, how the caps are enforced — is not specified. The "stage-10 critique loop with evidence" mentioned in FINDINGS-SPEC is not part of Phase 1–3 design. Source: `input/FINDINGS-SPEC.md §Hard caps`.

**O-07: The comprehension interface (Part II) is entirely deferred.** Phase 3 is "Interface MVP," but the interface's design (tri-pane neighborhood view, phone vs. desktop modes, conversational navigation) is described in detail in `caramel.md §7-8` as a vision, not a spec. The operator has a clear picture of what it should feel like but has explicitly deferred it behind Part I proving out. The interface assumptions (that localization quality is good enough, that the finding-graph is navigable as local neighborhoods, that the "ask" affordance is useful) are untested.

---

## Operator's core assumptions (sharpest statement — for the adjudicator)

- **[A-01] The atomic-findings arm will beat the prose-dump arm on domain code correctness.** The entire product thesis rests on this. The operator treats it as a premise (supported by v1 experience and IfcOracle), not a hypothesis to be tested before building. The deferred SciCode benchmark is the first external validation; until it runs, the thesis is an accepted belief.

- **[A-05 + A-07] The moat is the bundle, and the bundle is buildable by integrating PaperQA2 + building only the verified-knowledge layer + per-slice routing + cite-or-flag gate.** The operator assumes (a) no existing system bundles all six mechanisms for per-slice build-time grounding, and (b) Stage 01 can be built as a thin PaperQA2 adapter rather than a from-scratch research engine — collapsing the research excellence scope dramatically. Both parts of this are assumed, not yet proven by build.

- **[A-04 + A-10] The build-time payoff test is sufficient to keep caramel from drifting into an audit/traceability product, and the cite-or-flag gate is strong enough to create a real correctness signal rather than a compliance ritual.** The operator believes the mechanical gates + the design test together prevent the positioning drift and prevent shallow citation gaming. These are design beliefs; the failure mode (agents gaming gates with sloppy citations, or users treating provenance as the product) is named but the mitigations are not tested at scale.
