---
title: "Memo Research Findings: Staged Knowledge Ingestion for Caramel"
status: research-findings
created: 2026-06-14
parent_plan: input/update_memo/memo_research.md
source_memo: input/update_memo/knowledge_preprocessing_and_atomic_insights.md
scope: future-ingestion-layer-after-mvp-viability
existing_files_policy: no_existing_spec_changes_without_operator_approval
---

# Memo Research Findings

## Executive Takeaway

The memo's staged ingestion idea is strongly supported by mature practices from systematic reviews, scoping reviews, software-engineering evidence synthesis, provenance standards, ontology engineering, argumentation, and assurance cases.

The big conclusion is not "use the whole memo stack immediately." It is:

> Caramel should keep the current P1-P3 warrant core small, then add a disciplined upstream ingestion layer whose process borrows from systematic reviews and whose data shape borrows from nanopublications, PROV, SKOS/OBO, GRADE/CERQual, and assurance cases.

The future ingestion layer should produce candidate and synthesized findings for the existing warrant core. It should not replace FINDINGS-SPEC or make SQLite/vector/Graphify canonical.

## Research Sources Used

Primary and near-primary sources consulted in this pass:

- PRISMA 2020 statement page: https://www.prisma-statement.org/prisma-2020
- PRISMA extensions page: https://www.prisma-statement.org/extensions
- PRISMA-Search page: https://www.prisma-statement.org/prisma-search
- PRISMA-Scoping Reviews page: https://www.prisma-statement.org/scoping
- Cochrane Handbook Chapter 2, determining scope and questions: https://www.cochrane.org/authors/handbooks-and-manuals/handbook/current/chapter-02
- Cochrane Handbook Chapter 3, eligibility and grouping for synthesis: https://www.cochrane.org/authors/handbooks-and-manuals/handbook/current/chapter-03
- Cochrane Handbook Chapter 4, search and study selection: https://www.cochrane.org/authors/handbooks-and-manuals/handbook/current/chapter-04
- Cochrane Handbook Chapter 5, collecting data: https://www.cochrane.org/authors/handbooks-and-manuals/handbook/current/chapter-05
- Cochrane Handbook Chapter 14, summary of findings and certainty: https://www.cochrane.org/authors/handbooks-and-manuals/handbook/current/chapter-14
- GRADE Handbook: https://gdt.gradepro.org/app/handbook/handbook.html
- GRADE-CERQual: https://www.cerqual.org/
- W3C PROV overview: https://www.w3.org/TR/prov-overview/
- FAIR principles: https://www.go-fair.org/fair-principles/
- Nanopublications overview: https://nanopub.net/
- W3C SKOS Primer: https://www.w3.org/TR/skos-primer/
- OBO Foundry principles: https://obofoundry.org/principles/fp-000-summary.html
- OMG Structured Assurance Case Metamodel: https://www.omg.org/spec/SACM/
- Garousi, Felderer, Mantyla, multivocal literature reviews in software engineering: https://arxiv.org/abs/1707.02553
- Wohlin et al., hybrid database search plus snowballing: https://arxiv.org/abs/2307.02612
- Binder et al., full-text argumentation mining on scientific publications: https://arxiv.org/abs/2210.13084
- Lenz et al., argument mining pipeline to argument graphs: https://arxiv.org/abs/2006.04562

## Finding 1: The Memo's Staged Ingestion Is Not Speculative; It Matches Evidence-Synthesis Discipline

The memo proposes:

```text
Domain understanding
-> Project scope
-> Research questions
-> Paper clusters
-> Single-paper extraction
-> Cross-paper synthesis
-> Atomic findings
-> Routed context
```

Systematic-review practice already works this way in spirit. Cochrane starts with well-formulated questions, then uses those questions to drive eligibility criteria, searching, data collection, synthesis structure, and presentation. Cochrane also separates broad review scope from narrower synthesis questions and from the actual PICO represented by included studies.

Caramel implication:

- Adopt staged ingestion as a future process layer.
- Make research questions first-class upstream artifacts before extracting candidate findings.
- Do not let agents convert papers directly into verified findings without scope, eligibility, and synthesis context.

Recommended future artifact:

```text
knowledge/ingestion/<project>/research-questions/RQ-*.md
```

This should initially be process documentation, not a new FINDINGS-SPEC node type.

## Finding 2: Domain Orientation Should Borrow From Scoping Reviews and Ontology Competency Questions

The memo's Phase 0 domain orientation is closest to a hybrid of:

- scoping review: map what is known, what concepts exist, what evidence types are available;
- ontology competency-question elicitation: define the questions the knowledge system must be able to answer;
- SKOS/OBO-style lightweight concept scheme: define terms, aliases, scope, broader/narrower relations, and stable IDs.

Caramel should not start with a full ontology. It should start with a small, reviewable domain map:

```yaml
id: domain-ising-2d
kind: domain_map
purpose: >
  Establish the minimum concepts and invariants needed to ground 2D Ising / Metropolis coding tasks.
core_concepts:
  - lattice
  - spin
  - coupling
  - temperature
  - critical_temperature
canonical_equations:
  - equation-ising-hamiltonian
  - equation-onsager-critical-temperature
silent_failure_modes:
  - wrong temperature normalization
  - boundary-condition mismatch
  - acceptance-rule sign error
```

Caramel implication:

- Use a domain map to prevent contextless atomization.
- Keep it small and benchmark-facing.
- Borrow SKOS-like fields, but do not adopt RDF/SKOS internally.

## Finding 3: Project Scope Should Be Treated Like Review Eligibility Criteria

Cochrane Chapter 3 emphasizes that eligibility criteria and grouping should be planned before synthesis, and that grouping decisions should not be driven by results after the fact. This maps directly to Caramel's project-scope phase.

Caramel implication:

- A `scope.md` file should define:
  - in-scope domain entities;
  - out-of-scope entities;
  - population/applicability constraints;
  - admissible source types;
  - target code/test obligations;
  - what counts as an evidence gap.

Recommended future artifact:

```text
knowledge/ingestion/<project>/scope.md
```

This is important because two claims may only contradict each other if they share scope. Without a scope file, contradiction edges will become noisy.

## Finding 4: Research Questions Need a Caramel-Specific Template

PICO/PCC/competency-question methods are useful, but Caramel needs a variant optimized for code grounding.

Recommended RQ template:

```yaml
id: RQ-ising-critical-temperature
kind: research_question
project: scicode-ising
domain: statistical-physics
question: >
  What critical-temperature expression and normalization must generated 2D square-lattice
  Ising code use for the benchmark task?
claim_target:
  - numerical_constant
  - equation
  - applicability_condition
population_or_scope:
  system: 2D square lattice Ising model
  assumptions:
    - no external field unless specified
    - standard nearest-neighbor coupling
expected_evidence_types:
  - canonical paper
  - benchmark documentation
  - textbook/reference source
downstream_obligation:
  code: generated simulation must use the correct normalization
  test: invariant/check around known kT/J target
abstain_if:
  - source does not specify normalization
  - benchmark uses different units than the source
```

Caramel implication:

- A research question is not just "what does the paper say?"
- It must encode downstream code/test consequences.

## Finding 5: Search Logging Is A Real Artifact, Not Admin Overhead

Cochrane and PRISMA-S put heavy weight on reproducible search reporting. Cochrane specifically recommends documenting sources searched, when, by whom, and with which terms. It also notes that web material can disappear and should be saved locally in a structured way.

Caramel implication:

- Add future `search_log.md` or `search_runs/SR-*.md`.
- Record search terms, source databases/APIs, date, agent/human, inclusion/exclusion decisions, citation chasing, and reason for stopping.
- This directly strengthens Caramel's existing local excerpt/hash design.

Recommended future artifact:

```yaml
id: SR-2026-06-14-ising-critical-temperature
kind: search_run
research_question: RQ-ising-critical-temperature
searched_by: agent-or-human
searched_at: 2026-06-14
sources:
  - arxiv
  - semantic-scholar
  - benchmark-docs
queries:
  - "2D square lattice Ising critical temperature Onsager"
  - "Metropolis Ising benchmark critical temperature kT/J"
stopping_reason: >
  Canonical source and benchmark documentation located; no unresolved normalization conflict.
records_screened: 12
records_included: 3
records_excluded: 9
```

## Finding 6: Source Metadata Should Eventually Distinguish Study, Report, and Local Excerpt

Cochrane distinguishes studies from reports because one study can have multiple reports and one report can describe multiple studies. This is a direct improvement over the memo's simpler `source_paper` idea.

Current Caramel can keep simple `S-*.md` source files for the MVP. Future ingestion should distinguish:

- `study` or `work`: the underlying experiment/model/study/project;
- `report`: a paper, preprint, standard, benchmark doc, dataset page, issue, or technical report;
- `local_excerpt`: the exact local material cited by a finding.

Recommended future model:

```text
source_work -> report/document -> local excerpt/passage -> supported_by locator
```

Caramel implication:

- Do not count multiple reports of the same study as independent evidence.
- Track retractions/errata at the report level and dirty dependent findings.
- Keep the MVP source model simple; add this when ingestion broadens.

## Finding 7: Candidate Findings Should Exist Upstream, But Not As Verified Findings

The memo's `candidate_finding` concept is excellent. It prevents premature promotion of extracted paper claims.

But it should not immediately become a core `kind` in FINDINGS-SPEC. Current FINDINGS-SPEC intentionally caps node and provenance kinds. Expanding those caps before the MVP viability proof would weaken the core.

Recommended approach:

- Upstream candidate files live under ingestion, not under `knowledge/findings/`.
- Candidate files can be messy, source-specific, and pending.
- Only synthesized, checked, routeable claims become `knowledge/findings/F-*.md`.

Recommended future path:

```text
knowledge/ingestion/<project>/candidates/C-*.md
knowledge/findings/F-*.md
```

Candidate lifecycle:

```text
extracted span
-> candidate claim
-> source entailment proposal
-> scope applicability check
-> cluster comparison
-> contradiction scan
-> synthesis decision
-> verified-eligible finding
```

Caramel implication:

- `candidate_finding` should initially be an authoring artifact, not a routeable claim.
- The gate should never consume candidates.

## Finding 8: Paper Clustering Is Necessary To Avoid False Contradictions

Cochrane's grouping-for-synthesis guidance and the memo agree: heterogeneous sources must be grouped by population, intervention/method, outcome/quantity, and study design before synthesis.

For Caramel, clustering dimensions should include:

- domain object;
- population/applicability;
- equation/model family;
- parameterization/unit convention;
- benchmark task;
- methodology;
- failure mode;
- source integrity/extraction reliability.

Recommended paper-cluster template:

```yaml
id: CL-ising-critical-temperature-standard-square-lattice
kind: paper_cluster
project: scicode-ising
research_question: RQ-ising-critical-temperature
cluster_basis:
  domain_object: 2d_square_lattice_ising
  model_family: nearest_neighbor_no_external_field
  quantity: critical_temperature
  normalization: kT_over_J
included_sources:
  - S-onsager
  - S-benchmark-doc
excluded_or_separate:
  - source: S-other-normalization
    reason: reports beta_c or J/kT rather than kT/J
apparent_contradictions:
  - issue: "2.269 vs 0.440686"
    resolution: "different reciprocal normalization; not a contradiction"
```

Caramel implication:

- Contradiction edges should usually be proposed after cluster comparison, not during raw extraction.

## Finding 9: Confidence Can Borrow GRADE/CERQual Factors, But Caramel Must Keep Its Narrow Meaning

GRADE separates confidence in evidence from recommendation strength and uses transparent downgrade/upgrade factors. CERQual provides a similar confidence framework for qualitative evidence findings, with components such as methodological limitations, coherence, adequacy, and relevance.

Caramel implication:

- Keep current `confidence_basis` deterministic and modest.
- Later, add only fields that improve route/gate decisions.
- Avoid claiming "established truth"; use confidence as route/gate fitness.

Mapping:

| GRADE/CERQual idea | Caramel analogue |
|---|---|
| Risk of bias / methodological limitations | `source_integrity`, extraction confidence, human check |
| Inconsistency / coherence | contradiction scan, cluster agreement |
| Indirectness / relevance | applicability scope, project scope mismatch |
| Imprecision / adequacy | range width, numeric bound precision, evidence count |
| Publication bias / search limitations | search log completeness, grey literature coverage |
| Transparent judgement | deterministic `confidence_basis` plus human signoff |

## Finding 10: Nanopublications Validate The Assertion/Provenance/Lifecycle Split

Nanopublications structure small atomic assertions with provenance and publication metadata. That maps beautifully to Caramel:

- assertion -> `claim`;
- provenance -> `supported_by`, `derived_from`, locator, hash, entailment;
- publication info -> created/reviewed/status/confidence/license/author.

But nanopublications are RDF-based. Current Caramel should borrow the pattern, not the infrastructure.

Caramel implication:

- Markdown frontmatter remains canonical.
- Design fields so RDF/nanopub export remains possible later.
- Do not add RDF internally before MVP viability proof.

## Finding 11: PROV Supports Richer Extraction Lineage

W3C PROV focuses on entities, activities, and agents involved in producing data or things, with an explicit goal of supporting assessments of quality, reliability, and trustworthiness.

Caramel ingestion should eventually track:

- entity: source, excerpt, candidate, finding;
- activity: search, extraction, entailment check, synthesis, human adjudication;
- agent: human, model, tool, pipeline stage;
- derivation: candidate derived from excerpt, finding derived from candidates.

Recommended future fields:

```yaml
extraction:
  extracted_by: claude-or-human
  extracted_at: 2026-06-14
  extraction_method: manual|llm|parser|paperqa
  model: null
  prompt_ref: null
  source_excerpt: S-001:p1
```

Caramel implication:

- This is valuable for ingestion audit and expert trust.
- It should not be required for current P1-P3 findings unless needed.

## Finding 12: FAIR Supports Persistent IDs, Rich Metadata, Qualified Links, And Detailed Provenance

FAIR principles are not a direct build spec, but they back several Caramel instincts:

- globally unique/persistent IDs;
- rich metadata;
- searchable indexes;
- qualified references;
- detailed provenance.

Caramel implication:

- Stable IDs are not ceremony; they enable audit and updates.
- Future generated indexes are FAIR-aligned, but should remain generated views.
- Qualified references matter: `supported_by` should say how a source supports a claim, not just that it is related.

## Finding 13: Assurance Cases Are A Strong Model For Future Audit Reports

OMG SACM defines assurance cases as auditable claims, arguments, and evidence supporting that a system/service satisfies requirements. This is close to Caramel's future audit surface.

Caramel implication:

- Do not expose ontology internals in audits.
- Present audits as assurance mini-cases:
  - top claim: "this domain-critical change is warranted";
  - subclaims: cited finding, invariant test, no stale support;
  - evidence: local source excerpts and gate verdicts;
  - assumptions: explicit flagged assumptions;
  - defeaters: dirty/disputed/review-required items.

This can make audit reports legible to senior engineers and domain experts.

## Finding 14: Argument Mining Is Useful As A Lens, But Too Fragile As An Early Automation Dependency

Scientific argumentation mining aims to identify argumentative discourse units and relations in scholarly texts. Current literature notes hard problems such as implicit statements, domain knowledge, discourse connectors, and inconsistent annotation.

Caramel implication:

- Borrow the idea of claim/evidence/support/conflict relations.
- Do not depend on automated argument mining for MVP correctness.
- Use LLMs as proposers, not authorities, consistent with current P4 thinking.

Potential future use:

- Candidate extraction assistant.
- Contradiction proposal.
- Duplicate/near-duplicate finding proposal.
- Human adjudication queue seeding.

## Finding 15: Software-Engineering Evidence Synthesis Supports Hybrid Search And Grey Literature

Software-engineering literature reviews often combine database search and snowballing. Multivocal literature reviews include grey literature, such as blog posts and white papers, because industry practice may not be captured in academic papers.

Caramel implication:

- For coding-agent domains, do not restrict ingestion to academic papers.
- Include standards, benchmark docs, repo docs, issue discussions, API docs, regulatory docs, and high-quality technical reports.
- But every non-academic source needs source-integrity metadata and possibly lower confidence unless human-checked.

Recommended source categories:

```text
academic_paper
benchmark_doc
standard
regulation
api_doc
dataset_doc
technical_report
repo_doc
issue_or_discussion
expert_note
```

## Finding 16: The Memo's Tech Stack Should Be Staged, Not Adopted Wholesale

The memo recommends:

- markdown + YAML as canonical store;
- generated SQLite;
- DuckDB analytics;
- semantic vector index;
- optional graph DB later.

Current Caramel locks the core to files + git + in-memory graph. The memo stack is still useful, but the order matters.

Recommended staging:

| Stage | Storage/index choice | Why |
|---|---|---|
| Current P1-P3 | Markdown + YAML + in-memory NetworkX | Proves deterministic warrant core. |
| After P2/P3 if useful | Graphify-compatible graph export | Makes route/stale graphs inspectable without becoming canonical. |
| After MVP viability proof | Generated SQLite read model | Search/filter/reporting over findings and sources. |
| Later | DuckDB | Analytics over benchmark runs, contested areas, stale dependencies. |
| Later | Vector index | Candidate discovery and ingestion assist, never eligibility. |
| Much later | Neo4j or graph DB | Only if graph traversal/impact analysis becomes a real bottleneck. |

Caramel implication:

- The memo tech stack would make the system more potent as a knowledge product.
- It should not be allowed to make the truth model less inspectable.

## Mapping Memo Phases To Standards And Caramel Actions

| Memo phase | Closest prior art | Caramel action |
|---|---|---|
| Domain orientation | Scoping reviews, SKOS, OBO, competency questions | Add small domain maps after MVP viability. |
| Project scope | Cochrane review objectives and eligibility criteria | Add `scope.md` per demo/domain project. |
| Research-question decomposition | PICO/PCC/FINER, competency questions | Add `RQ-*.md` with downstream code/test obligation fields. |
| Source ingestion | PRISMA-S, Cochrane search documentation, PROV | Add `search_run` and richer source metadata later. |
| Paper clustering | Cochrane grouping for synthesis, scoping evidence maps | Add `CL-*.md`; use to avoid false contradictions. |
| Single-paper extraction | Data extraction forms, argument mining | Add upstream `C-*.md` candidate files, not routeable findings. |
| Cross-paper synthesis | Systematic synthesis, GRADE/CERQual | Promote only synthesized, scoped claims to FINDINGS-SPEC. |
| Atomic finding creation | Nanopublications, PROV, current FINDINGS-SPEC | Keep `knowledge/findings/F-*.md` as routeable output. |
| Contradiction handling | GRADE inconsistency, argument conflict, JTMS | Keep current `contradicts` lifecycle; add cluster-aware proposal later. |
| Context compilation | Current Caramel router/gate | P2/P3 remain the warrant core. |

## Recommended Build Sequence After MVP Viability

Do this only after `MVP-VIABILITY.md` passes.

### Step 1: Manual Ingestion Protocol For One Demo Domain

Create process artifacts by hand:

```text
knowledge/ingestion/scicode-ising/
  domain-map.md
  scope.md
  research-questions/RQ-001.md
  search-runs/SR-001.md
  clusters/CL-001.md
  candidates/C-001.md
  synthesis/SYN-001.md
```

Then promote only the final findings into:

```text
knowledge/findings/F-*.md
```

### Step 2: Graphify Export If Inspection Hurts

If route/dirty graphs are difficult to inspect, add Graphify-compatible generated artifacts:

```text
knowledge/indexes/graph.generated.json
```

Constraints:

- generated only;
- reproducible;
- never canonical;
- no product dependency on Graphify for validation/routing.

### Step 3: Generated SQLite Read Model If Querying Hurts

Add SQLite only if file scans become friction:

```text
knowledge/indexes/findings.generated.sqlite
```

Use it for:

- filtering;
- search;
- dashboards;
- route-packet inspection.

Never use it for:

- deciding `verified`;
- replacing markdown;
- hiding uncertainty.

### Step 4: Ingestion Validators

After the manual protocol works, add light validators for upstream artifacts:

- RQ has downstream obligation.
- Candidate has source locator.
- Cluster has cluster basis.
- Synthesis declares candidate inputs.
- Promotion to finding requires explicit synthesis decision.

These validators should not block the existing P1-P3 core.

## Schema Recommendations

Do not expand core FINDINGS-SPEC yet.

Recommended near-term rule:

- `knowledge/findings/F-*.md` remains the only routeable claim format.
- Ingestion artifacts are upstream process files.
- Candidate findings cannot be routed.
- Research questions and clusters influence synthesis, not routing.

Possible later schema changes if proven:

- Add `applies_to_scope`.
- Add `source_work_id` / `report_id` split.
- Add `search_run_id`.
- Add `applicability_basis`.
- Add `cluster_basis` link for synthesized findings.

## Open Questions

1. Should the first manual ingestion trial use 2D Ising or tobramycin?
2. Should `candidate_finding` be a `C-*.md` upstream file forever, or eventually a formal node type?
3. Should `research_question` become a routeable object, or remain authoring metadata?
4. Should generated SQLite be allowed as soon as the MVP proof passes, or only after the first ingestion demo?
5. How strict should search logging be for non-academic sources such as API docs and GitHub issues?
6. Should confidence eventually include GRADE-like indirectness/imprecision fields, or is current `confidence_basis` enough?

## Practical Recommendation

For now:

1. Finish P1-P3.
2. Run `MVP-VIABILITY.md`.
3. If it passes, use this file and `memo_research.md` to design a one-domain manual ingestion protocol.
4. Keep upstream ingestion artifacts separate from routeable findings.
5. Add Graphify export before SQLite/vector if graph inspection is the immediate pain.
6. Add SQLite/vector/DuckDB only after the warrant proof, as generated read models.

The memo's ideas are good. The danger is not that they are wrong. The danger is letting ingestion infrastructure arrive before the warrant core has proven that it changes hard-domain coding outcomes.
