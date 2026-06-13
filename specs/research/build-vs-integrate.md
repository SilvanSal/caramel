# Build vs Integrate vs Borrow — Component Evaluation (Round 3)

_Stage 01 Domain Research · Round-3 build-vs-integrate pass · 2026-06-12_
_Decides: for each component caramel needs, BUILD / INTEGRATE (use their API or library) / BORROW (design only) — grounded in real, current (2026) availability, license, cost, coverage. Finalizes the moat (Q-R2-A) and the "minimum caramel must build" line._
_Operator instinct driving this pass: **don't rebuild what we can borrow or call via API.**_

> **STAGE-01 CLOSE ADDENDUM (2026-06-13) — free-for-every-user hard rule (constitution #8).**
> The verdicts below are confirmed, with three free-rule adjustments:
> - **PaperQA2 (#2)** — INTEGRATE-lib **self-hosted on a BYOK / local-capable backend**. "Free" = the software is free + OSS; inference is the user's own tokens (or a future local Ollama/llama.cpp model). caramel itself charges nothing and requires no paid service.
> - **FutureHouse (#1)** — downgraded from "default for life-sci" to **opt-in accelerator, OFF by default**. caramel prompts the user for their own FutureHouse API key or academic eligibility (free tier) and enables it only if supplied; the free Semantic Scholar/arXiv path is the works-for-everyone default. Moat unaffected (discovery was never the moat); free rule respected (never required).
> - **Kosmos (#5)** — BORROW-only is now also a *hard* call: its $200/run hosted path is forbidden by the free rule, not merely "overkill."
> Additional Stage-01-close decisions (see `research-summary.md` §6): **Ollama local-model path ships in v1** (not deferred); **nanopublications + Kosmos are kept as deferred future options** (researcher-facing tier), not written off; **non-academic inputs** (industry spec reports / standards / regulatory) are first-class — only *discovery* is academic-specific; **SciCode** is the public, runnable vehicle for the Phase-0 ablation's hard correctness numbers.
> No paid service is load-bearing. See `research-summary.md` §6.

> **Verdict vocabulary.**
> - **INTEGRATE-lib** = vendor an Apache-2.0-compatible open-source library and call it in-process (self-hosted; you pay only your own LLM tokens).
> - **INTEGRATE-API** = call a hosted API (you pay their per-query/credit price; least to build, most operational cost + external dependency).
> - **BORROW** = adopt the design/schema/spec only; emit or interoperate, write no engine.
> - **BUILD** = caramel's own code; nothing off-the-shelf does it.

---

## 1. Decision matrix (one row per component)

| # | Component | What exists in 2026 | OSS lib / Hosted API | License | Cost | Coverage / limits | **Verdict** | Rationale |
|---|---|---|---|---|---|---|---|---|
| 1 | **Literature discovery / paper search** | Semantic Scholar Academic Graph API (200M+ papers); OpenAlex (250M+); arXiv API; **FutureHouse/Edison** CROW (fast cited search = hosted PaperQA2), FALCON (deep), OWL (precedent/"has anyone") | **Both.** OSS: query SemScholar/OpenAlex/arXiv directly (PaperQA2 already wraps SemScholar+Crossref). API: `futurehouse-client` (Edison platform) for CROW/FALCON/OWL | SemScholar API: free, ToS (non-redistributive). OpenAlex: CC0 data, **usage-based pricing since Feb 2026** above free volume. arXiv: open. futurehouse-client: **Apache-2.0** | SemScholar free (5000 req/5min unauth; free key for more). OpenAlex free under daily volume. CROW ≈ **1–2 credits ≈ $1–2/query**; free tier 10 credits/mo; academic 650/mo | SemScholar/OpenAlex/arXiv = broad cross-domain. CROW/FALCON tuned for **life-science/chemistry**; weaker outside bio/chem. OWL = precedent only | **INTEGRATE-lib (default) + INTEGRATE-API (life-sci only)** | Never reimplement paper search. Use SemScholar/OpenAlex/arXiv directly for the general case (free, broad); delegate **discovery** to FutureHouse CROW/FALCON for life-science/chemistry domains where it is superhuman (caramel.md §3 item 9 already decided this). Caramel keeps ingestion/typing/integration. |
| 2 | **Full-text retrieval + RCS reranking + grounded QA** | **PaperQA2** (`paper-qa>=5`, branded PaperQA2; CalVer since Dec 2025): agentic RAG, Grobid full-text parse, **RCS** (LLM rerank+contextual-summary), Semantic-Scholar/Crossref citation traversal, calibrated abstention, `(pqac-…)` citation keys. Hosted equivalent = Edison CROW/FALCON | **Both.** OSS: `pip install paper-qa`, full library API (`ask()`, `agent_query()`, `Docs`). API: CROW/FALCON | **Apache-2.0** (confirmed). LiteLLM backend → Anthropic/OpenAI/Gemini/**Ollama/llama.cpp local** | Self-hosted: **only your LLM tokens** (PaperQA2 ref: ~$4.48/deep article on GPT-4-class). Hosted CROW: ~$1–2/query | RCS needs a strong LLM (GPT-4-Turbo/Claude-Opus class; weak models degrade). Output is **synthesis prose with citation keys**, NOT routable atomic typed claims | **INTEGRATE-lib** | This is the heaviest "research excellence" machinery (caramel.md §3 caps 1–4). **Self-host PaperQA2 as a library** — Apache-2.0, exactly caps 1–4, materially cheaper than per-query API, no external dependency, runs on Claude. Caramel does **not** rebuild agentic retrieval / full-text ingest / RCS / citation traversal. |
| 3 | **Contradiction detection (ContraCrow)** | **ContraCrow** = a FutureHouse *agent/configuration on top of PaperQA2* (extract claims → PaperQA2 contradiction prompt → 11-pt Likert). Not a separate hosted job type; functionality lives in the open `paper-qa` repo | OSS only (part of PaperQA2). No distinct ContraCrow public API endpoint | **Apache-2.0** (PaperQA2) | Self-host: LLM tokens only | Overconfident (60.4% vs human-human 75.5%); proposes, can't adjudicate | **INTEGRATE-lib when unlocked (Phase 2)** | Phase-2 scope regardless. When unlocked, reuse PaperQA2's ContraCrow pattern/config as a library — do not build a contradiction engine from scratch. Caramel builds only the **schema** (`contradicts` edge + adjudication gate), which is Phase-1. |
| 4 | **Knowledge storage / provenance schema (nanopublications)** | `nanopub-py` (v2.2.0, Apr 2026, active): publish/search/retract nanopublications to the nanopub network; RDF assertion/provenance/publicationInfo graphs. **2025 knowledge-provenance extension** = citable schema for supporting+conflicting evidence. 23-ontology survey | OSS lib (`nanopub`); hosted nanopub registry/network | **Apache-2.0** (nanopub-py) | Library free; publishing to network free | RDF/TriG serialization; global-interop oriented; IRIs + ontology alignment overhead | **BORROW (design only)** | Caramel authors in **markdown** (decided, Q-R2-C=A). Emitting/consuming RDF nanopub records buys nothing at 10²–10³ local nodes, no server, single-project (RF-010). **Borrow** the facet separation (assertion/provenance/identity/contested-ness) + versioning/retraction semantics. Do **not** integrate the library or emit RDF in v1. (Optional Phase-4 export byproduct if ecosystem interop ever matters.) |
| 5 | **Multi-agent over shared store (Kosmos)** | **Kosmos** (Edison, Nov 2025): ~200 rollouts over a shared structured world model; 1,500 papers + 42k LOC/run; 79.4% statement accuracy. API-accessible **and** OSS self-host implementation on GitHub | **Both.** Hosted via Edison platform; OSS self-host (bring your own LLM) | OSS impl on GitHub (verify license at adoption); hosted = Edison ToS | Hosted: **200 credits = $200/run**; included in $200/mo 650-credit tier; academic free 650/mo. Self-host: your LLM tokens (large) | Built for **data-heavy, long-horizon** autonomous discovery — far above caramel's bounded per-project Stage-01 | **BORROW (design only)** | Caramel's on-disk findings corpus already plays the world-model role (RF-014). The shared-store pattern is the **Appendix-class scale upgrade** ("relay loop with concurrency"), not a Phase-1 integration. $200/run and the heavyweight scope are mismatched to per-project research. Borrow the two-kind-provenance design (source vs computed), already folded into FINDINGS-SPEC `kind`. |
| 6 | **Hard-domain grounding / field docs (GROUNDING.md)** | **GROUNDING.md** (arXiv:2604.21744, Apr 2026): a *spec/convention* — a field-scoped, community-governed **markdown** document encoding Hard Constraints (refuse-and-cite) + Convention Parameters (warn). Companion `proteomics_GROUNDING.md`. **Not a library or hosted API** | Neither (it is a document format + worked example) | Document/spec (companion repo on GitHub) | Free | Document-scoped, not atomic-claim-scoped; no routing, no locators/hashes, no lifecycle | **BORROW + (Phase-4) EMIT** | Adopt the **HC/CP error-vs-warning split** (HC ↔ gate-blocking `verified`; CP ↔ `convention`-kind warning) per RF-009. Caramel could **emit** a GROUNDING.md-compatible field doc as an ecosystem byproduct (Phase 4). Nothing to integrate — it is a convention, not code. |
| 7 | **Numerical validation (complementary layer)** | **Judge-Agent** (arXiv:2603.25780, 2026): automated *classical* validation cuts silent failure 42%→1.5% (no knowledge layer). **SciCode** harness: scientist gold solutions + domain-specific test cases + scientist-written background, public | OSS: SciCode repo (harness + gold + background). Judge-Agent = published method, reusable pattern | **Apache-2.0** (SciCode) | Free (your compute/LLM tokens) | SciCode = 80 problems/338 subproblems, 16 subfields; domain-specific assertions (e.g. Ising kT/J≈2.269) | **INTEGRATE-lib (SciCode harness) + BORROW (Judge-Agent pattern)** | For the deferred benchmark, reuse SciCode's harness + gold + scientist background directly (Apache-2.0; benchmark domain already locked to 2D Ising/Metropolis, RF-007). Position caramel's *semantic* grounding as **complementary to** Judge-Agent-style numerical validation, not a replacement (RF-013). Caramel does not build a general numerical-validation engine. |
| 8 | **The caramel-unique core** | No system bundles all six mechanisms for **per-slice, build-time grounding of code against verified domain claims** (six-mechanism matrix, RF-009). Individual mechanisms exist elsewhere; the integration does not | None | — (caramel's own) | Caramel's build cost | — | **BUILD** | Confirmed differentiator. See §2. Nothing above does: (a) the atomic-finding **status lifecycle** (`draft→verified→disputed→superseded`) with the hard "nothing builds on `disputed`" gate; (b) **excerpt-hash faithfulness** at claim-level locators; (c) **per-slice dependency-closure routing** over frontmatter; (d) the **cite-or-flag gate** at code generation. PaperQA2 stops at synthesis prose; nanopubs stop at the atom; Kosmos stops at per-statement traceability; GROUNDING.md is document-scoped. |

---

## 2. The line: minimum caramel must BUILD

> **Caramel builds only the verified-knowledge layer and its routing/gate — everything upstream of it is integrated or borrowed.**

Concretely, the **only** components caramel writes itself:

1. **FINDINGS-SPEC + its validator** — the atomic-claim-per-file markdown schema; the `kind`/`status`/`depends_on`/`supported_by`/`implemented_by` contract; the **status lifecycle** (`draft→verified→disputed→superseded`) with the hard gate *nothing builds on `disputed`*; the **excerpt-hash faithfulness** check; the `contradicts` adjudication-edge schema (draft/confirmed/rejected). *(Borrows nanopub facet-separation + versioning/retraction semantics, and GROUNDING.md's HC/CP split — design only.)*
2. **Per-slice dependency-closure routing** — the set-operation over finding frontmatter that hands each code slice exactly its required verified claims. Tens of lines over files; no graph DB, no vector DB.
3. **The cite-or-flag gate at code generation** — the mechanical reviewer check that every domain-critical line cites a verified finding or mints a visible `assumption`.
4. **The thin pipeline/stage glue** — reusable stage skills + the relay loop that *drives* PaperQA2 (the agentic-retrieval engine) and *writes its output into* the findings format.

Everything else is delegated:
- **Research excellence (caps 1–4)** → **PaperQA2 self-hosted** (Apache-2.0 library).
- **Life-science/chemistry discovery** → **FutureHouse CROW/FALCON API** (optional, per-domain).
- **Contradiction detection (Phase 2)** → **PaperQA2/ContraCrow pattern** (library).
- **Benchmark harness** → **SciCode** (Apache-2.0).
- **Schema design** → **borrowed** from nanopublications + GROUNDING.md.
- **Scale upgrade (if ever)** → **Kosmos** pattern (borrow), not Phase-1.

The research engine, which Round-1/2 framed as heavy machinery to build, **collapses to "drive PaperQA2 and shape its output into FINDINGS-SPEC."** Caramel's real build surface is small and entirely the differentiator.

---

## 3. License flags (caramel is Apache-2.0)

**No Apache-2.0 conflicts found in any recommended component.** All integratable pieces are Apache-2.0 or more permissive:

| Component | License | Apache-2.0-compatible? |
|---|---|---|
| PaperQA2 (`paper-qa`) | **Apache-2.0** | ✅ |
| `futurehouse-client` | **Apache-2.0** | ✅ |
| `nanopub-py` | **Apache-2.0** | ✅ (borrow only) |
| SciCode | **Apache-2.0** | ✅ |
| Grobid (PaperQA2 dep) | Apache-2.0 | ✅ |
| LiteLLM (PaperQA2 backend) | MIT | ✅ |
| NetworkX / Tree-sitter / Graphify | BSD-3 / MIT / MIT | ✅ (deferred graph engine) |

**Caveats (not license conflicts, but terms to respect):**
- **Semantic Scholar API** — free but data is under a non-redistributive ToS/license agreement; fine for in-project retrieval, do not redistribute the corpus.
- **OpenAlex** — data is CC0, but **usage-based pricing was introduced Feb 2026** above free volume; budget if used heavily.
- **Hosted FutureHouse/Edison + Kosmos** — commercial ToS (not open-source); this is an API-usage relationship, not a code dependency, so it does not affect caramel's Apache-2.0 licensing.
- **Kosmos OSS self-host implementation** — verify its specific license at adoption time (borrow-only in v1, so not load-bearing now).

---

## 4. Moat consequence — finalizes Q-R2-A

**Recommendation: position A (integration-moat), with C (complementary-infrastructure) as the honest framing of the validation boundary.**

Heavy API/library delegation **does not dissolve the moat — it sharpens it.** Once PaperQA2 (research), FutureHouse (life-sci discovery), SciCode (benchmark), and the nanopub/GROUNDING.md designs are all delegated, what remains is precisely the un-delegatable bundle: **atomic + verified + status-lifecycled + locator-hashed claims, per-slice dependency-closure routed, with a mechanical cite-or-flag gate at code-generation time.** No integratable component does that bundle; that is the definition of an integration moat.

- **Pick A** as the positioning: *"first to bundle [atomic + verified + locator-hashed + per-slice-routed + cite-or-flag-gate] for build-time grounding of code against verified domain claims."* Delegation is *evidence for* A — caramel is the integration layer that sits on top of best-in-class research tools rather than competing with them, exactly the "composable outward" principle (caramel.md §5).
- **Keep C as the validation-boundary framing**, not the headline: caramel's *semantic* grounding (wrong-threshold/variant where there is no convergence signal, e.g. V2=149 L) is **complementary to** Judge-Agent-style numerical validation and to GROUNDING.md field docs — and caramel can *emit* the latter. This is the honest answer to "is curation necessary?" (RF-013) and the cooperative-ecosystem story, but it is the *boundary*, not the *moat*.

One-sentence rationale: **delegating the borrowable machinery leaves caramel owning exactly the verified-knowledge-layer-plus-per-slice-gate bundle that nothing else integrates — an integration moat (A), framed honestly as complementary to numerical validation (C).**

---

## 5. Rough per-project cost if leaning on hosted APIs

Order-of-magnitude for a single hard-domain build's research stage:

| Path | What you pay | Rough per-project cost |
|---|---|---|
| **Self-hosted PaperQA2 on Claude** (recommended) | Your LLM tokens only. ~$4–5 per deep multi-source question (PaperQA2 reference, GPT-4-class); a project's Stage-01 ≈ tens of load-bearing findings | **~$50–200** in LLM tokens for a full research stage (dominated by RCS rerank calls on a strong model) |
| **Hosted FutureHouse CROW/FALCON** for discovery | ~1–2 credits ≈ **$1–2 per query**; free tier 10/mo, academic 650/mo | **~$20–80** if delegating ~20–50 discovery queries; effectively **free** for academics or low query counts |
| **Kosmos hosted run** (not recommended for caramel) | **$200/run** (200 credits) | **$200 per run** — overkill for bounded per-project research; reserved for the data-heavy scale case |
| **Semantic Scholar / OpenAlex / arXiv** | Free under volume (OpenAlex usage-priced above free tier since Feb 2026) | **~$0** for metadata/discovery at project scale |

**Verdict on cost realism:** self-hosted PaperQA2 on Claude is **materially cheaper** than per-query hosted APIs for anything beyond a handful of queries, and removes an external dependency. Lean on the hosted FutureHouse API **only** for life-science/chemistry discovery where its coverage is superhuman; everything else self-hosts. A typical project's research stage runs in the **low hundreds of dollars** of LLM tokens, not thousands — and the academic free tier makes the hosted path near-zero for the beachhead's research-lab users.

---

_Feeds: domain.md §7 (delegation implications), RF-2026-06-12-015 (the build-vs-integrate decision finding), and the finalized Q-R2-A moat wording (A, framed with C)._
