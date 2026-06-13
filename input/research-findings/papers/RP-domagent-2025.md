# Research Paper Digest: DomAgent — Knowledge Graphs and Case-Based Reasoning for Domain-Specific Code Generation

_ID: RP-domagent-2025 · Digested: 2026-06-12 · Stage 01 (Domain Research)_

> **R2 integrity fix:** DomAgent is a **2026** paper (arXiv:2603.21430, submitted 2026-03-22; v2 2026-03-25), accepted at **AAMAS 2026 Extended Abstract** — ID slug `-2025` retained for link stability only. It is an extended abstract (bleeding-edge, ~3 months old at research time), not settled prior art; lower confidence accordingly. Authors: Wang, Parthasarathy, Feldt, Yu.

## Citation
Wang, Parthasarathy, Feldt, Yu (**2026**). "DomAgent: Leveraging Knowledge Graphs and Case-Based Reasoning for Domain-Specific Code Generation." arXiv:2603.21430 (AAMAS 2026 EA). https://arxiv.org/html/2603.21430
Accessed: 2026-06-12. Full HTML read. (DS-1000 +7.6pp / 58.6% figures consistent with the paper but not independently re-derived from the table — treat as the paper's own claim.)

## Problem & motivation
Standard RAG for code generation retrieves semantically similar code snippets but lacks structured domain knowledge. DomAgent is claimed to be "the first agent system for domain-specific code generation that integrates structured knowledge (top-down) with case-based reasoning (bottom-up)." The target domain: software libraries and APIs (DS-1000 benchmark, Truck CAN signal).

## Method / approach

**Knowledge Graph structure:**
- Package-level root nodes (one per software package)
- Function-level child nodes, clustered via k-means based on semantic embeddings
- Edges: package-function dependencies, invocation patterns
- KG is code-structural (packages/functions/parameters), not domain-epistemic

**DomRetriever (dual retrieval):**
- Top-down: similarity search over KG nodes → structured domain knowledge
- Bottom-up: embedding search over case library → similar code examples
- LLM-guided refinement: agent uses tool calls (`<search_kg>`, `<search_case>`) to refine retrieved items based on overlap between retrieved knowledge and selected cases

**Code generation:**
- Retrieved KG knowledge + refined cases concatenated with task description
- Separate code-generation LLM synthesizes final code

## Key results

- DS-1000 (data science APIs): DomAgent + LLaMA3.1-8B: 40.5% vs. baseline ~38%; DomAgent + GPT-4o: 58.6% (+7.6% over GPT-4o baseline)
- Truck CAN Signal (real-world): 96.64% with Qwen2.5-7B; near-matching GPT-4o+DomRetriever (98.04%)

## Stated limitations
- KG is code-structural, not domain-epistemic: cannot represent "tobramycin V2 should be <20 L"
- LLM-guided refinement uses heuristic overlap matching, not independent verification
- No status lifecycle for knowledge facts (no draft/verified/disputed)
- No cite-or-flag: code generation can use retrieved knowledge without citing source
- No contradiction detection

## Datasets / benchmarks / systems
- DS-1000: 1000 data science tasks from 7 Python libraries
- Truck CAN Signal: proprietary real-world benchmark (trucking domain)
- LLaMA3.1-8B, GPT-4o, Qwen2.5-7B evaluated

## Architectural implications (from THIS paper)

| Implication | What it means for the software | Confidence | Promoted to finding |
|---|---|---|---|
| KG-structured domain knowledge improves over pure RAG for domain-specific code | Domain knowledge graph routing is validated; caramel's routing closure is well-grounded | corroborated | RF-2026-06-12-005 |
| DomAgent lacks verification: closest prior art but missing the seam | The verified-knowledge layer (status lifecycle + excerpt hashes + cite-or-flag) is unique to caramel | established | RF-2026-06-12-005 |

## Atomic claims

- [x] KG-guided retrieval: +7.6pp over GPT-4o baseline on DS-1000 — knowledge graph improves domain code generation — tags: [domain-code-generation, knowledge-graph, retrieval] → RF-2026-06-12-005
- [x] DomAgent lacks claim verification: no cite-or-flag, no status lifecycle, no excerpt hashes — tags: [competitive-intel, seam, verification-gap] → RF-2026-06-12-005
- [ ] k-means clustering of function nodes by semantic embedding — KG construction approach — tags: [knowledge-graph, clustering]
- [ ] LLM-guided refinement: overlap filtering between retrieved knowledge and cases — tags: [retrieval, refinement]

## Citations followed outward

- **DS-1000 benchmark** — noted (standard domain-code benchmark; confirms domain code is harder than HumanEval)
- **GraphRAG (Edge et al. 2024)** — followed → RP-graphrag-edge-2024 (separate digest for comparison)
- **Knowledge Graph Based Repository-Level Code Generation (2505.14394)** — deferred (closely related; DomAgent is the most relevant instance)

## Evidence quality
Medium. arXiv preprint (2025); not yet peer-reviewed as of research date. Results on DS-1000 are plausible (+7.6pp) but not dramatically different from baseline. Real-world benchmark (Truck CAN) supports validity. Missing the key verification mechanism makes it a useful contrast case, not a direct predecessor.

## Cross-references
- Concepts touched (in CONCEPTS.md): Code-structural vs. domain-epistemic knowledge graph, Knowledge routing without verification
- Related findings: RF-2026-06-12-005
