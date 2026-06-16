---
title: Competitor Landscape
status: living
owner: maintaining agent + operator
last-reviewed: 2026-06-16
supersedes:
  - input/landscape-report.md (banner-marked, kept in place for sealed Stage-03 refs)
  - reports/competitor-research-iris-ai.md (banner-marked)
fed-by: [RF-005, RF-009, RF-015, RF-022, RF-023, RF-024]
cascade: "Per KNOWLEDGE-MAP §4 — new competitive intel lands HERE; moat-moving items also update research/CONCEPTS.md moat row + domain.md Implication 7."
---

# Competitor Landscape — the single competitive source of truth

> This file consolidates what used to be scattered across **6 places**: `input/landscape-report.md`,
> `reports/competitor-research-iris-ai.md`, `specs/research/domain.md` §2/§4bis/§4ter, and the formal
> findings RF-005/009/015/022/023/024. Those remain as evidence/records; **this is the canonical view.**

## 1. The moat, in one paragraph

Caramel is **first to bundle [atomic + evidence-verified + locator-hashed + status-lifecycled +
per-slice-routed + cite-or-flag-gated] knowledge as a *durable corpus* for build-time grounding** —
as opposed to (a) runtime answer-scoring that's discarded, or (b) intent/consensus capture. The
defensible surface is the **integration + persistence (a JTMS) + a deterministic gate**, not any single
mechanism (entailment, contradiction, cite-or-flag are all commodity now) nor the gate pattern itself
(also commodity). For the **practical wedge**, the same machine is a **contract-rule warrant gate**:
private contract terms become source-backed claims an agent must cite or flag before approving an
invoice, a claim, or a billing decision.

## 2. Two framings, one mechanism

Caramel has two positioning framings over the *same* engine (findings + cite-or-flag gate + JTMS):

| Framing | Application | Lead benchmark | Competitor set |
|---|---|---|---|
| **Build-time grounding of hard-domain code** (original thesis) | scientific/clinical/financial code generation | SciCode (deferred) | Rings A–D below + pipeline hosts |
| **Contract-rule warrant gate** (current wedge — `current-decisions.md`) | high-stakes business decisions over private documents | construction invoice checking | enterprise-knowledge + CLM + construction below |

Same mechanism; different application and competitor set. The wedge is the current customer-traction
path; the code-grounding framing is the technical-credibility story.

## 3. The map

### 3a. Reliable-AI / build-time-grounding rings (code-grounding framing)

| Ring | Players | What they do | Caramel relationship | Finding |
|---|---|---|---|---|
| **D — Deterministic-validator infra** | **Probably** ($9M, a16z), **Code Metal** ($125M, $1.25B), **AUI** (Apollo-1) | LLM proposes → deterministic harness decides; "weak model + strong harness" | Validates the thesis. Their oracle is closed-world (computation traces / formal proofs / policy FSM); **no entailment-over-sources, no JTMS**. | RF-022 |
| **A — Runtime verification primitives** | **FutureAGI**, **Vectara HHEM**, **Patronus Lynx**, **Galileo Luna**; **Cleanlab TLM** (self-confidence, acqui-hired by Handshake) | NLI entailment / contradiction / groundedness gate as runtime eval | Commoditizes our *primitives*. They **score a live answer and discard it**; we persist a verified corpus. TLM = the unsafe self-confidence foil. | RF-023 |
| **B — Cited research agents** | **FutureHouse/PaperQA2** (+ ContraCrow config), **Elicit**, **Consensus**, **Scite** | atomic-ish cited claims + contradiction/agreement, for humans | PaperQA2 is our **dependency** (self-host). Contradiction is computed-and-discarded; ours is persisted+belief-revising. | RF-015, RF-023 |
| **C — Spec / build-time grounding** | **Tessl** ($125M; pivoted to a SKILL.md skills package manager), **GitHub Spec Kit**, **GROUNDING.md** | durable intent/consensus artifact to ground codegen | Tessl owns the slogan but captures **intent + quality + security, not evidence**. Only credible **down-stack threat**. | RF-024, RF-009 |

### 3b. Pipeline / host ecosystem (from `input/landscape-report.md`)

- **Superpowers** (~147k★), **GSD**, **Spec Kit**, **OpenSpec**, **BMAD** — enforce *process* discipline, not *knowledge* correctness. **Host ecosystems, not rivals**: caramel's research/knowledge skill pack runs *inside* them.
- **DomAgent** (KG + case-based codegen, +7.6pp DS-1000) — closest routing prior art, but **no verification layer** (confirms the seam).
- **Graphify** (MIT) — named substrate for the deferred graph engine; adopt, don't rebuild.

### 3c. Practical-wedge competitors (contract-warrant framing; from the Iris.ai report)

| Segment | Players | Caramel relationship |
|---|---|---|
| **Enterprise knowledge foundation** | **Iris.ai** (Axion/RSpace/Neuralith; ~€16M), Glean, Hebbia, Unstructured, LlamaIndex, Contextual AI, Vectara | **Don't compete on "AI knowledge foundation"** — better-capitalised, broader. Integrate/borrow ingestion; differentiate on the warrant gate. Iris.ai validates the market thesis *and* invalidates broad positioning. |
| **Contract intelligence / CLM** | Icertis, Ironclad, Evisort/Workday, Luminance, LegalOn | Mature CLM platforms. **Don't be a generic "AI contract review."** Opening = *post-contract operational checking* (contracts → executable warrant rules for invoices/claims/pricing). |
| **Construction contract & invoice** | **Document Crunch → Trimble** (acq. Apr 2026), Procore, Field Materials, inBuild | The strongest warning *and* validation: construction contract AI is **not empty**. Wedge = focused invoice-checking with auditable contract-rule warrants, **integrating beside** Procore/Trimble, not replacing them. |

## 4. Where caramel wins / is exposed

**Wins (the empty cell nobody occupies):** a durable, atomic, source-cited, **contradiction-tracked
(JTMS)** verified corpus, **deterministically gated** at build/decision time. Ring A scores-and-forgets;
Ring B is answer-time-for-humans; Ring C captures intent/consensus; the CLM/enterprise players extract
clauses/fields but don't make them **warranted, routed, stale-aware, cite-or-flag** objects.

**Exposed:**
- **Tessl** ($125M) could move down-stack from security/quality trust-signals to *factual* ones — the standing watch-item (the Snyk-pattern extended to facts).
- **Document Crunch/Trimble** owns construction distribution; "construction contract AI" is contested.
- **Verification primitives are commodity** — never sell entailment/contradiction/groundedness as the moat.
- **Ingestion is our missing half** — Iris.ai/Unstructured/LlamaIndex/Document Crunch already parse messy docs; caramel has no production extractor yet.

## 5. Positioning — do / don't

**Avoid:** "AI knowledge foundation", "trusted enterprise AI", "knowledge graph for regulated
enterprises", "AI contract review", "RAG with citations", "we do entailment/contradiction".

**Lead with:** "contract-rule warrant gate for invoice approval"; "cite-or-flag invoice checking";
"private contract rules agents must obey"; "turns construction contracts into checkable invoice rules";
and (technical credibility) "evidence-verified knowledge, deterministically gated at build time."

## 6. Source findings & raw inputs

- Formal findings: RF-2026-06-12-005 / -009 / -015, RF-2026-06-16-022 / -023 / -024 (`specs/research/findings/` ⟵ today `input/research-findings/`).
- Raw, now-superseded: `input/landscape-report.md` (code-grounding/pipeline framing), `reports/competitor-research-iris-ai.md` (wedge framing) — both banner-marked; kept for history.
- Go-to-market strategy (distinct doc): `reports/startup-strategy.md`.
