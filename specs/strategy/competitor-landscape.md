---
title: Competitor Landscape
status: living
owner: Claude Sonnet 5 (D1 research pass) + operator
last-reviewed: 2026-07-06
supersedes:
  - This file's own 2026-06-16 version (moat/two-ring-taxonomy framing) — banner-marked below,
    kept in git history for the sealed Stage-03 refs and RF-005/009/015/022/023/024 findings
    it consolidated. Facts still verified accurate as of this pass are carried forward and
    re-cited; facts not re-checked this pass are marked "carried, not re-verified."
fed-by: [RF-005, RF-009, RF-015, RF-022, RF-023, RF-024, D1 research pass 2026-07-06]
brief: specs/strategy/competitor-research-brief.md (tracker §D1)
---

# Competitor Landscape — D1 research pass (supersedes 2026-06-16 version)

> **Why this rewrite:** the 2026-06-16 version answered "what's the moat" from a strategy-framing
> angle (two rings, contract-warrant wedge). The 2026-07-05 brief asks a narrower, harder question
> and specifies a different deliverable shape (per-tool verdict columns, ranked closest-three,
> who-would-pay section). This file answers that question directly. Where the June pass's facts
> still check out, they're carried forward with a note; nothing here is invented to fill the format.

## The question

Is anything (open source or commercial) already doing what Caramel does — a **verified atomic
domain-claim layer that gates code generation** (cite-or-flag, contradiction/override/scope
semantics, audit trail) — as opposed to merely retrieving better (PageIndex-class)?

**Short answer, after this pass: no.** Nothing found combines all five verdict axes below. Several
tools/companies each hit one or two axes strongly (PaperQA2+ContraCrow on verification+contradiction
for humans; Code Metal/AUI/Probably-class on mechanical gating for closed-world oracles; Tessl on
durable build-time artifacts). None target hard-domain codegen with an open-world, evidence-verified,
persisted, contradiction-tracked claim layer. This reaffirms the June pass's conclusion via a wider
and more current sweep, not merely restates it.

## Verdict axes (per brief)

For every candidate: **(a)** atomic verified claims with provenance/entailment gating · **(b)**
mechanical cite-or-flag at generation time · **(c)** contradiction/override/temporal-scope semantics
· **(d)** user-facing audit trail · **(e)** hard-domain codegen focus (vs QA/chat). Threat = erodes
Caramel's thesis / complements it / neither.

---

## 1. Structure-aware / vectorless / reasoning RAG

| Tool | License/adoption | a | b | c | d | e | Threat |
|---|---|---|---|---|---|---|---|
| **PageIndex** (VectifyAI) | MIT, ~23k★ (GitHub, late Mar 2026 snapshot) | ✗ | ✗ | ✗ | partial (tree-node trace, not evidence) | ✗ | **Neither** — pure retrieval. Confirms tracker §D2/D3: this is the correct baseline arm for the qualification screen, not a rival. |
| **RAPTOR** | academic/OSS, widely forked | ✗ | ✗ | ✗ | ✗ | ✗ | Neither — hierarchical-tree retrieval only. |
| **GraphRAG derivatives** (LightRAG, MiniRAG, PathRAG, HiRAG, ArchRAG, TagRAG) | mostly OSS/arXiv 2026 | ✗ | ✗ | ✗ | ✗ | ✗ | Neither — all improve retrieval topology, none add a verification/gating layer. Reconfirms the GraphRAG moratorium reasoning (current-decisions §0b.7): re-indexing effort here buys retrieval quality, not the thing Caramel sells. |
| **LlamaIndex/LangChain doc-agents** | OSS frameworks | ✗ | ✗ | ✗ | ✗ | ✗ | Neither — orchestration frameworks; verification is whatever you bolt on, not a built-in gate. |

Mechanism summary: this whole ring answers "find the right passage, maybe reason over structure to
find it." None of them ask "is this passage's claim actually true, and does generation have to
admit it if it can't cite one." That's the retrieval/verification line the brief draws, and it holds.

## 2. Claim verification / fact-checking (academic, human-facing)

| Tool/paper | Type | a | b | c | d | e | Threat |
|---|---|---|---|---|---|---|---|
| **PaperQA2 + ContraCrow** (FutureHouse) | OSS (MIT), production-used | ✓ (cited claims, superhuman on LitQA2) | partial (answers cite or the agent flags insufficient evidence) | ✓ (ContraCrow detects contradictions across the literature, ~2.34/paper avg) | partial (citation trail, not a persisted audit object) | ✗ (scientific QA/lit-review, not codegen) | **Complements / is a dependency**, not a rival — same read as June pass, reconfirmed. Contradiction is computed fresh per ContraCrow run, not persisted as a belief-revision graph (no JTMS-equivalent). |
| **SciFact / SciFact-Open** | academic benchmark | n/a (benchmark, not a product) | — | — | — | — | Neither — a benchmark, useful as a possible external-eval reference (tracker §D3), not a competitor. |
| **ClimateCheck 2026, Matter-of-Fact, FinDVer, Evergreen** | 2026 academic claim-verification benchmarks/systems (arXiv) | varies, mostly research-prototype | mostly ✗ | some ✓ (entailment stance: supports/refutes/NEI) | mostly ✗ | ✗ | ✗ | Neither — none are products, none touch codegen. Notable only as evidence the "verify a claim against a source" primitive is academically well-trodden (consistent with June's "primitives are commodity" conclusion) but nobody has wired it into a codegen gate. |
| **PaperTrail, ProvenAI, SemanticCite, Pramana** (2026 arXiv, provenance/citation-fidelity for LLM answers) | research prototypes | partial (provenance graphs for QA answers) | partial | ✗ | partial | ✗ | Neither — directionally validates the "provenance layer under generation" thesis in the literature, but all are QA-answer-scoped research papers, not shipping tools, and none target codegen. Worth a watch-list note, not a competitor entry. |

## 3. Deterministic-validator infra (closed-world oracle + weak-model-strong-harness)

| Company | Funding (reconfirmed this pass) | a | b | c | d | e | Threat |
|---|---|---|---|---|---|---|---|
| **Code Metal** | $125M Series B, $1.25B valuation, Feb 2026, led by Salesforce Ventures. Focus: safely translating/rewriting legacy code (Toshiba, RTX, L3Harris, USAF customers); generates test harnesses to check translated code behaves as expected. | ✗ (verifies behavioral equivalence, not domain-fact entailment) | ✓ (harness gates the translation) | ✗ | partial (test-harness results, not a claim-audit trail) | partial (code-translation correctness, not general hard-domain codegen from docs) | **Validates the thesis, doesn't erode it** — their oracle is "does translated code behave like the original," a closed-world equivalence check, not "does this code match what the datasheet/paper says." |
| **AUI (Apollo-1)** | $20M at $750M valuation cap, Nov 2025 (~$60M total raised); neuro-symbolic architecture for deterministic, policy-compliant task execution. | ✗ | ✓ (symbolic layer enforces policy determinism) | ✗ | ✗ | ✗ (general agentic task execution, not hard-domain codegen) | Neither — different problem (conversational/task-execution policy compliance), same "weak-model+strong-harness" pattern as evidence the pattern is now commodity. |
| **Probably** | Not reconfirmed this pass — could not find current public coverage under this name/thesis via web search this round (may be stealth/renamed/private). Carried from June pass ($9M, a16z) without fresh verification. | — | — | — | — | — | Flag as unverified this pass; re-check before citing the funding figure externally. |

## 4. Spec / build-time grounding (down-stack threat watch)

| Tool | Status (reconfirmed) | a | b | c | d | e | Threat |
|---|---|---|---|---|---|---|---|
| **Tessl** | Pivoted fully into "the package manager for agent skills" (SKILL.md spec) — launched skills-on-Tessl 2026-01-29; registry now 3,000+ searchable skills, versioned, "reviewed" (structural best-practice) and "evaled" (task-performance) before use. | ✗ (evaluates skill *quality*, not factual claims) | ✗ | ✗ | partial (version history + eval scores, a quality/security audit trail — not an evidence/citation one) | ✗ (general agent-skill packaging, not hard-domain codegen) | **Still the only credible down-stack threat**, and the 2026-01 launch sharpens the June read: Tessl is building durable, versioned, gated *artifacts* that condition codegen — the exact shape of Caramel's mechanism — but the thing being versioned/gated is skill quality and security, not domain-fact evidence. If Tessl's eval layer ever ingests "does this skill's claims match a source," the gap closes. Today it doesn't. **Watch, don't relitigate.** |
| **GitHub Spec Kit, GROUNDING.md** | Carried from June, not re-verified this pass. | ✗ | ✗ | ✗ | ✗ | ✗ | Neither — intent/consensus artifacts, no evidence layer. |
| **DomAgent** (KG + case-based codegen) | Reconfirmed: peer-reviewed (AAMAS '26 proceedings + arXiv 2603.21430), evaluated on DS-1000 + real-world truck software; DomRetriever combines top-down KG reasoning with bottom-up case retrieval to let small open models close the gap to frontier LLMs on domain code. | ✗ (no claim verification, no provenance gate) | ✗ | ✗ | ✗ | ✓ (explicitly hard-domain: truck/embedded software) | **Closest routing prior art, confirms the seam** — same read as June. It solves "retrieve the right domain knowledge for codegen" and stops exactly where Caramel starts (no verification that the retrieved knowledge is *correct*, no cite-or-flag, no audit trail). |

## 5. Hardware-specific codegen / SVD tooling (mcu_errata-adjacent niche)

Searched directly for tools coupling CMSIS-SVD machine-readable register maps with errata semantics
(the specific niche the brief flags for mcu_errata). **Result: nothing found.**

| Tool | What it does | Threat |
|---|---|---|
| `SVDConv` (ARM official) | Validates SVD XML, generates CMSIS-compliant device header files. | Neither. |
| `cmsis-svd` / `cmsis-svd-data` (community) | Parses/aggregates SVD files across vendors. | Neither. |
| `svd_codegen` (f-bro, embed-rs forks) | Generates Rust register-map `struct`s from SVD. | Neither. |
| `cmsis-svd-srcgen` | Multi-language source generator from SVD. | Neither. |
| SiFive `cmsis-svd-generator` | Generates SVD *from* DTS/register templates (reverse direction). | Neither. |

All of these are mechanical format-to-code transpilers: SVD in, header/struct out. None ingest errata
documents, none track which register behaviors are silicon-revision-dependent, none flag "this
register's documented behavior is superseded by errata note X for rev Y." **This is a genuine
unoccupied niche** — honest "nothing close found," per the brief's own ground rule that this is a
valid result. It is also a fairly narrow one (errata-aware register semantics is a small piece of the
mcu_errata domain, not the whole addressable market), so don't oversell its size in positioning.

## 6. Enterprise-knowledge / CLM / construction (practical-wedge ring — carried, partially reconfirmed)

| Segment | Players | Status this pass | Caramel relationship |
|---|---|---|---|
| **Enterprise knowledge foundation** | Iris.ai (Axion/Neuralith/RSpace), Glean, Hebbia, Unstructured, LlamaIndex, Contextual AI, Vectara | **Iris.ai reconfirmed**: entered an AWS "strategic collaboration" (invitation-only, technically-mature-deployment designation), announced 2026-06-30. Axion (structuring/ingestion, ~90%+ precision claimed) feeds Neuralith's agentic workflows. Still positioned as "AI knowledge foundation for regulated enterprises" — no evidence of an atomic-claim/JTMS/cite-or-flag layer; it's ingestion + agentic retrieval, well-capitalized and better-distributed than Caramel could be here. | Don't compete on "AI knowledge foundation" — same June conclusion, now with a fresher, stronger Iris.ai data point (AWS partnership) reinforcing that this segment is scaling distribution, not narrowing toward verification. |
| **Vectara / Patronus / Galileo / FutureAGI / Cleanlab TLM** (runtime verification primitives) | Not re-verified individually this pass beyond a general check. | Vectara's "Hallucination Corrector" (launched May 2025) claims <1% hallucination rate on sub-7B models — a live-answer scoring/correction product, reconfirming June's "scores and discards" characterization; the correction is applied to one output, not persisted as a reusable verified-claim corpus. | Commoditizes the primitives, doesn't erode the corpus-persistence + gate thesis. Carried from June for Patronus/Galileo/FutureAGI/Cleanlab specifically — re-verify before citing their funding/product specifics externally. |
| **Contract intelligence / CLM** (Icertis, Ironclad, Evisort/Workday, Luminance, LegalOn) | Not re-verified this pass. | — | Carried from June; out of scope for this pass's code-grounding focus, relevant only to the parked contract-warrant wedge (tracker §E). |
| **Construction contract & invoice** (Document Crunch → Trimble, Procore, Field Materials, inBuild) | Not re-verified this pass. | — | Carried from June; same caveat. |

## 7. FinanceBench / retrieval benchmarks (context for tracker §D3)

Reconfirms the tracker's existing read: FinanceBench-class leaderboards measure the retrieval-QA
layer, not verification-gated codegen. PageIndex reports 98.7% accuracy on FinanceBench (its own
headline claim); other entrants range from ~19% (shared vector-store baseline) to ~85% (fine-tuned
RAG + iterative reasoning) to 92.5% top-K recall (hybrid BM25+dense+metadata retrieval). All of this
variance is retrieval-engineering quality, not a "did the answer respect an override/temporal-scope
relationship" test. **No public benchmark surfaced this pass tests relation-decided answers
(overrides, temporal validity, precedence)** — reconfirms tracker §D3's point 2: that absence is
itself a positioning fact, still true after a fresh sweep, not just an assumption carried from before.

## 8. Requirements-traceability tooling (the audit-trail angle)

| Tool | What it actually does (2026) | Touches codegen? | Threat |
|---|---|---|---|
| **Jama Connect** | Requirements management + "Live Traceability." **Jama Connect Advisor** scores requirements against INCOSE/EARS rules and flags vague terms. 2026 positioning explicitly courts AI-agent workflows: "product context layer... engineers and AI engineering agents iterate in a shared context via MCP." | **No.** It traces and quality-scores human-authored requirements against tests/downstream artifacts; it does not generate code, and its AI layer evaluates requirement *phrasing quality*, not domain-fact correctness. | Adjacent, not competing. The MCP/agent-context move is worth a watch-item: if Jama starts feeding requirement-to-code generation with its traceability graph as the gate, that's a real down-stack move. Not there yet. |
| **Polarion** (Siemens) | ALM/requirements platform tied into the Siemens Teamcenter/NX PLM ecosystem; positions itself as the compliance-heavy-industry ALM standard. | **No**, same shape as Jama — traces, doesn't generate or verify domain facts against source documents. | Adjacent, not competing. |
| **BTC EmbeddedPlatform, Parasoft, MathWorks IEC Certification Kit** (tool-qualification / cert ecosystem, surfaced researching the industrial-buyer question) | Certified environments (ISO 26262, IEC 61508-3, ISO 25119, IEC 62304) integrating with DOORS, Polarion, TargetLink/Simulink for requirements-based *testing* and formal verification. Explicit finding from this pass: "bridging a formal verification result to a certification evidence package requires significant expert effort" — i.e. even the incumbents admit the evidence-package step is still manual. | No — these certify test/verification *tool qualification* under model-based design, not code generated from natural-language vendor docs. | **This is the actual incumbent budget-holder ecosystem for the certification-evidence hook** (see §9). They are not a verified-claim-layer competitor, but they are who Caramel would have to get budget-allocated next to, not around. |

**Conclusion on the audit-trail angle:** no requirements-traceability or tool-qualification vendor
found this pass generates code and gates it against source-cited domain claims. The certification-
evidence framing (register write → datasheet clause or flagged assumption) remains unoccupied as a
*product*, but it lands in a market that already pays for adjacent traceability/qualification tooling
— see §9 for the buyer implication.

---

## 9. Who would pay — industrial-buyer hypothesis + Arctory verdict

### 9a. Industrial-buyer hypothesis (Bosch/Siemens-class)

Researched who actually buys correctness tooling in the embedded/industrial world:

- **Tool-qualification / functional-safety vendors already hold this budget line**: BTC Embedded
  Systems, Parasoft, MathWorks (IEC Certification Kit), dSPACE — these sell ISO 26262/IEC 61508
  tool-qualification and requirements-based testing into exactly the Bosch/Siemens-class buyer.
  **Caramel would not be selling into empty budget here — it would be selling a new evidence
  artifact (source-cited register-level claims) next to tools that already occupy the "prove our
  tools are qualified" line.**
- **Requirements-traceability vendors (Jama, Polarion) are the adjacent-not-overlapping layer**
  (§8): they own "trace requirement → test → code exists," not "trace generated code → datasheet
  clause." That gap is real and unoccupied, but it's a feature buyers would want bolted onto an
  existing traceability chain, not a wholesale replacement — same integration posture the June pass
  already recommended for the construction wedge (integrate beside Procore/Trimble, don't replace).
- **Silicon vendors' tools-enablement teams / tier-1 automotive suppliers / industrial-automation
  (PLC/motion/drives) vendors as *specific named buying programs*: not found this pass.** Web search
  surfaced the general tool-qualification ecosystem (above) but no named program, RFP, or vendor
  team explicitly buying "verified-claim" or "cite-or-flag" tooling for hard-domain codegen. This
  is an honest evidence gap, not a negative result — it means the thesis is untested against a real
  buyer conversation, not that the market doesn't exist.
- **Follow-up (2026-07-06, targeted re-check): does a Bosch-class company actually pay for this
  category, concretely?** Yes, confirmed with a named example — **Robert Bosch AG is a direct,
  named customer of TraceTronic**, buying `ecu.test` (automotive test-automation/ALM-adjacent
  tooling) specifically to verify ECU diagnostic-service behavior against the UDS protocol
  standard ("ensure the correct functionality of a large number of diagnostic services via the
  standardized communication protocol UDS in engine control units"). TraceTronic's customer list
  also names Audi, BMW, Continental, Daimler, Denso, Ford, Porsche, Siemens, VW — over 400
  customers total — so this is not a one-off. TraceTronic has also partnered with **Jama Software**
  since 2016 (integration between test execution and requirements traceability). Separately, Jama's
  own public customer logos include **Siemens, Panasonic Automotive, Texas Instruments, ON
  Semiconductor, Boeing (via CDG-Inmedius), Rockwell Collins, Nikola Motor**; Polarion's named case
  studies include **SK hynix** (automotive semiconductor, Korea's first ASPICE Level 2) and **NIO**
  (16% R&D productivity gain). No case study directly ties Bosch to Jama or Polarion by name — Bosch's
  *confirmed* spend in this exact space is on TraceTronic's test-verification layer, one hop from
  requirements traceability, not requirements traceability itself. **Net: the buyer category is real
  and Bosch specifically is a paying customer of adjacent verification tooling** — this upgrades the
  hypothesis from "plausible, unvalidated" to "plausible, and the budget line demonstrably exists at
  Bosch for a neighboring tool category," though still short of a named buyer for a *verified-claim/
  cite-or-flag* product specifically, which nobody sells yet.
- **Net assessment**: the certification-evidence hook is a plausible, differentiated wedge into a
  market with confirmed spend on adjacent tooling (tool qualification, requirements traceability,
  and now confirmed test-automation spend at Bosch itself). Recommend this become a
  conversation-validation item (talk to one silicon-vendor enablement team or tier-1 supplier —
  TraceTronic's own customer/partner relationship with Jama is a plausible warm path in), not a
  research-desk item — the desk research here has reached its ceiling.

### 9b. Arctory — competitor / partner / customer verdict

**What they actually build** (from arctory.ai self-description and third-party coverage): Arctory
generates **full-stack manufacturing operations apps** — operator-facing UI (tablets/mobile/
terminal), database schema aligned to manufacturing entities (work orders, machines, inspection
data), workflow logic (escalation, alerts, scheduling, approvals), and integrations into ERP/QMS/MES
systems. Positioning: "AI App Builder for Manufacturing" / "Lovable for Manufacturing." Security
posture mentioned (role-based access, governed integrations, IT oversight against shadow IT) but
**no mention anywhere found of verification, grounding, citation, or validation of generated
outputs against any source document.**

**Important correction to the brief's framing**: the brief describes Arctory as "Lovable for
industrial machines," implying PLC/machine-control codegen. The public evidence (company's own
site, a third-party Medium writeup, TUM/UnternehmerTUM ecosystem listings) consistently describes
**manufacturing *business/operations* apps** — shopfloor-facing software around machines (MES/QMS/
ERP-integrated workflow and reporting apps) — not PLC ladder logic, IEC 61131-3 code, or real-time
machine-control programs. This is a materially different artifact class from what Caramel targets
(hard-domain code with silent-residual risk).

**Founders (confirmed, follow-up 2026-07-06):** two co-founders, **Eden Chabanet** and **Johannes
Mohren**. Confirmed via a TUM Venture Labs podcast episode — *Entrepreneurial Realities* (the
Software & AI TUM Venture Lab's podcast, produced/hosted by **Antoine Leboyer**, Managing Director
of that lab; not "Liebermann" as sometimes misspelled), episode **#97, "200 New Shopfloor Apps in
Six Months — A Conversation with Eden Chabanet and Johannes Mohren of Arctory,"** aired 2026-06-08,
29:26 runtime. Only episode metadata/description was retrievable (title, air date, guest names,
topic list: vibe coding in demanding professional environments, focused-platform vs. generalist
positioning, IT's changing role, German mid-market growth) — **no transcript or audio content was
accessible this pass**, so nothing from the actual conversation (technical detail, funding figures,
customer names) could be verified beyond what the title/description state. The episode title itself
is a traction data point: **~200 shopfloor apps built in six months**, consistent with the LinkedIn
"6-month retrospective" post found separately (same claim, no further metrics disclosed there
either). **Funding amount, round stage, and team size beyond the two named co-founders were still
not found publicly this pass** — no Crunchbase/Tracxn/press funding entry located. This is a genuine
gap, not a negative result; the operator's own TUM network may have non-public information this
research pass could not reach.

**Verdict: unrelated-adjacent today, not a competitor** on the evidence available. Arctory's
artifact (manufacturing ops apps) doesn't overlap with Caramel's target (verified hard-domain code
generation gated on domain claims) — different risk class, different buyer motion (shopfloor IT/
ops vs. embedded/firmware engineering). **However, per the brief's own logic**: Arctory generates
code from specs with (as far as public evidence shows) no verified-claim layer, for a
manufacturing-operations audience. If any of their generated workflow logic touches
domain-consequential decisions (e.g., quality-inspection pass/fail thresholds, scheduling rules tied
to safety limits), the same silent-residual exposure applies at a lower-stakes tier than PLC control
— making them a plausible **future customer or channel-partner conversation**, not today's
competitor. If Arctory's roadmap moves toward actual machine-control code generation (the brief's
premise), re-run this evaluation — that would flip them toward "competitor" fast, since they'd
already have the manufacturing-domain distribution Caramel lacks.

---

## 10. Ranked closest three

**1. PaperQA2 + ContraCrow (FutureHouse).** Closest on the *verification* half of the thesis: atomic
cited claims, entailment-checked answers, and genuine cross-document contradiction detection
(ContraCrow, ~2.34 contradictions/paper). What it lacks is exactly what Caramel adds: contradiction
is computed fresh per run and handed to a human reader, not persisted as a belief-revising corpus
(no JTMS-equivalent), there's no cite-or-flag *gate* blocking downstream generation, and the domain
is scientific literature QA, not hard-domain codegen. If PaperQA2/ContraCrow's contradiction layer
were persisted and wired to block a codegen step rather than surface to a human reader, it would
functionally become a version of Caramel's mechanism — it's the single closest technical analog
found in this entire pass.

**2. Tessl.** Closest on the *build-time-gating durable artifact* half: a versioned, evaluated,
registry-distributed object that conditions what an agent is allowed to generate, with an audit
trail (version history + eval scores). What it lacks is the *evidence* dimension — its gate checks
skill quality/security, not whether a domain claim is source-verified. Still the most credible
down-stack threat because the artifact shape is right; only the content of the gate differs. The
2026-01 skills-package-manager launch sharpens rather than changes this read.

**3. Code Metal / AUI (deterministic-validator-infra class).** Closest on the *mechanical gate at
generation time* half — a harness genuinely blocks/corrects output rather than just scoring it
after the fact (Code Metal's generated test harnesses on legacy-code translation; AUI's neuro-symbolic
policy-compliance layer). What's missing is the *open-world* nature of Caramel's claims — both
operate against a closed-world oracle (behavioral equivalence, policy FSM), not against external,
source-cited domain documents that can be extended, contradicted, or superseded over time. Their
traction ($125M/$1.25B Code Metal; $20M/$750M-cap AUI) is real evidence the "harness gates
generation" pattern has a paying market — it validates that buyers pay for gates, not that anyone
has built Caramel's specific gate.

**Honorable non-entries** (deliberately excluded from the top three, with reasons): PageIndex —
excluded because it's pure retrieval with zero verification axis coverage (correctly treated as a
baseline arm, tracker §D2, not a rival). DomAgent — excluded despite hard-domain codegen focus (its
one strong axis) because it has zero verification-axis coverage; it retrieves better, it doesn't
verify at all. Iris.ai — excluded because, despite scale and capitalization, it's an ingestion/
agentic-retrieval foundation with no atomic-claim or contradiction-tracking mechanism publicly
evidenced.

---

## 11. Positioning — do / don't (carried from June, still holds after this pass)

**Avoid:** "AI knowledge foundation", "trusted enterprise AI", "knowledge graph for regulated
enterprises", "RAG with citations", "we do entailment/contradiction" (all now reconfirmed commodity
— PaperQA2/ContraCrow, Vectara, Iris.ai all ship some version of these primitives).

**Lead with:** "evidence-verified knowledge, deterministically gated at build time" (technical
credibility); the certification-evidence framing for the industrial-buyer wedge specifically —
"every register write traces to a datasheet clause or a flagged assumption" — is still unclaimed by
any tool found in two research passes now.

## 12. Source log (this pass, 2026-07-06)

Structure-aware RAG / GraphRAG: github.com/VectifyAI/PageIndex · pub.towardsai.net PageIndex writeup
· pageindex.ai/blog/pageindex-intro · github.com/run-llama/llama_index discussion #18360 ·
github.com/DEEP-PolyU/Awesome-GraphRAG · arxiv.org/pdf/2606.10921 (hypergraph memory) ·
arxiv.org/html/2401.18059v1 (RAPTOR) · arxiv.org/pdf/2601.05254 (TagRAG) · arxiv.org/html/2604.04359
(GroundedKG-RAG) · arxiv.org/pdf/2605.10114 (SkillRAE) · arxiv.org/pdf/2502.09891 (ArchRAG).

Claim verification / provenance research: arxiv.org/pdf/2605.20312 (Pramana) ·
arxiv.org/pdf/2602.11304 (CryptoAnalystBench) · arxiv.org/pdf/2511.16198 (SemanticCite) ·
researchgate.net/364771417 (ProVe) · arxiv.org/pdf/2602.21045 + arxiv.org/html/2602.21045v1
(PaperTrail) · arxiv.org/pdf/2606.26449 (ProvenAI) · arxiv.org/html/2604.26180 (Evergreen) ·
liner.com/review/findver (FinDVer) · researchgate.net/372933925 (SciFact-Open) ·
arxiv.org/html/2603.26449 + arxiv.org/pdf/2603.26449 (ClimateCheck 2026) ·
arxiv.org/pdf/2506.04410 (Matter-of-Fact) · arxiv.org/pdf/2601.02574 (fact-checking with LLMs survey).

PaperQA2/ContraCrow: futurehouse.gitbook.io/futurehouse-cookbook/paperqa ·
arxiv.org/html/2409.13740v1 · github.com/Future-House/paper-qa · futurehouse.org/research-
announcements/wikicrow.

DomAgent: arxiv.org/abs/2603.21430 (+v2, pdf, html) · dl.acm.org/doi/10.65109/HSTL5347 (AAMAS '26).

Deterministic-validator infra: finance.yahoo.com Code Metal $125M Series B ·
businesswire.com/20260219267824 (Code Metal) · pitchbook.com/profiles/company/548367-58 ·
finance.yahoo.com + prnewswire.com + aui.io/resources (AUI $20M/$750M cap) ·
calcalistech.com (AUI/Quack AI acquisition).

Tessl: docs.tessl.io/introduction-to-tessl/quickstart-skills-docs-rules ·
tessl.io/blog/skills-are-software-and-they-need-a-lifecycle-introducing-skills-on-tessl ·
tessl.io/registry · docs.tessl.io/create/creating-skills.

Hardware/SVD: github.com/cmsis-svd/cmsis-svd + cmsis-svd-data · github.com/postspectacular/
cmsis-svd-srcgen · github.com/f-bro/svd_codegen · github.com/embed-rs/svd_codegen ·
github.com/sifive/cmsis-svd-generator · arm-software.github.io/CMSIS_5/SVD/html (SVDConv, format
spec) · mecrisp-stellaris-folkdoc.sourceforge.io/register-generator.html.

Requirements traceability / certification: jamasoftware.com/platform/jama-connect ·
jamasoftware.com/blog/ai-requirements-management · btc-embedded.com/use_cases/iso-26262 ·
blogs.sw.siemens.com/verificationhorizons/2020/12/17 (ISO 26262/IEC 61508 tool cert) ·
parasoft.com/learning-center/iso-26262/tool-qualification · mathworks.com/products/iec-61508.html ·
sodiuswillert.com/en/blog/maintaining-iso-26262-traceability-across-automotive-suppliers.

Enterprise RAG / hallucination vendors: onyx.app/insights/enterprise-rag-platforms-2026 ·
dho.stanford.edu Legal_RAG_Hallucinations.pdf · iris.ai/products/axion · iris.ai/products/neuralith
· iris.ai/blog/iris-ai-aws-strategic-collaboration.

FinanceBench: github.com/aquib8112/FinanceBench_RAG · emergentmind.com/topics/financebench ·
arxiv.org/pdf/2411.07142 · arxiv.org/pdf/2404.07221.

Arctory: arctory.ai/en/ · medium.com/@ethanbrooks42/lovable-for-manufacturing-optimize-production-
without-software-developers-6717799e0803 · b2match.com (W3+ Matchmaking listing) ·
ultimatedemoday.com (UnternehmerTUM). LinkedIn founder profile (johannes-mohren-48b82b175) fetch
failed (HTTP 999 — likely auth-gated); no Crunchbase/Tracxn/press funding record located.

**Follow-up pass, 2026-07-06 (same day, operator-requested):** creators.spotify.com/pod/profile/
entrepreneurial-realities (episode list) · creators.spotify.com/pod/profile/entrepreneurial-realities/
episodes/97---200-new-Shopfloor-Apps-in-Six-Months--A-Conversation-with-Eden-Chabanet-and-Johannes-
Mohren-of-Arctory-e3k9jr2 (metadata only, no transcript available) · de.linkedin.com/posts/
johannes-mohren-48b82b175_r%C3%BCckblick-6-monate-startup-arctory (6-month retrospective post) ·
tum-venture-labs.de (Antoine Leboyer, MD Software & AI lab).

Industrial-buyer follow-up (Bosch): tracetronic.com/company/customers · tracetronic.com/products/
ecu-test · mathworks.com/products/connections/product_detail/tracetronic-ecu-test.html ·
globenewswire.com/2016/08/17/1182596 (Jama–TraceTronic partnership) · jamasoftware.com/company/
customers · polarion.plm.automation.siemens.com → siemens.com/en-us/products/polarion/
customer-success-stories (SK hynix, NIO, Vaillant, iThera Medical).

## 13. Superseded section — 2026-06-16 version (kept for history, do not re-cite as current)

The prior version of this file (moat-in-one-paragraph framing, two-framings table, rings A–D,
practical-wedge segments 3c) is preserved in git history at this same path, commit history prior to
this rewrite. Its underlying formal findings (RF-005/009/015/022/023/024) and raw inputs
(`input/landscape-report.md`, `reports/competitor-research-iris-ai.md`) remain valid evidentiary
records — only the *presentation/structure* is superseded, and the facts carried forward above are
explicitly marked as such (§3, §4, §6). Facts from the June version NOT re-verified this pass
(Patronus/Galileo/FutureAGI/Cleanlab specifics, CLM segment, construction segment) should be
re-checked before being cited externally as current.
