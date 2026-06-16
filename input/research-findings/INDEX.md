# Research Findings Index

_Auto-maintained by the Domain-Researcher. Updated after every new finding is written._
_Last updated: 2026-06-16 (**competitive deep-dive round** — Probably/a16z deterministic-validator category, verification-primitive commoditization, build-time-grounding landscape) · Total findings: 24 · Critical: 17 · With architectural impact: 23_

---

## Quick-filter tables

### By relevance (highest first)

| ID | Title | Category | Confidence | Arch. impact | Provenance | Status |
|---|---|---|---|---|---|---|
| RF-2026-06-16-023 | Verification primitives commoditized (FutureAGI/HHEM/Lynx/Luna; Cleanlab TLM self-confidence acqui-hired) — moat = durable corpus + JTMS, not the primitives | competitive-intel | established | yes | domain-intrinsic | active |
| RF-2026-06-16-024 | Build-time-grounding landscape — Tessl ($125M) double-pivot to SKILL.md package manager (intent/quality/security, not evidence); evidence-verified cell unoccupied; Tessl = only down-stack threat | competitive-intel | established | yes | domain-intrinsic | active |
| RF-2026-06-16-022 | Deterministic-validator-over-LLM is a funded category (Probably/a16z $9M, Code Metal $125M, AUI) — validates weak-model+strong-harness thesis | competitive-intel | established | yes | domain-intrinsic | active |
| RF-2026-06-12-001 | PaperQA2 agentic retrieval loop — RCS + citation graph (R2: superseded by PaperQA3/Kosmos; p-value fixed) | algorithmic-constraint | established | yes | domain-intrinsic | active |
| RF-2026-06-12-002 | ContraCrow contradiction detection — 2.34/paper, 70% validated | algorithmic-constraint | established | yes | domain-intrinsic | active |
| RF-2026-06-12-003 | SciCode — 4.6% (2024 baseline); ~58% in 2026; knowledge deficits drive failures (R2: author=Tian) | failure-mode | established | yes | domain-intrinsic | active |
| RF-2026-06-12-004 | Calibrated abstention — 21.9% PaperQA2 abstention rate | domain-concept | established | yes | domain-intrinsic | active |
| RF-2026-06-12-005 | Verified-knowledge-layer seam — moat RESTATED (R2: cite-or-flag no longer unique) | competitive-intel | established | yes | user-example-specific | active |
| RF-2026-06-12-006 | PKGPT tobramycin V2 = 149 L — silent failure (R2: 2026; warfarin 3rd dataset; 13.2 L unverified) | failure-mode | corroborated | yes | domain-intrinsic | active |
| RF-2026-06-12-007 | Benchmark domain candidates — popPK and scientific numerics | domain-concept | corroborated | no | user-example-specific | active |
| RF-2026-06-12-008 | How SOTA stores knowledge — Kosmos shared world model + PaperQA3; per-claim traceability, no contradiction store | data-model | established | yes | domain-intrinsic | active |
| RF-2026-06-12-009 | GROUNDING.md (2026) does cite-or-flag + domain constraints — moat restated; six-mechanism matrix | competitive-intel | established | yes | domain-intrinsic | active |
| RF-2026-06-12-010 | Storage format for FINDINGS-SPEC — nanopublications (RDF) prior art; markdown defensible, informed | data-model | established | yes | domain-intrinsic | active |
| RF-2026-06-12-011 | 2026 SciCode re-baseline — ~56-60% SOTA; background still lifts; thesis reframed | failure-mode | established | yes | domain-intrinsic | active |
| RF-2026-06-12-012 | Silent-failure broadened — Judge Agent: 42% silently wrong across 12 domains (2026) | failure-mode | established | yes | domain-intrinsic | active |
| RF-2026-06-12-013 | Disconfirming pass — automated validation vs curation, long-context, atomic-vs-prose unproven | failure-mode | corroborated | yes | domain-intrinsic | active |
| RF-2026-06-12-014 | Agentic-loop fork — relay loop now, shared-store as scale upgrade | algorithmic-constraint | corroborated | yes | domain-intrinsic | active |
| RF-2026-06-12-015 | Build-vs-integrate — self-host PaperQA2, delegate life-sci discovery to FutureHouse, borrow nanopub/Kosmos/GROUNDING.md; BUILD only the knowledge layer + gate (R3) | competitive-intel | established | yes | domain-intrinsic | active |
| RF-2026-06-13-016 | Faithfulness = entailment, not existence — passage→claim needs an entailment verdict, not just an excerpt hash (AIS/NLI) | algorithmic-constraint | established | yes | domain-intrinsic | active |
| RF-2026-06-13-017 | Atomicity = decontextualized minimality + `verifiable` (Molecular Facts; not maximal splitting) | data-model | corroborated | yes | domain-intrinsic | active |
| RF-2026-06-13-018 | Confidence from the evidence record, NOT model self-confidence (entropy unsafe; confident hallucinations) | algorithmic-constraint | established | yes | domain-intrinsic | active |
| RF-2026-06-13-019 | Synthesis needs a derivation-entailment check (does the claim follow from parents?) | data-model | corroborated | yes | domain-intrinsic | active |
| RF-2026-06-13-020 | Status lifecycle + dirty-propagation IS a JTMS; contradiction draft→confirmed→rejected, human-adjudicated | data-model | corroborated | yes | domain-intrinsic | active |
| RF-2026-06-13-021 | claim→code honor-check + invariant→test non-vacuity (trivial-spec problem; indirect/formal-methods) | algorithmic-constraint | corroborated | yes | domain-intrinsic | active |

### By category

| Category | Count | Critical | IDs |
|---|---|---|---|
| algorithmic-constraint | 6 | 5 | RF-2026-06-12-001, RF-2026-06-12-002, RF-2026-06-12-014, RF-2026-06-13-016, RF-2026-06-13-018, RF-2026-06-13-021 |
| failure-mode | 5 | 5 | RF-2026-06-12-003, RF-2026-06-12-006, RF-2026-06-12-011, RF-2026-06-12-012, RF-2026-06-12-013 |
| domain-concept | 2 | 1 | RF-2026-06-12-004, RF-2026-06-12-007 |
| competitive-intel | 6 | 5 | RF-2026-06-12-005, RF-2026-06-12-009, RF-2026-06-12-015, RF-2026-06-16-022, RF-2026-06-16-023, RF-2026-06-16-024 |
| data-model | 5 | 2 | RF-2026-06-12-008, RF-2026-06-12-010, RF-2026-06-13-017, RF-2026-06-13-019, RF-2026-06-13-020 |
| performance-cliff | 0 | 0 | — |
| processing-pipeline | 0 | 0 | — |
| interop-standard | 0 | 0 | — |
| regulatory | 0 | 0 | — |
| ux-pattern | 0 | 0 | — |
| security | 0 | 0 | — |

### Architectural constraints (Architect's fast-path)

Subset of findings where `architectural-impact: true`. The Architect (Stage 04) reads this section first.

| ID | Constraint introduced | Affects stages | Confidence |
|---|---|---|---|
| RF-2026-06-12-001 | Research stage must implement dynamic tool ordering (agentic loop), not fixed pipeline; RCS pattern (LLM reranking) required before accepting `supported_by` passage; citation traversal conditional on evidence score | 01 (research stage design) | established |
| RF-2026-06-12-002 | `contradicts` edge must trigger adjudication item immediately; adjudication queue schema must be in FINDINGS-SPEC Phase 1 (draft edge support); no auto-resolution of contradictions | Phase 1 (spec), Phase 2 (agents) | established |
| RF-2026-06-12-003 | Benchmark test cases must be domain-specific (reproduce known numerical results, not just compile/run); routing must be per-slice (dependency closure), not per-session | Deferred benchmark design, Phase 1 routing | established |
| RF-2026-06-12-004 | Research stage must produce `type: assumption` when evidence absent; open assumptions must surface in round files; `assumption_risk` required for all `type: assumption` findings | 01, Phase 1 validation | established |
| RF-2026-06-12-005 | `supported_by.excerpt_sha256` must be required (not optional) for `kind: evidence`; cite-or-flag must be enforced at gate (not convention); status lifecycle complete in Phase 1 schema | Phase 1 (FINDINGS-SPEC validator, gate validator) | established |
| RF-2026-06-12-006 | Benchmark test suite must check physiological plausibility bounds for popPK domain; PK findings must specify numerical bounds (not vague ranges) | Deferred benchmark design | corroborated |
| RF-2026-06-12-002 (R1-D update) | `contradicts` edge schema: `{id, status: draft\|confirmed\|rejected, proposed_by}`; gate blocks `verified` while any `draft` contradiction edge exists; draft-edge support is Phase-1 schema requirement (LLM agents that propose edges are Phase 2) | Phase 1 (FINDINGS-SPEC schema) | established |
| RF-2026-06-12-005 (R1-G update) | `excerpt_sha256` required for HTML/arXiv sources (gates `kind: evidence`); optional for paywalled PDFs (Grobid not a Phase-1 blocker). Fallback: optional everywhere in Phase 1, required in Phase 2 | Phase 1 (FINDINGS-SPEC validator) | established |
| RF-2026-06-12-007 (R1-locked) | Primary benchmark domain = SciCode 2D Ising/Metropolis (exact answer kT/J ≈ 2.269, public harness + gold solutions). Stretch = popPK via PKPy. Final task set locked at benchmark-planning time | Deferred benchmark design | corroborated |
| RF-2026-06-12-008 | Provenance records two-kind origin (source vs computed/derived) per claim; `kind: synthesis` defaults to lower confidence (interpretation = least reliable tier, 57.9%); `contradicts` is additive over SOTA | Phase 1 (schema) | established |
| RF-2026-06-12-009 | Moat language = "first to bundle [atomic+verified+locator-hashed+per-slice-routed+gate] for build-time grounding," NOT "no one has cite-or-flag"; consider HC/CP error-vs-warning split | positioning, Phase 1 | established |
| RF-2026-06-12-010 | FINDINGS-SPEC must state markdown-over-RDF rationale citing nanopublications; keep assertion/provenance/identity/contested-ness as separated facets; reuse nanopub versioning/retraction for the lifecycle | Phase 1 (FINDINGS-SPEC) | established |
| RF-2026-06-12-011 | Problem statement uses 2026 SOTA (~58%) as headline + 4.6% as labeled historical baseline; Phase-0 ablation must run on 2026 frontier models; (b)-vs-(c) delta is the decisive metric | domain.md, Deferred benchmark | established |
| RF-2026-06-12-012 | Numerical-stability/regime violations (CFL) are a hallucination-trap class; domain-specific validation doubly confirmed as test mechanism | Deferred benchmark, hallucination-traps | established |
| RF-2026-06-12-013 | CONCEPTS.md "Contested by" column must carry disconfirming entries; Phase-0 tests (c)>(b) as genuinely uncertain; position semantic grounding as complementary to automated validation | Stage 01, Deferred benchmark, positioning | corroborated |
| RF-2026-06-12-014 | Stage-01 research engine = relay loop (Phase 1); shared-store concurrency over the findings corpus = Appendix-class scale upgrade, not a rewrite | 01 (research engine) | corroborated |
| RF-2026-06-12-015 | Self-host PaperQA2 (Apache-2.0) for caps 1–4 — Stage-01 is a thin driver, not a built engine; delegate life-sci discovery to FutureHouse (Apache-2.0 client); BORROW nanopub/Kosmos/GROUNDING.md designs; reuse SciCode harness; BUILD only the knowledge layer + per-slice gate; moat = A (integration) framed with C; no Apache-2.0 conflicts | 01 (research engine), Phase 1, positioning, deferred benchmark | established |
| RF-2026-06-13-016 | `supported_by[]` must add an `entailment` verdict (`support\|partial\|neutral\|contradict`); `support` required for `verified`; excerpt-hash kept as tamper floor; local-NLI proposer + human on `partial` | Phase 1 (FINDINGS-SPEC validator, gate) | established |
| RF-2026-06-13-017 | `claim` = one decontextualized checkable predicate + required qualifiers (reject bare conjunctions); add `verifiable: bool`; `verifiable:false` cannot be `kind: evidence` | Phase 1 (FINDINGS-SPEC validator) | corroborated |
| RF-2026-06-13-018 | `confidence` derived from structured `confidence_basis` (entailment, integrity, evidence_count, contradiction_scan, parent_floor, human_signoff); NEVER model self-report; conformal deferred | Phase 1 (schema) | established |
| RF-2026-06-13-019 | `kind: synthesis` adds `derivation_entailment` verdict (claim follows from parents?); neutral/contradict blocks `verified`; keep confidence≤min(parents) | Phase 1 (FINDINGS-SPEC) | corroborated |
| RF-2026-06-13-020 | Name the Level-2 engine a JTMS; retraction (`disputed`/`superseded`/`integrity:red`/confirmed-contradiction) dirties dependents; `contradicts` inline `{id,status,proposed_by}`, confirm human-only | Phase 1 (schema, propagation) | corroborated |
| RF-2026-06-13-021 | `implemented_by[]` adds optional `honor_verdict` (review-assist v1, no formal gate); `claim_role: invariant` requires `non_vacuity_check` or `non_vacuity_rationale`; sources INDIRECT (formal-methods) | Phase 1 (schema), Phase 2 (judge) | corroborated |
| RF-2026-06-16-022 | Moat rests on the verification *oracle* (entailment-over-sources + JTMS), NOT the gate/propose-decide pattern (now commodity across Probably/Code Metal/AUI) | positioning, Phase 1 | established |
| RF-2026-06-16-023 | Moat language adds the runtime-vs-build-time axis; NLI entailment + contradiction engine specified as a SWAPPABLE component (may wrap DeBERTa/HHEM/Lynx) | positioning, Phase 1 | established |
| RF-2026-06-16-023 | Confidence-from-evidence-record promoted as a headline differentiator; Cleanlab TLM (model self-confidence) is the named foil | positioning, Phase 1 | established |
| RF-2026-06-16-023 | `contradicts` JTMS lifecycle (persisted, belief-revising) named a top differentiator vs compute-and-discard competitors (Consensus/Scite/ContraCrow) | Phase 1 (schema), positioning | established |
| RF-2026-06-16-024 | Positioning re-anchored to evidence-verified + deterministic-gate + regulated-domain; avoid "anti-hallucination for OSS APIs" (Tessl's turf) | positioning | established |
| RF-2026-06-16-024 | Gate must be deterministic (hard block), explicitly distinct from soft gates (test-pass, quality-score, system-prompt priority) | Phase 1 (gate) | established |
| RF-2026-06-16-024 | Caramel egress should target SKILL.md / GROUNDING.md-compatible artifacts (ride agent-context rails; emit, don't rival) | Phase 4 (export) | established |

### Open threads (unresolved questions)

Pulled from each finding's "Open threads" section. R1 answers (2026-06-12) resolved all high-priority threads.

**High priority — RESOLVED in R1:**
- [x] Should the Phase 1 adjudication queue use `status: draft` on the `contradicts` edge, or a separate queue file? — **Answer: inline draft status on `contradicts` edge (Q-R1-D=A)**
- [x] Which specific scientific subfields from SciCode are tractable for the deferred benchmark? — **Answer: 2D Ising / Metropolis (Q-R1-B=A)**
- [x] Does operator have NONMEM expertise for popPK benchmark arm (c)? — **Answer: partial; NONMEM dropped, PKPy used instead (Q-R1-A=C)**
- [x] SciCode Ising model vs. Haldane model — which is tractable for operator? — **Answer: Ising model (Q-R1-B=A)**
- [x] Both domains or one domain with 3-5 tasks? — **Answer: both provisionally; final set locked at benchmark-planning time (Q-R1-C=A)**
- [x] Is a Python-based PK model (PKPy) an acceptable substitute if NONMEM expertise unavailable? — **Answer: yes, PKPy is the popPK framework (Q-R1-A=C)**

**R4-raised (2026-06-16 competitive deep-dive):**
- [ ] Decide which open NLI engine (DeBERTa-MNLI / Vectara HHEM v1 / Patronus Lynx) caramel's entailment proposer wraps in Phase 1 — from RF-023 — _action: Stage 02 / step-research_
- [ ] Monitor Tessl Spec/Skill Registry for any factual/citation trust signal (Snyk-pattern extended from security → facts) = the encroachment signal that contests the seam — from RF-024 — _action: monitor / Phase 4_
- [ ] Monitor Probably's medical/precision roadmap for any move into source-grounded textual verification (only convergence vector narrowing the seam) — from RF-022 — _action: monitor / Phase 4_
- [ ] Decide Phase-4 egress targets (SKILL.md vs GROUNDING.md vs both) for emitting verified findings into agent context — from RF-024 — _action: Phase 4_
- [ ] Verify FutureAGI `ClaimSupport`/`ContradictionDetection` are shipped SDK classes vs glossary illustrations; confirm "Galileo AI→Alphabet" is the UI-design company (name-conflation) — from RF-023 — _action: Stage 02_

**Still open / deferred:**
- [ ] What is the right RCS depth for caramel's research stage given cost constraints (Claude API pricing)? — from RF-2026-06-12-001 — _action: defer to Stage 02_
- [ ] Does PaperQA2's hybrid sparse+dense embedding approach translate to caramel's file-based finding retrieval? — from RF-2026-06-12-001 — _action: defer to Stage 04_
- [ ] Is the Theophylline/Tobramycin dataset sufficient, or is a third drug class needed? — from RF-2026-06-12-006 — _action: defer to benchmark planning (low, deferred)_
- [ ] Snyk ToxicSkills: does skill-pack distribution plan need security review? — from Section 5 (domain.md) — _action: defer to Stage 04 / ecosystem phase_

**R2-raised (HIGH — operator-facing, see `research-round-R2.md`):**
- [ ] **Does atomic (c) beat prose (b) on 2026 frontier models?** — from RF-011, RF-013 — _action: Phase-0 kill-condition; flagged to operator_
- [x] **Moat repositioning** (cite-or-flag no longer unique) — from RF-009 — _action: Q-R2-A_ — **RESOLVED R3 (RF-015): A (integration-moat) framed with C (complementary infra); heavy API delegation sharpens, not dissolves, the moat_
- [ ] **Relay loop vs shared-store** for Stage-01 — from RF-014 — _action: Q-R2-B_
- [ ] **FINDINGS-SPEC markdown vs richer schema** (informed by nanopublications) — from RF-010 — _action: Q-R2-C_
- [ ] Is curation complementary to, or dominated by, automated numerical validation (Judge-Agent)? — from RF-013 — _action: Phase-0_
- [ ] 2026 magnitude of the scientist-background lift (unpublished) — from RF-011 — _action: measure in Phase-0_

### Dependency graph (which findings build on others)

```
RF-2026-06-12-001 (PaperQA2 agentic loop — foundational research pattern)
├── RF-2026-06-12-002 (ContraCrow — built on PaperQA2; capability 5 source)
│   └── RF-2026-06-12-005 (competitive seam — contradiction detection as differentiator)
├── RF-2026-06-12-004 (calibrated abstention — from LitQA2/PaperQA2 evaluation)
└── RF-2026-06-12-014 (agentic-loop fork — relay vs Kosmos shared-store)
    └── RF-2026-06-12-008 (Kosmos/PaperQA3 store — how SOTA persists knowledge)

RF-2026-06-12-003 (SciCode — silent correctness failure; general pattern)
├── RF-2026-06-12-006 (PKGPT — clinical/PK instance; warfarin/theophylline/tobramycin)
├── RF-2026-06-12-011 (2026 re-baseline — ~58% SOTA; thesis reframed)
│   └── RF-2026-06-12-012 (Judge Agent — 42% silent failure, 12 domains)
│       └── RF-2026-06-12-013 (disconfirming — validation vs curation)
└── RF-2026-06-12-007 (benchmark domain candidates — SciCode as candidate B)

RF-2026-06-12-005 (moat) ── RESTATED BY ──> RF-2026-06-12-009 (six-mechanism matrix, GROUNDING.md)
  └── REINFORCED BY (2026-06-16 competitive deep-dive) ──>
      RF-2026-06-16-022 (deterministic-validator category: Probably/a16z, Code Metal, AUI — validates weak-model+harness)
      RF-2026-06-16-023 (verification primitives commoditized: FutureAGI/HHEM/Lynx/Luna; TLM acqui-hired — seam = durable corpus + JTMS)
      RF-2026-06-16-024 (build-time-grounding landscape: Tessl double-pivot; evidence-verified cell empty; Tessl = down-stack threat)
RF-2026-06-12-008 (SOTA store) ── feeds ──> RF-2026-06-12-010 (storage format / nanopublications → FINDINGS-SPEC)

RF-2026-06-12-015 (build-vs-integrate) ── synthesizes ──> RF-001 (PaperQA2), RF-005/009 (moat→A), RF-008 (Kosmos), RF-010 (nanopub), RF-014 (relay-vs-shared-store)
  └── resolves Q-R2-A (moat = A framed with C) and the "use their API" instinct from Q-R2-C
```

### Superseded / retracted

_None at this time._

---

## How downstream stages use this index

| Stage | What they read | Why |
|---|---|---|
| 01 Domain-Researcher (follow-up rounds) | Full index + all findings | Iterative loop — adds findings, updates index |
| 03 Concept-from-Research (Agent B) | "By relevance" table → `provenance` column | Down-weights `user-example-specific` findings (RF-005, RF-007) so operator framing doesn't leak. Note: the R2 moat restatement (RF-009) is `domain-intrinsic` (literature-grounded), so it is NOT down-weighted |
| 04 Architect | "Architectural constraints" table → then full findings for those IDs | Must incorporate or explicitly reject each constraint |
| 05 Slice-Planner | "By category" table (filters: critical + significant) | Ensures slices don't cross constraint boundaries |
| 06 Step-Researcher | grep by tags matching slice's libraries/APIs | Surfaces relevant gotchas into knowledge.md |
| 08 Code-Reviewer | grep by tags matching diff's touched files | Verifies code respects known constraints |

**Tags quick reference for grep:**
- Research stage design: `paperqa2`, `paperqa3`, `kosmos`, `futurehouse`, `agentic-rag`, `retrieval`, `rcs`, `citation-graph`, `relay`, `shared-store`
- Knowledge layer schema / storage: `findings-spec`, `storage-model`, `nanopublications`, `rdf`, `markdown-not-rdf`, `world-model`, `contradiction-detection`, `cite-or-flag`, `routing-closure`, `provenance`
- Benchmark: `benchmark`, `silent-correctness`, `judge-agent`, `cfl`, `domain-knowledge`, `pharmacokinetics`, `warfarin`, `scientific-computing`, `sota-2026`, `re-baseline`
- Competitive / moat: `competitive-analysis`, `seam`, `moat`, `grounding-md`, `tessl`, `spec-kit-agents`, `domAgent`, `graphrag`, `superpowers`
- Build-vs-integrate / delegation: `build-vs-integrate`, `paperqa2`, `futurehouse`, `edison`, `kosmos`, `nanopublications`, `scicode`, `api-delegation`, `license`, `apache-2.0`
- Adversarial: `disconfirming`, `adversarial`, `contested`, `long-context`, `atomic-vs-prose`
