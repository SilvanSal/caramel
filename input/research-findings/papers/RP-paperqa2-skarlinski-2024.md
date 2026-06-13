# Research Paper Digest: PaperQA2 — Language Agents Achieve Superhuman Synthesis of Scientific Knowledge

_ID: RP-paperqa2-skarlinski-2024 · Digested: 2026-06-12 · Stage 01 (Domain Research)_

> Full digest — deep read, structured for reuse across rounds.

## Citation
Skarlinski et al. (2024). "Language agents achieve superhuman synthesis of scientific knowledge." arXiv:2409.13740. https://arxiv.org/abs/2409.13740
Accessed: 2026-06-12. Full HTML version read: https://arxiv.org/html/2409.13740v1

## Problem & motivation
Prior scientific RAG systems hit a quality ceiling from: (a) single-pass retrieval with no iterative refinement, (b) abstract-only ingestion missing localized claims, (c) no citation graph exploitation, (d) no calibrated abstention (always answers even when uncertain). The paper asks: can a language agent match or exceed PhD-level human experts on real-world literature research tasks without access restrictions?

## Method / approach

**Three-phase agentic pipeline with dynamic tool selection:**

**Phase 1 — Paper Search:**
- Agent generates keyword queries with optional year ranges
- Queries Semantic Scholar API; retrieves top-12 candidate papers per query
- Parses PDFs using Grobid: extracts sections, tables (XML), and figures separately (section-aware)
- Chunking: per section (Grobid sections); overlapping fallback (2,250 tokens, 750 char overlap) where needed
- Embedding: hybrid — OpenAI text-embedding-3-large (dense) concatenated with 256-dim sparse keyword vectors (tiktoken-based modulus encoding)
- Average 14.5 papers parsed per question; 1.26 searches per question

**Phase 2 — Gather Evidence (Reranking and Contextual Summarization = RCS):**
- Dense cosine-similarity retrieval of top-k chunks
- LLM reranker evaluates each chunk: outputs relevance score 0-10 + 300-word contextual summary
- RCS compresses text 5.6x; ~95% key passage recall at depth k=20 regardless of embedding model
- Without RCS: embedding model choice dominates accuracy. With RCS: embedding choice is secondary
- Optimal depth: 20 chunks evaluated (accuracy saturates 20-30)
- Ablation: RCS removal → significant accuracy decrease (p=0.014 for depth 1→10 gain)

**Phase 3 — Citation Graph Traversal (conditional):**
- Trigger: papers with RCS score ≥8
- API calls: Semantic Scholar (forward citations = papers that cite source), Crossref (backward citations = source's references)
- Deduplication: case-folded titles + lowercased DOIs
- Overlap filter: α=1/3 → citations appearing in ≥⌈α×|Dprev|⌉ source papers retained
- Effect: +4-6pp accuracy, no precision harm. 46% of questions trigger traversal.
- Insight: citation graph "mirrors how scientists interact with literature" — forward = newer follow-up, backward = foundational

**Phase 4 — Generate Answer:**
- Top-15 RCS summaries (optimal: top-5 for accuracy) injected into final LLM prompt
- Output: Wikipedia-style cited prose with citation keys `(pqac-xxxx)` → source passages
- System chooses "insufficient information" when evidence insufficient (21.9% abstention rate)

**Dynamic tool selection:**
Agent decides tool call order. Ablation: dynamic → 60% accuracy, 79% recall. Fixed → 54%, 71%.

## Key results

**LitQA2 benchmark (248 questions, answers in paper body not abstract):**
| System | Precision | Accuracy | Abstention |
|---|---|---|---|
| PaperQA2 | 85.2% | 66.0% | 21.9% |
| Human experts (PhD, n=8) | 64.3% | 63.1% | ~15% |
| GPT-4-Turbo (no RAG) | ~40% | ~35% | — |

**WikiCrow (240 Wikipedia gene articles):**
- WikiCrow vs. Wikipedia: 13.5% vs. 24.9% unsupported citations; 3.5% vs. 13.6% uncited statements
- Generation: 491.5s/article, $4.48±$1.02/article

**ContraCrow (93 biology papers):**
- 2.34±1.99 contradictions per paper; 70% expert-validated
- ContraDetect: ROC-AUC 0.842; threshold ≥8 → 73% accuracy, 88% precision, 7% FPR

## Stated limitations
- RCS requires high-performing LLMs (GPT-4-Turbo, Claude-Opus); GPT-3.5/Llama3-70B degrade accuracy
- High cost: $4.48/article; not suitable for high-throughput, cost-sensitive applications
- ContraCrow-human agreement: 60.4% vs. human-human 75.5% — overconfident
- Parsing quality more important for table-heavy tasks (WikiCrow) than text QA (LitQA2)
- Run-to-run non-determinism (LLM variability)

## Datasets / benchmarks / systems
- LitQA2: 248 QA pairs, PhD-level annotators, $3-12/question incentives, full internet access
- WikiCrow: 240 randomly-selected Wikipedia gene articles
- ContraDetect: derived from LitQA2, human expert validation of contradiction claims
- Semantic Scholar, Crossref, Unpaywall APIs for paper retrieval and citation traversal

## Architectural implications (from THIS paper)

| Implication | What it means for the software | Confidence | Promoted to finding |
|---|---|---|---|
| Dynamic tool ordering beats fixed pipeline by 6-8pp | Research stage must implement agentic loop (not fixed sequence); relay mechanism is correct implementation | established | RF-2026-06-12-001 |
| RCS (LLM reranking) is the accuracy-determining step, not embedding model | Before accepting a `supported_by` passage, LLM must evaluate it for relevance/faithfulness; embedding similarity alone insufficient | established | RF-2026-06-12-001 |
| Citation graph traversal adds 4-6pp at 46% coverage | Citation-following protocol is well-grounded; overlap filter (α=1/3) is a sound heuristic | established | RF-2026-06-12-001 |
| 21.9% calibrated abstention improves precision | "Insufficient information" is a first-class output; maps to `type: assumption` in FINDINGS-SPEC | established | RF-2026-06-12-004 |
| ContraCrow overconfidence (60.4% vs. 75.5% human agreement) | No auto-resolution of contradictions; humans must adjudicate | established | RF-2026-06-12-002 |

## Atomic claims
Each is a candidate finding; architecturally-relevant ones tagged.

- [x] Dynamic tool ordering: accuracy 60%, recall 79% vs. fixed 54%, 71% — tags: [agentic-rag, pipeline-design, retrieval] → RF-2026-06-12-001
- [x] RCS depth k=20: ~95% key passage recall regardless of embedding model — tags: [rcs, reranking, full-text-ingestion] → RF-2026-06-12-001
- [x] Citation traversal: +4-6pp accuracy, no precision harm, 46% of questions — tags: [citation-graph, traversal] → RF-2026-06-12-001
- [x] ContraCrow: 2.34±1.99 contradictions/paper, 70% expert-validated, 88% precision at ≥8 — tags: [contradiction-detection, contracrow] → RF-2026-06-12-002
- [x] 21.9% abstention rate on LitQA2; 85.2% precision achieved — tags: [calibration, abstention] → RF-2026-06-12-004
- [ ] Grobid section-aware chunking reduces gene conflation 6/40 → 2/171 (p<0.001) — tags: [parsing, structured-data, claim-locators]
- [ ] WikiCrow: 86.1% citation precision vs. 71.2% for Wikipedia — tags: [citation-faithfulness]
- [ ] Hybrid embedding (dense + 256-dim sparse): embedding choice secondary at RCS depth ≥20 — tags: [embedding, retrieval]
- [ ] RCS text compression 5.6x — enables examining much more text per question within token budget — tags: [rcs, token-efficiency]

## Citations followed outward

From the paper's reference list:
- **Semantic Scholar API** — followed (load-bearing for retrieval tool implementation) → noted in RF-2026-06-12-001
- **Grobid (scientific PDF parser)** — followed (tooling choice for section-aware chunking) → noted, not a separate finding (implementation detail)
- **LitQA2 benchmark design** — this paper creates LitQA2; foundational for the benchmark → summarized inline
- **ContraDetect benchmark** — derived from LitQA2; covered in this digest
- **OpenAI text-embedding-3-large** — deferred (embedding model choice; secondary given RCS)
- **LiteLLM** — deferred (framework agnosticism; implementation detail)
- **Unpaywall API** — deferred (paper access; tooling)

## Evidence quality
High. Peer-reviewed preprint (arXiv 2024), FutureHouse research team (well-resourced). Human expert comparison is rigorous ($3-12/question, n=8 PhD annotators). Ablation studies well-designed (one variable at a time). Generalization check: new LitQA2 questions post-engineering show no overfitting. Known limitation: cost ($4.48/article) limits high-throughput use.

## Cross-references
- Concepts touched (in CONCEPTS.md): Agentic RAG loop, Reranking and Contextual Summarization (RCS), Citation graph traversal, Calibrated abstention, ContraCrow contradiction detection
- Related findings: RF-2026-06-12-001, RF-2026-06-12-002, RF-2026-06-12-004
