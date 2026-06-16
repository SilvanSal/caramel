---
title: "Knowledge Preprocessing to Atomic Insights"
subtitle: "Working design note for staged literature extraction, atomic findings, and storage/indexing stack"
status: draft
created: 2026-06-14
project: caramel / domain-grounded code generation
source_inputs:
  - uploaded CONCEPTS.md
  - discussion with ChatGPT on 2026-06-14
canonical_store_recommendation: markdown_with_yaml_frontmatter
---

# Knowledge Preprocessing to Atomic Insights

## 1. Main concept in plain language

The core idea is to stop treating papers as the unit of knowledge.

Instead of asking an AI to reread many papers every time it needs to solve a scientific or technical problem, the system gradually builds a curated library of small, verified, traceable knowledge units.

Each unit should answer one question:

> What specific claim, assumption, constraint, definition, range, equation, failure mode, or contradiction do we now know?

These units are called **atomic findings**.

A good atomic finding is not just a summarized sentence. It has:

- a clear claim;
- a type, such as axiom, definition, empirical finding, assumption, equation, contradiction, or implementation constraint;
- source provenance;
- exact locator information where possible;
- confidence;
- status, such as active, pending review, superseded, or retracted;
- links to supporting, dependent, parent, and contradicting findings.

The goal is not merely retrieval. The goal is to create a reusable **epistemic memory** for domain-grounded software generation.

---

## 2. Why staged preprocessing is necessary

Atomic extraction should not begin by reading papers one by one and turning every interesting sentence into a finding.

That would produce a noisy flat database.

The better process is hierarchical:

```text
Domain understanding
  ↓
Project scope
  ↓
Research questions
  ↓
Paper clusters
  ↓
Single-paper extraction
  ↓
Cross-paper synthesis
  ↓
Atomic findings
  ↓
Routed context for downstream build tasks
```

The reason is simple: individual papers only make sense inside a domain map.

A paper can support one claim, contradict another, refine a definition, or only apply to a specific subpopulation or methodology. Without a hierarchy, the system cannot tell whether two findings truly contradict each other or just operate under different assumptions.

---

# 3. Recommended extraction phases

## Phase 0 — Domain orientation

Purpose: establish the basic language, physical/statistical assumptions, and non-negotiable concepts of the domain.

This phase answers:

- What are the core entities?
- What are the foundational equations?
- What assumptions are usually taken for granted?
- What quantities must remain physically or scientifically plausible?
- What mistakes would make an output silently wrong even if it compiles or runs?

Example outputs:

```yaml
id: axiom-volume-of-distribution
kind: axiom
domain: population-pharmacokinetics
claim: >
  Volume of distribution is an apparent volume relating amount of drug in the body
  to observed concentration, not necessarily a literal anatomical volume.
status: active
confidence: established
```

```yaml
id: axiom-ising-critical-temperature
kind: axiom
domain: statistical-physics
claim: >
  For the two-dimensional square-lattice Ising model, the exact critical point is
  approximately kT/J = 2.269, under the standard assumptions of the model.
status: active
confidence: established
```

### Output of Phase 0

A domain map containing:

- axioms;
- definitions;
- canonical equations;
- accepted ranges;
- common modeling assumptions;
- known invalid assumptions;
- common silent-failure modes.

---

## Phase 1 — Project-scope definition

Purpose: narrow the domain into the specific project slice.

For example:

```text
Clinical pharmacology
  → population pharmacokinetics
    → aminoglycoside dosing
      → tobramycin
        → V2, clearance, Bayesian dosing, renal impairment
```

This phase answers:

- What is the project actually trying to build or decide?
- Which part of the domain matters?
- Which domain areas are explicitly out of scope?
- Which concepts are needed downstream for implementation?
- Which quantities need numerical constraints?

### Output of Phase 1

A `scope.md` file for the project:

```yaml
id: scope-tobramycin-dosing
kind: project_scope
domain: population-pharmacokinetics
project: tobramycin-dosing
in_scope:
  - central volume estimates
  - clearance
  - renal function covariates
  - Bayesian dosing
  - adult vs neonatal applicability
out_of_scope:
  - non-aminoglycoside antibiotics
  - pharmacodynamic toxicity modeling unless needed for dosing constraints
```

---

## Phase 2 — Research-question decomposition

Purpose: turn a broad project into answerable synthesis questions.

The research question should become the basic unit of synthesis.

Examples:

```text
RQ-001: What physiological and model factors determine tobramycin V2?
RQ-002: What V2 ranges are plausible for the target population?
RQ-003: Which covariates materially change clearance estimates?
RQ-004: Which model assumptions cause silent but clinically meaningful errors?
RQ-005: Which papers disagree, and why?
```

This prevents blind extraction.

Instead of asking:

> What does this paper say?

ask:

> Which research question does this paper help answer?

### Output of Phase 2

A set of research-question files:

```yaml
id: rq-tobra-v2-plausibility
kind: research_question
project: tobramycin-dosing
question: >
  What central volume estimates are plausible for tobramycin in the target population,
  and under which model/population assumptions?
depends_on:
  - axiom-volume-of-distribution
  - concept-two-compartment-model
status: active
```

---

## Phase 3 — Source ingestion and paper metadata

Purpose: record each source before extracting findings.

For each paper, capture:

- title;
- authors;
- year;
- DOI or URL;
- domain;
- study type;
- population;
- methodology;
- model assumptions;
- known limitations;
- extraction status.

Example:

```yaml
id: paper-smith-2024-tobramycin-pk
kind: source_paper
title: "Example Tobramycin Population PK Study"
year: 2024
domain: population-pharmacokinetics
study_type: population_pk_model
population:
  - adult
  - renal_impairment
methods:
  - two_compartment_model
  - nonlinear_mixed_effects
status: ingested
```

### Important rule

Do not accept a paper's result as a finding until it has passed relevance and faithfulness checks.

Embedding similarity is not enough.

The system needs LLM or human reranking to determine whether the located passage actually supports the proposed finding.

---

## Phase 4 — Paper clustering

Purpose: group papers by methodology, population, model family, or claim family before atomizing.

Useful cluster types:

- same population;
- same drug/domain object;
- same equation/model;
- same benchmark task;
- same failure mode;
- same methodological school;
- same contradictory claim.

Example:

```text
Tobramycin V2 literature

Cluster A — Adult two-compartment population PK
  - paper-smith-2024
  - paper-lee-2022

Cluster B — Neonatal/pediatric PK
  - paper-garcia-2021
  - paper-khan-2023

Cluster C — Bayesian dosing implementations
  - paper-nguyen-2025
  - paper-chen-2020
```

This matters because a contradiction may be only apparent.

Example:

```text
Paper A: V2 ≈ 9 L
Paper B: V2 ≈ 15 L
```

This is not necessarily a true contradiction if Paper A studies adults and Paper B studies neonates, or if the models parameterize compartments differently.

### Output of Phase 4

A cluster file:

```yaml
id: cluster-tobra-v2-adult-two-compartment
kind: paper_cluster
project: tobramycin-dosing
research_question: rq-tobra-v2-plausibility
cluster_basis:
  - adult_population
  - two_compartment_model
  - central_volume_parameter
papers:
  - paper-smith-2024-tobramycin-pk
  - paper-lee-2022-aminoglycoside-pk
status: active
```

---

## Phase 5 — Single-paper extraction

Purpose: extract candidate claims from a paper without prematurely treating them as settled knowledge.

Candidate extraction should produce:

- direct claims;
- numerical ranges;
- equations;
- definitions;
- assumptions;
- limitations;
- failure modes;
- contradictions;
- implementation constraints.

Each candidate finding should be linked to the exact source locator.

Example:

```yaml
id: candidate-finding-tobra-v2-001
kind: candidate_finding
claim: >
  In the studied adult population, the estimated central volume parameter for
  tobramycin was within the low double-digit liter range.
source: paper-smith-2024-tobramycin-pk
locator:
  page: 7
  section: Results
faithfulness_status: pending
review_status: pending
```

### Important rule

At this stage, use `candidate_finding`, not `finding`.

A candidate becomes a verified atomic finding only after it is checked against:

- source text;
- domain axioms;
- project scope;
- relevant paper clusters;
- possible contradictions.

---

## Phase 6 — Cross-paper synthesis

Purpose: turn many paper-specific candidate findings into a smaller number of durable atomic insights.

This phase asks:

- Do several papers support the same claim?
- Are they actually measuring the same thing?
- Do differences come from population, model, methodology, or true disagreement?
- Is the claim project-relevant?
- Does the claim constrain downstream code or reasoning?
- Should this remain a paper-specific fact or become a synthesized finding?

Example transformation:

```text
Candidate findings:
  - Paper A reports V2 around X for adults.
  - Paper B reports V2 around Y for adults.
  - Paper C reports higher V2 for neonates.

Synthesized findings:
  - Adult and neonatal V2 ranges should not be mixed.
  - V2 plausibility checks must be population-specific.
  - A generic V2 prior is unsafe unless the target population is specified.
```

### Output of Phase 6

High-quality atomic findings.

---

## Phase 7 — Atomic finding creation

Purpose: store one stable insight per file.

Example:

```yaml
---
id: finding-tobra-v2-population-specific
kind: finding
type: empirical_constraint
domain: population-pharmacokinetics
project: tobramycin-dosing
research_question: rq-tobra-v2-plausibility
claim: >
  Tobramycin central volume estimates should be treated as population-specific;
  adult estimates should not be transferred directly to neonatal or substantially
  different patient populations without justification.
parents:
  - concept-volume-of-distribution
  - concept-two-compartment-model
depends_on:
  - axiom-volume-of-distribution
supported_by:
  - paper-smith-2024-tobramycin-pk
  - paper-garcia-2021-neonatal-tobramycin-pk
contested_by: []
contradicts: []
confidence: high
status: active
locators:
  - source: paper-smith-2024-tobramycin-pk
    page: 7
    section: Results
  - source: paper-garcia-2021-neonatal-tobramycin-pk
    page: 5
    section: Model parameters
excerpt_sha256: optional_or_required_by_source_policy
---

## Claim

Tobramycin central volume estimates should be treated as population-specific.
Adult estimates should not be transferred directly to neonatal or substantially
different patient populations without justification.

## Why it matters

A code-generation system can produce numerically plausible-looking output that
passes syntax and convergence checks while still using a physiologically implausible
or population-mismatched parameter.

## Implementation implication

Generated dosing/modeling code should require population metadata before applying
V2 priors or plausibility ranges.
```

---

## Phase 8 — Contradiction and uncertainty handling

Purpose: make uncertainty explicit instead of hiding it inside confident prose.

The system must support:

- supported findings;
- contested findings;
- draft contradiction edges;
- unresolved contradictions;
- assumptions;
- insufficient-information outputs.

Example:

```yaml
id: finding-routing-required-for-quality
kind: finding
type: architecture_claim
claim: >
  Per-slice routing is likely to improve quality over naive whole-dump retrieval,
  but it is no longer strictly required for feasibility given long-context models.
supported_by:
  - rp-domagent-2025
  - rp-spec-kit-agents-2026
contested_by:
  - rf-013-long-context-compression
confidence: medium
status: active
```

### Gate rule

A finding should not be marked as fully verified while unresolved draft contradiction edges exist.

---

## Phase 9 — Context compilation for downstream tasks

Purpose: retrieve the minimum sufficient knowledge needed for a build or reasoning task.

The context compiler should assemble:

- task-relevant findings;
- dependencies;
- parent concepts;
- source-backed constraints;
- active contradictions;
- assumptions;
- implementation warnings.

Example:

```text
Task: Generate simulation code for 2D Ising Metropolis benchmark.

Context compiler retrieves:
  - Ising model definition
  - lattice assumptions
  - Metropolis acceptance rule
  - critical temperature near kT/J ≈ 2.269
  - finite-size caveats
  - benchmark scoring expectations
  - known silent failure modes
```

The downstream agent should receive the relevant knowledge slice, not an entire literature dump.

---

# 4. Knowledge hierarchy

The knowledge base should be organized as a tree plus graph.

The tree gives human-readable structure:

```text
knowledge/
  domains/
    population-pharmacokinetics/
      axioms/
      concepts/
      equations/
      failure-modes/

  projects/
    tobramycin-dosing/
      scope.md
      research-questions/
      paper-clusters/
      synthesis/

  sources/
    papers/
      paper-smith-2024.md
      paper-garcia-2021.md

  findings/
    finding-tobra-v2-population-specific.md
    finding-clearance-renal-function.md

  indexes/
    graph.generated.json
    findings.generated.sqlite
    embeddings.generated/
```

The graph captures relationships:

```text
finding → depends_on → axiom
finding → parent → concept
finding → supported_by → paper
finding → contested_by → paper_or_finding
finding → contradicts → finding
finding → applies_to → project_scope
finding → constrains → implementation_task
```

---

# 5. Recommended tech stack

## 5.1 Canonical store: Markdown + YAML frontmatter

Recommendation: **start with linked markdown files as the source of truth.**

Why:

- readable by humans;
- editable by agents;
- versionable in Git;
- diffable;
- easy to review;
- portable;
- avoids premature database complexity;
- keeps knowledge inspectable rather than hidden behind application logic.

Markdown should store the canonical claims.

Databases should be generated views, not the place where truth is born.

Recommended principle:

```text
Humans and agents edit markdown.
Machines compile indexes from markdown.
```

---

## 5.2 Version control: Git

Git should track:

- finding creation;
- source changes;
- confidence upgrades/downgrades;
- contradiction edge additions;
- retractions;
- schema migrations.

This gives a lightweight audit trail before any heavy provenance system is needed.

---

## 5.3 Generated index: SQLite

Use SQLite for:

- full-text search;
- filtering by project/domain/status/confidence;
- joining findings to sources;
- storing edge tables;
- validating schema consistency;
- powering a local CLI or UI.

Suggested tables:

```text
findings
  id
  kind
  type
  title
  claim
  body
  domain
  project
  confidence
  status
  path

sources
  id
  title
  year
  doi
  path
  source_type

edges
  from_id
  to_id
  edge_type
  status

locators
  finding_id
  source_id
  page
  section
  quote_hash

research_questions
  id
  project
  question
  status
```

---

## 5.4 Analytics layer: DuckDB

Use DuckDB for analytical questions such as:

- Which areas have the most contested findings?
- Which papers support the most findings?
- Which findings are low-confidence but high-dependency?
- Which concepts have the largest downstream blast radius?
- Which projects rely on stale sources?

DuckDB is useful for research operations and quality dashboards.

---

## 5.5 Semantic retrieval: vector index

Use embeddings only as a retrieval accelerator.

Do not treat the vector database as canonical memory.

Correct division:

```text
Vector index:
  Finds semantically relevant candidates.

Markdown:
  Stores what is actually claimed and cited.

SQLite/DuckDB:
  Filters, joins, audits, and validates.
```

---

## 5.6 Graph database: not first, maybe later

Neo4j may become useful, but it should not be the first system.

Start with graph edges in YAML frontmatter and compile them into:

- `graph.generated.json`;
- SQLite `edges` table;
- optional visualization files.

Use Neo4j only when graph traversal becomes the bottleneck.

Neo4j becomes justified when you need queries like:

```text
Show every downstream finding affected by a retracted source.
Find all implementation tasks depending on a contested axiom.
Find clusters of mutually contradicting findings.
Find shortest explanation paths from domain axioms to code constraints.
Find all claims supported by papers that share a methodology flaw.
```

Until then, linked markdown plus generated indexes is simpler and more honest.

---

## 5.7 RDF / nanopublications: export target, not initial store

Nanopublications are conceptually relevant because they separate:

- assertion;
- provenance;
- publication metadata;
- lifecycle/retraction.

But for a single-project local knowledge system, RDF is likely too heavy as the initial canonical store.

Recommended stance:

```text
Use markdown-frontmatter internally.
Design fields so they can later export to nanopublication/RDF-like structures.
Do not claim that atomic claims or contradiction edges are novel by themselves.
The defensible claim is the integration for per-slice build-time grounding.
```

---

# 6. Minimum viable repository structure

```text
knowledge-base/
  README.md
  schema/
    finding.schema.json
    source.schema.json
    research-question.schema.json
    cluster.schema.json

  domains/
    population-pharmacokinetics/
      axioms/
      concepts/
      equations/
      failure-modes/

  projects/
    tobramycin-dosing/
      scope.md
      research-questions/
      clusters/
      synthesis/

  sources/
    papers/
      RP-paperqa2-skarlinski-2024.md
      RP-scicode-huang-2024.md
      RP-pkgpt-2025.md
      RP-kosmos-edison-2025.md

  findings/
    architecture/
    domain-code-generation/
    pharmacokinetics/
    retrieval/
    storage/

  indexes/
    graph.generated.json
    findings.generated.sqlite
    manifest.generated.json

  tools/
    validate_frontmatter.py
    compile_index.py
    check_links.py
    check_contradictions.py
    build_context_slice.py
```

---

# 7. FINDINGS-SPEC v2 draft

## 7.1 Required fields

```yaml
---
id: finding-example-001
kind: finding
type: empirical_constraint
claim: >
  One clear claim stated in one or two sentences.
domain: example-domain
project: example-project
status: active
confidence: medium
parents: []
depends_on: []
supported_by: []
contested_by: []
contradicts: []
locators: []
created: 2026-06-14
updated: 2026-06-14
---
```

## 7.2 Recommended `kind` values

```text
axiom
concept
definition
equation
source_paper
research_question
paper_cluster
candidate_finding
finding
assumption
implementation_constraint
failure_mode
contradiction
synthesis
```

## 7.3 Recommended `type` values for findings

```text
empirical_constraint
numerical_range
architecture_claim
methodological_claim
domain_definition
benchmark_fact
failure_mode
validation_requirement
storage_decision
open_question
risk
```

## 7.4 Recommended `status` values

```text
candidate
pending-review
active
contested
superseded
retracted
archived
```

## 7.5 Recommended `confidence` values

```text
low
medium
high
established
contested
unknown
```

---

# 8. Core findings from the current synthesis

## 8.1 Agentic retrieval is better than a fixed retrieval pipeline

**Finding:** The research stage should use dynamic tool ordering rather than a fixed N-step pipeline.

**Rationale:** Research workflows require adaptive decisions: search, rerank, follow citations, inspect contradictions, abstain, or synthesize.

**Architectural implication:** Build a relay/loop mechanism for research agents.

**Confidence:** established, with the caveat that a single loop may be superseded by multi-agent shared-store systems at scale.

---

## 8.2 Full-text ingestion and LLM reranking matter more than embedding choice alone

**Finding:** Embedding similarity is insufficient for accepting evidence.

**Architectural implication:** Before accepting a `supported_by` passage, the system must check relevance and faithfulness using an LLM or human review.

**Confidence:** established.

---

## 8.3 Citation graph traversal provides a signal that keyword/vector search misses

**Finding:** Citation following should be part of literature ingestion.

**Architectural implication:** The research system should not rely only on semantic search. It should also traverse citation relationships to discover supporting and contradicting evidence.

**Confidence:** established.

---

## 8.4 Calibrated abstention is a first-class output

**Finding:** If the system lacks evidence, it should say so explicitly.

**Architectural implication:** Missing evidence should create a `type: assumption` or `insufficient_information` record, not a hallucinated claim.

**Confidence:** established.

---

## 8.5 Contradiction detection must happen during ingest

**Finding:** Contradictions should not be left as informal notes.

**Architectural implication:** Every finding needs fields for `contested_by` and `contradicts`. Draft contradiction edges should be allowed, but unresolved contradictions should block full verification.

**Confidence:** established.

---

## 8.6 Domain code failures are often semantic, not syntactic

**Finding:** Scientific code may compile and run while still producing scientifically wrong results.

**Architectural implication:** Validation must check domain-specific outputs, numerical ranges, and plausibility constraints, not only syntax or convergence.

**Confidence:** established.

---

## 8.7 Knowledge curation may be complementary to automated validation, not a replacement

**Finding:** Automated validation can sharply reduce silent failures without a curated knowledge layer, so the knowledge layer must prove additional value.

**Architectural implication:** The system should combine pre-curated knowledge with post-hoc validation agents.

**Confidence:** contested but important.

---

## 8.8 The central unproven thesis is atomic findings versus prose research dumps

**Finding:** The literature supports that background knowledge helps, but it does not yet prove that atomic, locator-hashed findings outperform a well-written research briefing enough to justify the complexity.

**Architectural implication:** Phase-0 must compare:

```text
A: no added knowledge
B: high-quality prose research briefing
C: atomic findings with provenance, locators, contradictions, and dependency routing
```

**Confidence:** unproven; decisive experiment required.

---

## 8.9 Per-slice routing is useful for quality, but not strictly required for feasibility

**Finding:** Long-context models and compression weaken the claim that routing is mandatory.

**Architectural implication:** Position per-slice routing as a quality and reliability mechanism, not as a basic feasibility requirement.

**Confidence:** corroborated but partially eroded by long-context systems.

---

## 8.10 The moat is integration, not any single mechanism

**Finding:** Atomic claims, contradiction tracking, traceability, cite-or-flag gates, and graph routing all have prior art.

**Architectural implication:** The defensible claim is the bundle:

```text
atomic + verified + locator-hashed + contradiction-aware + per-slice-routed + cite-or-flag-gated
```

for build-time grounding.

**Confidence:** established, restated.

---

## 8.11 Markdown-frontmatter is an informed lightweight choice

**Finding:** Markdown-frontmatter is reasonable as an initial local store, but it is not globally interoperable like RDF/nanopublications.

**Architectural implication:** Keep markdown as the source of truth initially, while separating assertion, provenance, identity, and contestedness so future RDF export remains possible.

**Confidence:** established for a single-project/no-server system.

---

## 8.12 Human adjudication remains necessary for contradictions

**Finding:** Automated contradiction detection should propose edges, not resolve them autonomously.

**Architectural implication:** Use draft contradiction edges and an adjudication queue.

**Confidence:** established.

---

## 8.13 Claim-level locators and excerpt hashes are required for faithfulness

**Finding:** Each important claim should point back to where it came from.

**Architectural implication:** Use locators for every source-backed finding. Require `excerpt_sha256` for HTML sources in Phase 1; make it optional for paywalled PDFs initially; tighten later.

**Confidence:** established.

---

## 8.14 SciCode 2D Ising / Metropolis is a good primary benchmark domain

**Finding:** The 2D Ising / Metropolis benchmark is useful because it has known domain facts, public harnesses, and a clear numerical target around kT/J ≈ 2.269.

**Architectural implication:** Use this as the first test case for atomic findings versus prose briefing.

**Confidence:** established.

---

# 9. Phase-0 experiment design

## 9.1 Purpose

The purpose of Phase-0 is to test whether atomic findings provide enough value to justify their complexity.

The experiment should not test whether knowledge helps in general. That is too easy.

It should test:

> Do atomic, traceable, routed findings outperform a strong prose research briefing?

---

## 9.2 Experimental arms

```text
Arm A — baseline
  Model receives task only.

Arm B — prose background
  Model receives a high-quality research briefing or scientist-written background.

Arm C — atomic findings
  Model receives routed atomic findings with dependencies, citations, constraints,
  contradictions, and assumptions.

Optional Arm D — atomic findings + validation agent
  Model receives atomic findings and then outputs are checked by an automated validator.
```

---

## 9.3 Metrics

Measure:

- task success;
- domain correctness;
- numerical plausibility;
- silent failure rate;
- number of unsupported claims;
- number of wrong assumptions;
- robustness across repeated runs;
- context size;
- cost;
- time to prepare knowledge;
- maintainability.

---

## 9.4 Decisive outcomes

Atomic findings are justified if Arm C clearly beats Arm B on:

- silent failure rate;
- traceability;
- numerical/domain correctness;
- reusable knowledge across related tasks;
- lower hallucination rate;
- better handling of contradictions.

Atomic findings are not justified if Arm C only slightly improves over Arm B while requiring much higher authoring and maintenance cost.

---

# 10. Operational risks

## 10.1 Maintenance burden

The biggest practical risk is not whether the system can be built.

It is whether it can be maintained after thousands of findings.

Risks:

- stale findings;
- retracted sources;
- contradictory findings accumulating without adjudication;
- ontology drift;
- duplicate concepts;
- inconsistent confidence levels;
- broken links;
- over-fragmentation;
- human review bottlenecks.

---

## 10.2 Premature graph database complexity

Neo4j or another graph database may be useful later, but it adds operational complexity early.

Risk:

> The project spends time managing infrastructure before proving the epistemic format works.

Mitigation:

> Use markdown as canonical store and generate graph indexes only as needed.

---

## 10.3 Atomicity can become over-specification

Atomic findings can make models too rigid if they over-constrain interpretation.

Mitigation:

- store applicability conditions;
- distinguish universal axioms from context-specific empirical findings;
- include uncertainty;
- include exceptions;
- preserve links to prose synthesis for nuance.

---

## 10.4 Dynamic research agents may reduce the value of pre-curated knowledge

Bear case:

- models improve;
- retrieval improves;
- context windows grow;
- validation agents improve;
- dynamic research becomes cheap enough.

If this happens, static curated knowledge may become less valuable.

Mitigation:

Position the system as:

```text
not a replacement for dynamic research,
but a durable memory of already-adjudicated domain knowledge.
```

---

# 11. Design principles

## 11.1 Papers are evidence, not the final knowledge unit

The final unit should usually be a synthesized claim, not a paper summary.

---

## 11.2 Findings should be small, but not contextless

Atomic does not mean isolated.

Every finding should know:

- its parent concept;
- dependencies;
- scope;
- source support;
- contradictions;
- downstream implications.

---

## 11.3 Contradictions are first-class objects

A contradiction is not a comment. It is a graph edge or record.

---

## 11.4 Assumptions are allowed, but must be labeled

Unsupported assumptions are not forbidden.

Unlabeled assumptions are forbidden.

---

## 11.5 The database is not the source of truth

The canonical knowledge should be readable files.

Indexes and databases are compiled artifacts.

---

## 11.6 Retrieval should be cite-or-flag

Every claim sent to a downstream agent should either be cited or explicitly marked as an assumption.

---

# 12. Suggested build order

## Milestone 1 — Schema and file layout

Build:

- markdown folder layout;
- JSON schema for frontmatter;
- validator;
- link checker;
- simple index compiler.

Do not build Neo4j yet.

---

## Milestone 2 — Manual benchmark corpus

Pick one domain, probably SciCode 2D Ising / Metropolis.

Create:

- 5-10 domain axioms;
- 5-10 concepts/equations;
- 10-30 atomic findings;
- 3-5 failure modes;
- 1-2 contradiction examples if applicable.

---

## Milestone 3 — Context compiler

Build a script that takes a task and returns:

- matching findings;
- dependency closure;
- parent concepts;
- warnings;
- assumptions;
- source list.

---

## Milestone 4 — Phase-0 experiment

Run Arm A/B/C/D comparison.

Do not expand the system until this experiment shows that atomic findings outperform prose background or provide another clear operational advantage.

---

## Milestone 5 — Add generated SQLite index

Compile markdown into SQLite for:

- search;
- filtering;
- graph edge queries;
- dashboards;
- validation.

---

## Milestone 6 — Add embeddings

Add semantic retrieval after the canonical schema and context compiler work.

Embeddings should retrieve candidates, not replace structured relationships.

---

## Milestone 7 — Consider Neo4j only if needed

Add Neo4j only if the edge table and generated graph files become insufficient.

---

# 13. One-sentence summary

Build a staged literature-preprocessing system that turns papers into a hierarchy of domain axioms, project-scoped research questions, paper clusters, and verified atomic findings; store the canonical knowledge as linked markdown with YAML frontmatter; compile it into SQLite/DuckDB/vector/graph indexes as needed; and prove through Phase-0 that atomic findings outperform strong prose research briefings before investing in heavier infrastructure.
