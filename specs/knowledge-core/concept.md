# Concept: Knowledge-Core (Caramel / Jacquard v2)

_Feature ID: `knowledge-core` · Conception pass: 2026-06-13_

> Synthesized output of Stage 03 (Conception). Built from the triangulation — `concept-from-intent.md` (A, operator lens), `concept-from-research.md` (B, sealed research lens), `concept-adjudication.md` (C, comparison) — re-run on **Opus** for the deep pass (Sonnet round preserved under `_round1-sonnet/`), plus the operator's resolution of the divergences (`conception-decisions.md`). The Architect (Stage 04) must design against the **Problem model** below. Links: research `specs/research/domain.md`, findings `input/research-findings/INDEX.md`, constitution `specs/constitution.md`.

## 1. Problem model (first principles)

- **Core axis / taxonomy:** the unit of failure is the **knowledge-claim failure sub-class**, not the domain category. Frontier code models (2026, ~58% SciCode) now emit hard-domain code that **compiles, runs, and converges while being domain-wrong** (~42% silently wrong across 12 domains, RF-012). That residual splits in two:
  - **Numerical / well-posedness sub-class** (wrong stability condition, integrator, conservation — e.g. CFL → 3× stress error): **catchable by automated classical validation** (42%→1.5% with *no* knowledge layer, RF-012). **Out of caramel's scope.**
  - **Domain-semantic sub-class** (wrong threshold / variant / constant / physiological bound — e.g. pharmacometrics V2 = 149 L, ~11× too high, passing convergence): **no intrinsic signal exists to catch it.** **This is what caramel owns**, positioned as the **complement** to numerical validation, never its replacement.
- **Why this is the axis:** it is `domain-intrinsic` and corroborated across SciCode, PKGPT, and the Judge-Agent study (RF-012/013, `CONCEPTS.md`); it explains *why* hard domains fail (they are semantic-residual-dense) instead of treating "hard domain" as a primitive, and it prevents caramel from being measured against — and beaten on — a residual a free numerical check already handles.

**The operator's examples are instances of this structure:**

| Operator's example | Maps to (sub-class) | Notes |
|---|---|---|
| Pharmacometrics — tobramycin V2 = 149 L passing convergence | **Domain-semantic** (in scope) | The flagship case: wrong constant, no convergence signal |
| Clinical scoring thresholds / variants | **Domain-semantic** (in scope) | Wrong-threshold class |
| CFL / numerical-stability violation → 3× error | **Numerical** (out of scope) | Automated validation's job |
| Signal processing | **Mixed** | Semantic params in scope; convergence/stability out |

Hard domains (clinical scoring, pharmacometrics, scientific/signal computing) are the **go-to-market / targeting surface** because they are domain-semantic-dense; the **engineering + benchmark axis is the sub-class**.

## 2. Resolved divergences (intent vs research)

### D1: Problem axis — unified "silent residual" vs numerical/semantic split
- **A (intent) said:** caramel "catches the silent residual"; knowledge-grounding is *the* lever; numerical validation is a footnote.
- **B (research) said:** the residual splits; caramel should own only the domain-semantic sub-class and position as the complement to automated numerical validation — basis: RF-012/013, `CONCEPTS.md`.
- **Adjudicator leaned:** B (domain-intrinsic, well-corroborated). **[deep-pass sharpening]**
- **Operator's resolution:** **Dual framing** — claim-sub-class (own the **domain-semantic** sub-class) as the engineering/benchmark axis and internal truth; the hard-domain list as the market surface. Benchmark measures semantic vs numerical separately.

### D2: Atomic-over-prose — accepted premise vs unproven hypothesis (+ how arm (b) is built)
- **A (intent) said:** treat atomic > prose as an accepted premise from v1/IfcOracle; build now, measure later.
- **B (research) said:** genuinely unproven at 2026 capability; SciCode background already triples success and "may over-specify" — so only a **strong** prose arm makes a (c) > (b) result trustworthy.
- **Adjudicator leaned:** B (the operator's own NN#6 sides with measure-first).
- **Operator's resolution:** **Thin-core-then-gate** — build only FINDINGS-SPEC schema + validator + per-slice routing CLI (the apparatus the ablation needs), run the cheap SciCode-native 3-arm ablation, gate the rest of the pipeline on (c) > (b). **Adopted refinement:** arm (b) is a **strong** SciCode-background-quality prose dump, measured on the **semantic-failure subset**. Strongly-negative (c ≤ b) = redirect to a structured-research-docs product.

### D3: Cost-democratization correctness claim — load-bearing pillar vs evidentiary vacuum
- **A (intent) said:** a cheaper/local model + the knowledge layer reaches frontier-grade domain correctness (pillar 2).
- **B (research) said:** the corpus is **entirely silent** on this — neither supports nor refutes it; the planned single-model ablation does not test it.
- **Adjudicator leaned:** flagged as the second evidentiary vacuum (recommended defer-as-bet).
- **Operator's resolution:** **Test it during the SciCode benchmark** — add a **model-tier axis** (frontier vs local/Ollama) to the ablation so the claim is measured directly (local-arm inference ≈ $0). Build forward on conviction meanwhile ("my gut tells me it's ok. alea iacta est").

### D4: `contradicts` facet in v1 schema
- **A (intent) said:** defer contradiction handling to Level-3.
- **B (research) said:** contradictions are endemic (~2.34/paper); the *atom* needs the facet from v1, though automated detection reliability (60.4% human agreement) isn't load-bearing yet.
- **Adjudicator leaned:** B (split schema-now from detection-later).
- **Operator's resolution:** **Facet now, detection later** — FINDINGS-SPEC v1 carries the `contradicts` edge + contested-ness facet (machine-proposed, **human-adjudicated, never auto-resolved**); the automated detection engine is deferred.

### D7: Comprehension/localization interface
- **A (intent) said:** load-bearing "gate-quality multiplier" in the value story.
- **B (research) said:** silent on it (it's a downstream product bet, not implied by the research).
- **Operator's resolution:** **Deferred behind the proven core** — kept out of the moat/value claim until the core proves out (Part II is build-contingent on Part I).

_Adjudicated without the operator (recorded): routing claimed as "measurably improves correctness on load-bearing claims" not "the only workable approach"; `assumption`-with-risk-tag as an acquisition-stage output + per-hop faithfulness (excerpt-hash + locator on `supported_by`, enforced `implemented_by`); moat phrased as "the bundle enforced per-slice at build time, with continuous mechanical faithfulness."_

## 3. Decisions (A/B/C/D)

### Q1: Problem axis
```
A. Unified "silent residual" framing (operator's original)
B. Adopt the research split — own the domain-semantic sub-class, complement to numerical validation  [recommended]
C. Split internally, unified externally
```
**Answer:** B — dual framing (B's axis as engineering/benchmark truth, domains as market surface).

### Q2: Atomic-over-prose ablation — gate the build, and how is arm (b) built?
```
A. Deferred benchmark, build proceeds; reasonable prose arm
B. Gate before full build, with a strong prose arm  [recommended]
C. Thin-core-then-gate (hybrid)
D. Premise accepted permanently, no gate
```
**Answer:** C (thin-core-then-gate) — with B's quality bar adopted: arm (b) is a strong SciCode-background-quality prose dump on the semantic-failure subset.

### Q3: Cost-democratization correctness claim
```
A. Assert correctness parity, untested
B. Keep delivery, defer the correctness claim as a flagged bet  [adjudicator rec]
C. Make it provable now — add a model-tier axis to the ablation
D. Drop the correctness framing, keep "free" only
```
**Answer:** C — measure it during SciCode benchmark testing via a frontier-vs-local model-tier arm; proceed on conviction meanwhile.

### Q4: Comprehension/localization interface status
```
A. Load-bearing gate-quality multiplier (operator's original)
B. Reclassify as downstream of the proven core  [recommended]
C. Pull a localization mini-eval forward now
```
**Answer:** B — deferred behind the proven core; out of the moat claim until the core proves out.

## 4. Carried into design

- **Problem-model constraints the Architect must honour:**
  - Scope to the **domain-semantic** failure sub-class; treat numerical/well-posedness validation as a **complementary, out-of-scope** mechanism (do not rebuild it).
  - The buildable core is small: **FINDINGS-SPEC schema + validator + per-slice dependency-closure routing + the cite-or-flag gate**, with **continuous per-hop faithfulness** (passage→claim excerpt-hash+locator; claim→claim `contradicts`, human-adjudicated; claim→code enforced `implemented_by`).
  - **Verification-first** assembly; `assumption` and calibrated abstention are first-class outputs; two-kind origin (source-backed vs computed, computed confidence-capped).
  - State in git-versioned markdown/frontmatter; **no graph/vector/RDF/SHACL DB** (constitution-locked).
- **Decisions that fix architecture choices:** Q1 (semantic-sub-class scope + complementary positioning) · Q2 (thin core = schema+validator+routing first; ablation gates the rest; strong arm (b)) · Q3 (ablation carries a frontier-vs-local model-tier axis) · Q4 (interface deferred) · D4 (`contradicts` facet in v1, detection deferred).
- **Deferred / out of scope (operator confirmed):** automated contradiction-detection engine; the comprehension/localization interface; numerical-validation stage; nanopub RDF export + Kosmos multi-agent tier (researcher-facing future options); Mode B warm-loop and the heavier Appendix items (gate on the core proving out).

## Go gate

- **Feature slug set:** `knowledge-core` (recorded in `specs/constitution.md`)
- **Operator approval:** "Go" — _pending_
