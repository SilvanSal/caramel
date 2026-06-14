---
title: "Research Plan for Knowledge Preprocessing Memo"
status: draft-research-plan
created: 2026-06-14
source_memo: input/update_memo/knowledge_preprocessing_and_atomic_insights.md
scope: future-ingestion-layer
existing_files_policy: do_not_modify_without_operator_approval
---

# Memo Research Plan

## Purpose

This plan investigates which ideas from `knowledge_preprocessing_and_atomic_insights.md` should become part of Caramel after the current deterministic knowledge-core version is finished.

The memo's core claim is that Caramel should not treat papers as the primary unit of reusable knowledge. It should build a staged pipeline from domain orientation to project scope, research questions, source metadata, paper clusters, candidate findings, cross-paper synthesis, verified atomic findings, and routed context packets.

The research task is to pressure-test that pipeline against established methods from systematic reviews, scoping reviews, evidence-based medicine, ontology engineering, provenance standards, argumentation, assurance cases, and knowledge graph construction.

## Non-Negotiable Boundary

Do not change the current knowledge-core architecture while this research is running.

Current build priority remains:

1. Finish the deterministic core already in progress.
2. Finish routing and staleness.
3. Finish cite-or-flag.
4. Only then fold in upstream ingestion concepts from this memo.

This research is about the future finding-production layer, not about expanding the current v1 validator/router/gate scope.

## Central Research Questions

### RQ-01: Is staged ingestion a known best practice?

Question: Do established review methods already recommend moving from domain orientation to scoped questions, explicit eligibility criteria, source selection, extraction forms, synthesis, and confidence grading?

Why it matters: If yes, the memo is not inventing a process from scratch. Caramel should borrow the discipline, adapt it to claim-level code grounding, and avoid over-custom methodology.

Initial source leads:

- PRISMA 2020 reporting checklist and flow diagrams.
- JBI scoping review methodology.
- Cochrane Handbook chapters on scope, search, study selection, and data collection.
- Software engineering systematic literature review and multivocal review guidance.

Expected output:

- A staged-ingestion comparison table:
  - memo phase;
  - nearest standard practice;
  - what Caramel should adopt;
  - what Caramel should reject or defer.

### RQ-02: What should be the unit above an atomic finding?

Question: Should Caramel introduce explicit upstream artifacts such as `domain_map`, `project_scope`, `research_question`, `source_paper`, `paper_cluster`, and `candidate_finding`, or should these remain process files outside FINDINGS-SPEC?

Why it matters: The memo proposes a richer hierarchy. The current core intentionally caps ontology complexity. We need to know which objects are operationally necessary and which are just useful authoring scaffolds.

Research lenses:

- Cochrane distinction between review PICO, synthesis PICO, and study PICO.
- JBI scoping review "charting" concepts.
- Ontology competency questions.
- SKOS concept schemes.
- OBO Foundry principles for scope, definitions, identifiers, and term stability.

Expected output:

- A proposed ingestion artifact taxonomy that does not expand FINDINGS-SPEC unless the value is proven.
- A recommendation for whether `candidate_finding` is a status, a kind, or an upstream-only file type.

### RQ-03: How should research questions be formulated?

Question: What existing frameworks help convert a broad domain into answerable questions that guide search, extraction, clustering, and synthesis?

Research lenses:

- PICO/PICOT/PECO/PCC frameworks.
- FINER criteria for feasible, interesting, novel, ethical, relevant questions.
- Ontology competency questions.
- Software engineering review protocols.

Expected output:

- A Caramel-specific research-question template:
  - project;
  - domain;
  - claim target;
  - population/context/applicability;
  - implementation consequence;
  - expected evidence types;
  - abstention condition;
  - downstream code/test obligation.

### RQ-04: How should sources be selected and clustered?

Question: What best practices exist for selecting sources, avoiding search bias, including grey literature, following citations, and grouping sources before synthesis?

Research lenses:

- Cochrane search planning and documentation.
- PRISMA-S search reporting.
- Citation chasing / snowballing in systematic literature reviews.
- Multivocal literature reviews in software engineering.
- Evidence maps and scoping reviews.

Expected output:

- Source-selection protocol for Caramel ingestion.
- Paper-cluster schema sketch:
  - cluster basis;
  - population / domain object / method / benchmark / failure mode;
  - apparent contradictions;
  - included and excluded sources;
  - effect on applicability.

### RQ-05: How should source metadata be represented?

Question: Which metadata are needed before a source can support candidate or verified findings?

Research lenses:

- Cochrane study-vs-report distinction.
- W3C PROV.
- FAIR principles.
- Nanopublication assertion/provenance/publication-info split.
- Source extraction confidence and local evidence preservation.

Expected output:

- A source metadata template compatible with current source markdown:
  - study/report distinction;
  - citation/DOI/URL;
  - source format;
  - source integrity;
  - extraction method/confidence;
  - locator ambiguity;
  - human check status;
  - errata/retraction watch fields;
  - relation to paper clusters and research questions.

### RQ-06: What is the right lifecycle from candidate claim to verified finding?

Question: How should Caramel distinguish raw extracted claims, candidate findings, source-specific findings, synthesized findings, assumptions, contradictions, and verified routeable claims?

Research lenses:

- Cochrane data extraction forms and consensus practices.
- Argument mining and scientific discourse tagging.
- Toulmin-style claim/ground/warrant/rebuttal/qualifier structure.
- Argument Interchange Format.
- Assurance case models such as SACM / GSN.

Expected output:

- Candidate-to-finding lifecycle:
  - extracted span;
  - candidate claim;
  - source entailment;
  - cluster comparison;
  - synthesis decision;
  - contradiction scan;
  - confidence derivation;
  - verified eligibility.

### RQ-07: How should confidence and evidence quality be handled?

Question: What can Caramel borrow from established confidence systems without pretending to produce medical-grade recommendations?

Research lenses:

- GRADE certainty of evidence.
- GRADE-CERQual for qualitative evidence synthesis.
- Risk-of-bias tools.
- Current Caramel confidence_basis.

Expected output:

- A mapping from GRADE-like downgrade/upgrade factors to Caramel:
  - source integrity;
  - entailment;
  - evidence count;
  - consistency / contradiction;
  - indirectness / applicability gap;
  - imprecision / numerical range width;
  - publication or selection bias;
  - human signoff.

### RQ-08: How should contradictions be detected, represented, and adjudicated?

Question: What best practices exist for representing conflicting evidence without flattening it into either false certainty or noisy disagreement?

Research lenses:

- GRADE inconsistency / indirectness.
- Cochrane errata/retraction handling.
- Truth-maintenance systems.
- Argumentation conflict nodes.
- Assurance case defeaters / rebuttals.

Expected output:

- Contradiction lifecycle proposal:
  - apparent contradiction;
  - scoped-apart contradiction;
  - draft contradiction edge;
  - confirmed contradiction;
  - rejected contradiction;
  - dirty propagation;
  - human adjudication queue.

### RQ-09: What storage/indexing should be deferred versus adopted?

Question: The memo recommends markdown as canonical store, generated SQLite, DuckDB, vector retrieval, and optional graph database later. Which parts are useful under Caramel's current no-database v1 constraint?

Research lenses:

- Current Caramel state-in-files decision.
- PROV / nanopublication / FAIR export pressure.
- Lightweight generated indexes in static-site and documentation systems.
- Search and retrieval needs after 10^3 to 10^4 findings.

Expected output:

- v1, v1.5, v2 storage roadmap:
  - v1: markdown + in-memory graph only;
  - v1.5: optional generated manifest / graph artifact if approved;
  - v2: SQLite/DuckDB/vector as generated views only if retrieval or analytics becomes bottleneck;
  - never: database as the canonical truth store unless the core decision changes.

### RQ-10: How should the ingestion layer be evaluated?

Question: How do we test whether staged atomic findings outperform strong prose briefings and whether the ingestion process is maintainable?

Research lenses:

- Caramel's existing vanilla/prose/atomic/caramel benchmark arms.
- SciCode benchmark plans.
- Systematic review reproducibility practices.
- Auditability and route-packet quality metrics.

Expected output:

- Evaluation protocol:
  - atomic vs prose correctness;
  - silent-domain-error rate;
  - unsupported claim rate;
  - route-packet sufficiency;
  - authoring time;
  - maintenance cost;
  - contradiction/stale-evidence handling;
  - human review burden.

## Research Execution Phases

### Phase A: Methodology Grounding

Goal: Identify established process patterns for staged evidence ingestion.

Tasks:

1. Read PRISMA 2020, PRISMA-S, Cochrane chapters 2, 4, 5, and JBI scoping review resources.
2. Extract the process stages that map to the memo.
3. Identify what is mandatory, optional, and health-domain-specific.
4. Translate the useful parts into Caramel terminology.

Deliverable:

- `staged-ingestion-prior-art` section.

### Phase B: Knowledge Representation Grounding

Goal: Identify mature models for claims, provenance, concepts, source relationships, contradiction, and assurance.

Tasks:

1. Read W3C PROV, nanopublications, FAIR, SKOS, OBO Foundry principles.
2. Read assurance case standards or summaries, especially SACM and GSN.
3. Read argumentation models: Toulmin, AIF, argument mining.
4. Compare their structures to FINDINGS-SPEC.

Deliverable:

- `representation-model-comparison` section.

### Phase C: Candidate Finding Lifecycle

Goal: Design the upstream claim lifecycle without expanding the current core prematurely.

Tasks:

1. Define extracted span, candidate finding, source-specific claim, synthesized finding, assumption, contradiction, and verified finding.
2. Map each lifecycle stage to current or future Caramel files.
3. Decide which stages can be plain process artifacts versus schema objects.
4. Identify validator hooks needed later.

Deliverable:

- `candidate-to-verified-lifecycle` section.

### Phase D: Source and Cluster Protocol

Goal: Make paper clustering concrete enough to use in a demo corpus.

Tasks:

1. Research clustering dimensions from systematic review subgrouping, PICO/synthesis PICO, and scoping review charting.
2. Design a cluster file template.
3. Test mentally against the 2D Ising / Metropolis domain and the tobramycin V2 example.
4. Identify how clusters should prevent false contradiction edges.

Deliverable:

- `paper-cluster-template` and two worked examples.

### Phase E: Evaluation and Adoption Plan

Goal: Decide how the memo becomes product work after the current core.

Tasks:

1. Define the smallest ingestion upgrade after P1/P2/P3.
2. Define what waits for benchmark evidence.
3. Define kill/pivot signals specific to ingestion.
4. Define an operator approval checklist before any existing specs change.

Deliverable:

- `recommended-build-sequence` section.

## Initial Execution Pass: Findings So Far

### Finding 1: Staged ingestion is strongly supported by systematic-review practice.

Cochrane says well-formulated questions guide eligibility criteria, searching, data collection, synthesis, and presentation. This directly supports the memo's "do not blindly extract paper sentences" point. It also distinguishes broad review scope from narrower synthesis questions, which maps well to domain orientation -> project scope -> research questions -> clusters.

Sources:

- Cochrane Chapter 2: review questions guide eligibility, search, data collection, synthesis, and presentation: https://www.cochrane.org/authors/handbooks-and-manuals/handbook/current/chapter-02
- Cochrane Chapter 2: review PICO, synthesis PICO, and study PICO are distinct levels: https://www.cochrane.org/authors/handbooks-and-manuals/handbook/current/chapter-02

Implication for Caramel:

- Adopt staged question decomposition.
- Do not add it to current validator scope.
- Later ingestion should create explicit research-question artifacts before extracting findings.

### Finding 2: Source identity should distinguish studies from reports.

Cochrane explicitly treats studies, not reports, as the unit of interest, because one study can have multiple reports. The memo currently says `source_paper`, but Caramel should eventually separate `study/source_work` from `report/document/excerpt` where this matters.

Source:

- Cochrane Chapter 5: studies rather than reports are the principal unit of interest: https://www.cochrane.org/authors/handbooks-and-manuals/handbook/current/chapter-05

Implication for Caramel:

- For v1 demo, a source markdown file can stay simple.
- For ingestion v2, source metadata should support:
  - `study_id`;
  - `report_id`;
  - `document_type`;
  - `is_primary_report`;
  - related reports;
  - errata/retractions.

### Finding 3: Local preservation and search documentation support Caramel's hash-floor instincts.

Cochrane recommends documenting search processes in enough detail for reproducibility and specifically notes that local copies of web information are important because online information may disappear. This aligns almost perfectly with Caramel's local source excerpt plus `excerpt_sha256` design.

Source:

- Cochrane Chapter 4: document searches with sources, dates, people, and terms; store local copies for web material: https://www.cochrane.org/authors/handbooks-and-manuals/handbook/current/chapter-04

Implication for Caramel:

- Future ingestion should store a `search_log.md` or `search_run` artifact.
- Every external-source claim should be traceable not just to a source, but to the acquisition/search path.

### Finding 4: Confidence derivation can borrow from GRADE, but must be translated carefully.

GRADE rates certainty for bodies of evidence and uses factors such as risk of bias, inconsistency, indirectness, imprecision, and publication bias. Caramel's `confidence_basis` already has a simpler version of this. The memo's confidence language should be tightened to avoid making `confidence: established` sound like world-truth.

Source:

- GRADE Handbook overview and quality-of-evidence factors: https://gdt.gradepro.org/app/handbook/handbook.html

Implication for Caramel:

- Add future `applicability_basis` or expand `confidence_basis` later only if needed.
- Map `indirectness` to applicability scope.
- Map `inconsistency` to contradiction scan.
- Map `imprecision` to numeric range width / bound tightness.
- Map `publication bias` to source-selection risk.

### Finding 5: Nanopublications validate Caramel's assertion/provenance/publication-info split, but not RDF as the internal store.

Nanopublications define small atomic assertions with provenance and publication info. This supports the memo's structure and the existing Caramel markdown-frontmatter design. But nanopublications are implemented in RDF and are better treated as an export/interop target unless the no-DB/no-RDF decision changes.

Source:

- Nanopublications overview: https://nanopub.net/

Implication for Caramel:

- Preserve the conceptual split:
  - claim/assertion;
  - evidence/provenance;
  - lifecycle/publication metadata.
- Do not adopt RDF internally now.

### Finding 6: PROV and FAIR support richer provenance, but they are standards to borrow from, not immediate infrastructure.

W3C PROV defines provenance as information about entities, activities, and people involved in producing data/things, useful for assessing quality, reliability, and trustworthiness. FAIR emphasizes persistent identifiers, rich metadata, qualified references, detailed provenance, and domain-relevant standards.

Sources:

- W3C PROV overview: https://www.w3.org/TR/prov-overview/
- GO FAIR principles: https://www.go-fair.org/fair-principles/

Implication for Caramel:

- Future ingestion artifacts should track:
  - who/what extracted;
  - when;
  - using which method/model/tool;
  - from which source state;
  - what was derived from what.
- Current v1 can represent this lightly in markdown frontmatter, not through PROV infrastructure.

### Finding 7: Ontology practice supports scope, stable IDs, definitions, relations, documentation, and maintenance.

OBO Foundry principles emphasize open/common formats, unique identifiers, versioning, clear scope, textual definitions, reused relations, documentation, locus of authority, naming conventions, maintenance, and stability of term meaning. These are directly relevant to the memo's domain map and concept/equation/axiom folders.

Source:

- OBO Foundry principles: https://obofoundry.org/principles/fp-000-summary.html

Implication for Caramel:

- Domain maps should be small, scoped, and definition-heavy.
- Avoid arbitrary concept sprawl.
- Every domain concept should have a stable ID, definition, scope, and maintenance owner.

### Finding 8: SKOS is useful as a mental model for lightweight domain maps.

SKOS is designed for concept schemes such as taxonomies, thesauri, and controlled vocabularies. It distinguishes concepts from labels and supports broader/narrower and associative relationships. This is close to what Caramel needs for domain orientation, but again should be borrowed conceptually, not implemented as RDF now.

Source:

- W3C SKOS Primer: https://www.w3.org/TR/skos-primer/

Implication for Caramel:

- Domain maps can start as markdown concept schemes:
  - concept ID;
  - preferred label;
  - aliases;
  - definition;
  - broader/narrower/related;
  - applicability notes.

### Finding 9: Assurance case standards are relevant to code/test obligation mapping.

OMG SACM defines assurance cases as auditable claims, arguments, and evidence supporting that a system satisfies requirements. This is not the same as Caramel, but it is highly relevant to turning domain claims into code/test obligations and audit reports.

Source:

- OMG SACM specification overview: https://www.omg.org/spec/SACM/

Implication for Caramel:

- Later audit reports can borrow assurance-case vocabulary:
  - top claim;
  - supporting argument;
  - evidence;
  - context;
  - assumptions;
  - defeaters/contradictions.

### Finding 10: The memo's SQLite/DuckDB/vector recommendations should be backlog, not current scope.

The memo is right that generated indexes become useful for search, analytics, and dashboards. But current Caramel decisions explicitly lock the core to markdown/frontmatter plus in-memory graph, no DB/vector/RDF/server.

Implication for Caramel:

- Keep generated SQLite/DuckDB/vector indexes as a future `if corpus scale demands it` track.
- Do not let storage infrastructure distract from proving the ingestion format and route/gate value.

## Working Recommendation

Use the memo as the seed for a future `ingestion-core` or `research-ingestion` feature after the current knowledge-core version is finished.

Recommended sequence:

1. Finish current deterministic core.
2. Finish route/propagate and cite-or-flag.
3. Use this research to design a tiny manual ingestion protocol for the magic demo corpus.
4. Add only process artifacts first:
   - domain map;
   - project scope;
   - research questions;
   - source metadata;
   - paper clusters;
   - candidate findings.
5. Keep FINDINGS-SPEC stable unless the demo proves a schema change is necessary.
6. Only after benchmark/demo evidence, decide whether to formalize these artifacts into schemas and validators.

## Open Questions For Operator Approval Later

1. Should `candidate_finding` become a formal schema object, or remain an upstream process artifact?
2. Should `research_question` be routeable, or only authoring metadata?
3. Should source metadata eventually split `study` from `report`?
4. Should domain maps live inside `knowledge/domains/` or outside the current knowledge-core corpus?
5. Should future generated indexes be allowed as optional artifacts, or is the no-DB rule intended to hold through v2?
6. Which domain should be used for the first ingestion protocol trial: 2D Ising, tobramycin/PK, or another hard-domain trap?

## Next Execution Steps

1. Deep-read PRISMA-S and JBI scoping review guidance.
2. Deep-read GRADE-CERQual and risk-of-bias guidance for qualitative/interpretive evidence.
3. Deep-read argument mining and scientific discourse extraction papers.
4. Deep-read SACM/GSN for audit-report structure.
5. Produce the staged-ingestion comparison table.
6. Produce the candidate-to-verified lifecycle.
7. Produce a minimum manual ingestion protocol for the first magic-demo corpus.
