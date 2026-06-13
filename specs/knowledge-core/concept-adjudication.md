# Concept Adjudication: Caramel (Jacquard v2)

_Agent C — Concept-Adjudicator · Stage 03 (Conception) · Opus deep pass · 2026-06-13_
_Compares only: `concept-from-intent.md` (Agent A, operator's lens) and `concept-from-research.md` (Agent B, sealed research lens). Reasoned independently of the prior Sonnet round._

**Headline: A and B agree on the core mechanism; they diverge on 7 points, 4 of which need your call.**

---

## 1. Agreements (the solid ground)

A (intent-grounded) and B (research-grounded, sealed from the operator) converge independently on the spine of the concept. These are the strongest claims in the stage precisely because they were derived from disjoint inputs and still match. They become the skeleton of the synthesis.

- **AG-1 — The enemy is the silent residual, not loud failure.** Both center code that *compiles, runs, and converges while being domain-wrong*, invisible to any test that doesn't encode domain ground truth. A: "the silent residual" (3× CFL, 10× clinical volume, tobramycin V2=149 L). B quantifies it (Judge-Agent: 42% silently wrong across 12 domains/134 cases; SciCode residual ~40% at frontier). Multi-source, no contesting evidence. _Bedrock._

- **AG-2 — The intervention is point-of-use grounding via per-slice routing.** A: route the dependency-closure of verified claims into the coder's context at generation time. B: "route exactly the claims a unit depends on… per-unit, not per-session" (error cascade forces it). Identical core. _Solid._

- **AG-3 — Cite-or-flag at code-generation time is the enforcement primitive.** Both make the coder either cite a verified claim or surface a visible assumption, at build time, as what makes confabulation structurally detectable. _Solid._

- **AG-4 — The atom is one verified claim, with separated facets and a status lifecycle — and the atom is *not* the novelty.** A's atomic FINDINGS-SPEC (assertion/provenance/identity/contested, five `kind`s). B notes this is *20-year-established prior art* (nanopublications + 2025 knowledge-provenance extension; Kosmos two-kind origin). Both agree atomic > document granularity. _Solid._

- **AG-5 — Verification precedes generation; post-hoc citation is vacuous.** A's cite-or-flag implies it; B states it (the RCS pattern — passages LLM-judged for relevance/faithfulness *before* a claim is written; WikiCrow's 24.9% cited-and-unsupported when not checked). Both reject bolt-on citation. _Solid._

- **AG-6 — Calibrated abstention is a first-class output.** A's `assumption` kind; B's mapping of PaperQA2 (abstains 21.9% → beats human precision 85.2%). Both treat "the literature doesn't say" as a feature, not a failure. _Solid._

- **AG-7 — Markdown + thin frontmatter is the right store; no graph/vector/RDF/SHACL DB in the core.** A reaches it by intent + the "ontology rabbit hole" guard. B reaches it via an *informed* rejection (RDF's global-interop overhead buys nothing at 10²–10³ local nodes; GROUNDING.md and even SOTA Kosmos are non-RDF). Same destination, B's grounding strengthens A's call; both borrow nanopub versioning/retraction/contested-ness semantics. _Solid._

- **AG-8 — The moat is the bundle applied per-slice at build time, not any single mechanism.** Both acknowledge every individual mechanism has 2026 prior art (GROUNDING.md, nanopubs, Kosmos, Spec Kit Agents, Tessl); the surviving novelty is the integration. _Solid (B sharpens the phrasing — see D6)._

- **AG-9 — Measure, don't assume; the 3-arm ablation is the kill-test.** Both treat "atomic (c) beats prose-dump (b)" as an unproven empirical claim, run on a domain with objective ground truth, with an explicit kill-condition ("if c ≤ b, drop the knowledge layer / ship structured research docs"). B independently derives the *same single decisive experiment*. Convergence on a falsifiable kill-test from disjoint inputs is the healthiest signal in the stage. _Solid._

- **AG-10 — Contradiction must be representable from day one, machine-proposed but human-adjudicated, never auto-resolved.** A keeps a Phase-1 schema accepting draft `contradicts` edges while deferring the engine. B requires a draft-edge state from day one to avoid a later migration (ContraCrow 60.4% expert agreement → machines propose, humans adjudicate). Same conclusion. _Solid._

---

## 2. Divergences

Each states A's position, B's position, which side the evidence backs and why, and how material to the build. B's claims are source-grounded; A's are intent-grounded — flagged plainly where B's grounding warrants it. Ordered by materiality. **D1 is the load-bearing one and is sharper than an obvious first-pass reading.**

### D-1 — The problem's structural axis: one unified knowledge layer (A) vs a *split* between a semantic sub-class the layer owns and a numerical sub-class it does not (B). **[NEW / materially sharper — highest value]**

- **A says:** the problem is one axis — "the silent residual" — and *semantic* knowledge-grounding (right threshold/variant/constraint) is the lever for it. A3 acknowledges automated numerical validation (Judge-Agent 42%→1.5%) only as a footnote and frames caramel as "complementary to, not a replacement for" it. The apparatus is pitched at "catch the silent residual" as a single, undifferentiated target.
- **B says:** the residual *bifurcates into two sub-classes that need different mechanisms* (B §1.2):
  - **Numerical / well-posedness** (wrong stability regime, CFL violation, non-convergence) — **has a detection signal**; automated classical validation already gets 42%→1.5% *with no knowledge layer at all*.
  - **Domain-semantic** (wrong threshold/variant/constant/bound; V2=149 L passes convergence) — **no intrinsic signal**; only knowing the correct value catches it.
  B's conclusion: the knowledge layer's *uniquely defensible territory is the semantic sub-class only*. It must be positioned and tested as the **complement** to numerical validation, never its replacement; the numerical arm is out of scope (someone else's mechanism).
- **Evidence backs:** **B, decisively, on source-grounding.** This is B's single most important structural claim and it is `domain-intrinsic` (RF-012/013), not operator-leaked; RF-013 is an honest disconfirming pass the corpus itself surfaces. A is not *wrong* — A's own A3 flags exactly this as "a live challenge… the kind of divergence the adjudicator must surface" — but A treats it as a caveat to a unified thesis, whereas B shows it is the axis that **narrows the entire problem and scopes the moat**.
- **Why it is sharper than a first pass:** a naive read calls this "agreement with a footnote" — both mention numerical validation, both say complementary, move on. The deeper read: the split changes *what the product is measured against and what it can honestly claim.* If the layer is scoped to the semantic sub-class, then (a) the ablation must be run on the **semantic subset of failures specifically**, or it dilutes the layer's measured value with numerical failures a free validator would have caught anyway; (b) the honest claim is "I catch the residual that has *no* convergence signal," not "I catch the silent residual"; (c) the numerical-validation arm being out of scope further sharpens the small build surface. A's framing risks measuring against the whole 42% and either over-claiming or being beaten by a cheap post-hoc validator on a part of the residual the layer was never the right tool for.
- **Materiality:** **Maximum.** Mis-scoping here propagates into the benchmark, the positioning, and the moat claim. This is the #8-failure pattern (operator framed around the silent-residual *category*; research implies a *structural axis* one level down) recurring at the concept level — exactly what this stage exists to catch.

### D-2 — What the ablation must isolate: "atomic beats prose" as thesis-with-stable-conviction (A) vs "genuinely unproven, and the literature mildly warns *against* it" (B). *(material; needs operator)*

- **A says:** A1 is the entire thesis; the operator treats it as a claim to be proven and has stably held the *conviction* through every change in the test's form. The posture is confident-pending-proof: the ablation will show (c) > (b). A leans on v1/IfcOracle experience.
- **B says:** sharper and more skeptical. The **prose-dump analog already lifts models** — SciCode's "scientist-written background" *is* structured prose with no atomicity/locators/hashes — and its own authors warn curated background "may over-specify." **Nothing in the literature shows atomic > prose.** B calls this "the highest-stakes open question; the whole concept's marginal value over a prose dump rests on it."
- **Evidence backs:** **B on epistemic posture; no disagreement on the experiment itself.** Both want the same 3-arm ablation (AG-9). The divergence is *prior probability and test design*: A leans "expect (c) > (b)"; B leans "(c) > (b) is unestablished and there's a specific reason (over-specification) it could fail." B's posture is source-grounded and should govern how the test is built — isolate the marginal value of *atomicity/locators/hashes/routing over good prose*, with arm (b) constructed as a *strong* prose dump, not a strawman. Note A's own constitution NN#6 ("correctness is measured, not assumed") sides with B.
- **Materiality:** **High, but mechanism already converged (AG-9).** Refines *how* the agreed kill-test is framed, not whether it runs. Relayed because it changes arm (b)'s construction.

### D-3 — Cost-democratization correctness claim: a load-bearing pillar (A) vs an evidentiary vacuum the research is silent on (B). **[NEW / sharper than "magnitude of lift" — second evidentiary vacuum]**

- **A says:** **A4 — load-bearing, central, post-blueprint.** A whole second value pillar: a cheaper/smaller/local model + the knowledge layer reaches **frontier-grade domain correctness**, durable as base models improve, deliverable free + OSS + BYOK + Ollama-in-v1. A explicitly flags it as *the newest and least-tested belief*.
- **B says:** **effectively nothing.** B never derives a cost-democratization axis. The closest the sealed corpus reaches is RCS retrieval cost ($4.48/article, depth saturates 20–30) as a *tuning* concern. B's "cannot determine" list (§5) does not even raise the cheap-model claim — because the corpus contains no finding bearing on "a smaller/local model + layer = frontier-grade domain correctness."
- **Evidence backs:** **Neither — and that silence *is* the finding.** Per my agent definition, a claim that can't be settled from the concept docs is a divergence to surface, not one I resolve. **A4 is the least-grounded load-bearing belief in the whole concept** — central to the operator's vision, untouched by the research lens. The free/OSS/BYOK/local *delivery* is a settled values/licensing decision (constitution NN#8). The *correctness* sub-claim riding on it is unmeasured **and unmeasurable from current findings** — and crucially, the current Phase-0 ablation (single capable model, arms a/b/c) **does not test it**: it has no model-tier axis.
- **Why it is sharper than a first pass:** the obvious read (and the prior round's) frames this as "the magnitude of the 2026 lift is unknown" — a measurement-dependency footnote. The deeper read is that the cost-democratization *correctness parity* claim is a structurally separate, untested bet that the current experiment is **not designed to settle**; treating it as proven, or letting an aggregate ablation be read as evidence for it, would be the weakest move in the concept.
- **Materiality:** **High and structurally distinctive.** Deserves an explicit operator call: defer the claim, add a model-tier axis to test it, or drop the correctness framing and keep only "free and accessible."

### D-4 — Per-slice routing: "structurally required" (A) vs "favored for quality-at-the-margin, not feasibility, and weaker than in 2024" (B). *(low materiality; adjudicable)*

- **A says:** A2 / problem-model — dependency-closure routing is structurally load-bearing; a prose dump is "too big (gets skipped/ignored)." Routing presented as necessary.
- **B says:** the two reasons for routing have *separated*: (i) **feasibility** ("you can't dump it all") has **eroded** — ≈1M-token windows, context-aware compression retaining 91% info at 68% context; (ii) **quality** still holds — lost-in-the-middle kills the naive whole-dump (11/13 LLMs <50% recall by 32K), and error cascade (5.7× subproblem→main gap) poisons downstream. Verdict: routing favored for **precision on load-bearing claims**, not because dumping is impossible.
- **Evidence backs:** **B on the *reason*; both agree routing is the right design.** The conclusion (route per-slice) is unchanged. Defending the obsolete feasibility argument would be a credibility liability as windows grow; soften the claim to "routing measurably improves correctness on the load-bearing claims."
- **Materiality:** **Low.** No build impact; positioning-accuracy fix. Adjudicated below; relayed only if the operator wants the stronger claim in the pitch.

### D-5 — Absence-of-evidence as an *upstream* discipline + faithfulness checkable on every hop. *(low/moderate; mostly adjudicable)*

- **A says:** `assumption` is a first-class `kind` (present, load-bearing in the taxonomy).
- **B says:** goes one step upstream — abstention is a *calibration discipline at the acquisition stage*, not only a storage state (PaperQA2 abstains 21.9% → beats human precision; forcing a confident claim where evidence is absent *manufactures* the silent failure). And faithfulness must be *mechanically checkable on every hop*: passage→claim needs excerpt-hash + locator (or `supported_by` is unfalsifiable — WikiCrow 24.9% cited-and-unsupported), claim→code needs an enforced `implemented_by`.
- **Evidence backs:** **B adds source-grounded depth A doesn't contradict.** A has the object (`assumption`); B supplies the empirical reason it must exist at *acquisition* time and the faithfulness mechanism (excerpt-hash) that makes citations checks rather than opinions.
- **Materiality:** **Moderate, complementary — no conflict.** Fold B's framing in: it's a design constraint on the *research stage* and on the schema (excerpt-hash facet), not just a storage label. Adjudicated below.

### D-6 — Moat phrasing: "integration of the mechanisms, competitors can't cheaply retrofit" (A) vs "the bundle applied *per-slice at build time*, where that qualifier is the load-bearing part" (B). *(low for build; real for positioning)*

- **A says:** A6 — the moat is the *integration*; Superpowers could add a research skill in a weekend but can't cheaply retrofit the findings ontology + routing closure + comprehension interface.
- **B says:** agrees the bundle is the moat but **locates the novelty more precisely**: not "the bundle" in the abstract, but the bundle *enforced per-slice at the moment of code generation*, with continuous mechanical faithfulness on every hop. Every mechanism has 2026 prior art (B re-scores all six). B also *drops the comprehension interface* from the moat (its sealed corpus is silent on it — see D-7), whereas A includes it.
- **Evidence backs:** **B sharpens A; not a conflict.** A flagged this as "an adjudication point on phrasing." B's precise version survives the "but X already does cite-or-flag / atomic claims" objection. Adopt it.
- **Materiality:** **Low for the build, real for positioning.** Adjudicated below.

### D-7 — The comprehension/localization interface: load-bearing "gate-quality multiplier" (A) vs absent from the research lens entirely (B). **[evidentiary vacuum; scoping confirmation]**

- **A says:** §4 — the interface is the "gate-quality multiplier" (gates silently fail when the human can't comprehend fast enough and rubber-stamps), with localization quality the named *keystone risk*. Build-contingent on Part I, but central to the value story; A itself flags the unresolved tension "is the interface core to the value, or downstream of it?"
- **B says:** **silent.** The sealed corpus yields no findings on a comprehension/localization interface; B neither derives nor needs one — it appears nowhere in B's concept, assumptions, or moat.
- **Evidence backs:** **Neither — second evidentiary vacuum.** B's silence reflects corpus scope, not disagreement. The research can't speak to the interface because nothing was researched on it. This *resolves A's own unresolved tension*: the interface is **downstream of the core value, not part of what the research-implied concept proves** — correctly parked behind Part I.
- **Materiality:** **Low for Phase 0–1 (already deferred); high as a scoping confirmation.** Verdict: keep deferred; the research gives no reason to pull it into the provable core. Relayed only as a confirm-or-promote choice (D-op-4).

---

## 3. Proposed synthesized concept (Problem model)

Merging the agreements with the better-supported side of each divergence:

> **Caramel is a context compiler for the domain-*semantic* correctness residual.** Frontier code models now emit hard-domain code that compiles, runs, and converges while being domain-wrong. That residual splits in two: a **numerical** sub-class (wrong stability/integrator/conservation — *catchable by automated validation, already ~42%→1.5% with no knowledge layer; explicitly out of caramel's scope*) and a **domain-semantic** sub-class (wrong threshold/variant/constant/bound — *no convergence signal exists to catch it*). **Caramel owns the semantic sub-class and positions itself as the complement to automated numerical validation, never its replacement.** Hard domains (clinical scoring, pharmacometrics, scientific/signal computing) are the **targeting surface** because they are semantic-residual-dense; the engineering axis is the sub-class, not the domain category.
>
> **Mechanism:** a local, file-based corpus of **atomic verified claims** — markdown bodies + thin typed YAML frontmatter, one claim per file, with separated provenance/identity/contested facets, a status lifecycle, two-kind origin (source-backed vs computed, the computed/interpretation tier confidence-capped), and `assumption` as a first-class state minted whenever the literature is silent. Claims are assembled **verification-first** (passages LLM-judged for relevance/faithfulness *before* a claim is written). Faithfulness is **mechanically checkable on every hop**: passage→claim (excerpt-hash + locator), claim→claim (`contradicts` edges, machine-proposed but **human-adjudicated, never auto-resolved**, schema present from v1), claim→code (enforced cite-or-flag — `implemented_by` or a flagged assumption). At code generation the coder receives the **exact per-slice dependency closure** and must cite-or-flag — routed per-slice not because context won't fit (it increasingly does) but because dumping degrades precision on load-bearing claims and errors cascade (5.7× accumulation gap). State lives in git-versioned markdown/frontmatter; **no graph/vector/RDF/SHACL DB.**
>
> **The build surface is deliberately tiny.** Evidence acquisition is a self-hosted library (PaperQA2); the atom/lifecycle/contradiction designs are borrowed (nanopublications/Kosmos/GROUNDING.md); numerical validation is someone else's mechanism. What is *built* is the un-commoditized residue — the verified-knowledge layer + per-slice routing + the cite-or-flag gate, **enforced per-slice at build time** — that, plus the continuous-faithfulness property, is the entire defensible novelty.
>
> **Positioning, evidence-corrected:** moat = the **bundle enforced per-slice at build time** (each component has prior art; the per-slice-build-time qualifier is load-bearing); routing claimed as **"measurably improves correctness on load-bearing claims,"** not "the only workable approach."
>
> **Epistemic stance (the binding correction):** caramel's central value hypothesis — that atomic/routed/hashed claims beat a *strong* structured-prose dump on 2026-model code correctness — is **unproven**, and the literature mildly warns curated background "may over-specify." It is treated as an empirical question, not an axiom. The 3-arm ablation (vanilla / strong-prose-dump / atomic-findings) is the instrument; it must be run on the **semantic-failure subset** specifically, with arm (b) at SciCode-background quality. **Whether the measurement gates the build or merely informs a build-in-progress is the operator's call (D-op-2).**
>
> **Carried over but outside what the research proves** (legitimate operator bets, not synthesis-supported): (i) the **cost-democratization correctness claim** — delivery (free/OSS/BYOK/Ollama) is settled by constitution NN#8; the *correctness-parity* claim is untested and untestable from current findings, and the current ablation has no model-tier axis to test it; (ii) the **comprehension/localization interface** — correctly deferred behind Part I; the research lens neither supports nor needs it.

The synthesis adopts B on every divergence's analytical content while preserving A's domain-targeting as the market surface, A's git-markdown architecture wholesale, and A's two operator-only bets (cost-democratization, interface) as explicitly-flagged deferred/untested items rather than load-bearing proven claims.

---

## 4. For the operator — decisions that need your call

Each is framed as mutually-exclusive options; the operator's original framing is always rendered in full as an option. One per decision is marked **(recommended)** with one-sentence reasoning. These feed the operator relay.

### Decision 1 — How is the problem scoped (the axis the product claims to solve)? *(from D-1 — the load-bearing one)*

- **Option A — Unified "silent residual" framing (operator's original).** caramel "catches the silent residual"; knowledge-grounding is the lever; automated numerical validation is a footnote/complement.
- **Option B — Adopt the research split. (recommended)** caramel owns the **domain-semantic** sub-class (no convergence signal) and is positioned explicitly as the **complement** to automated numerical validation, which owns the numerical sub-class and is out of scope; the ablation is measured on the semantic-failure subset. _Reasoning: the split is `domain-intrinsic` and well-corroborated, and it prevents the product from being measured against — and beaten on — a residual it was never the right tool for, while sharpening both the moat and the benchmark._
- **Option C — Split internally, unified externally.** Use the semantic/numerical split for benchmark design and scope, but keep the external pitch unified for simplicity, revisiting if a reviewer or user challenges it.

### Decision 2 — Does the atomic-over-prose ablation gate the build, and how is arm (b) built? *(from D-2 + AG-9)*

- **Option A — Deferred benchmark, build proceeds; reasonable prose arm (operator's current stance).** Treat atomic-over-prose as an accepted premise from v1/IfcOracle experience; build the atomic core now and run the ablation later against a reasonable prose dump.
- **Option B — Gate before full build, with a *strong* prose arm. (recommended)** Run the cheap SciCode-native 3-arm ablation *before* building beyond the apparatus needed to run it; build arm (b) as a **strong** structured-prose dump (SciCode-"scientist-written-background" quality) on the semantic-failure subset; proceed only if (c) > (b). _Reasoning: the literature shows good prose already lifts models and warns it "may over-specify," so only a strong (b) makes a (c) > (b) result trustworthy — and the operator's own NN#6 ("correctness is measured, not assumed") points this way; the fallback ("ship structured research docs") is cheap to reach if the gate fails._
- **Option C — Thin-core-then-gate (hybrid).** Build only the FINDINGS-SPEC schema + validator + routing CLI (the apparatus the ablation needs anyway), run the ablation on that, and gate the *rest* (Stage-01 research engine, Mode B, interface) on the result. _Reasoning: gets a testable artifact and the measurement without a full build-ahead; may already be what the operator means by "thin testable core."_
- **Option D — Premise accepted permanently, no gate.** Commit to the atomic thesis on conviction; treat the ablation as marketing evidence rather than go/no-go. _(Highest risk; contradicts NN#6.)_

### Decision 3 — How is the cost-democratization *correctness* claim handled? *(from D-3 — second evidentiary vacuum)*

- **Option A — Treat it as a values/delivery pillar only, assert the correctness parity (closest to operator's current state).** Ship free/OSS/BYOK/Ollama per NN#8 and assert that a cheaper/local model + layer reaches frontier-grade domain correctness, without testing it in Phase 0.
- **Option B — Keep delivery, explicitly defer the correctness claim as an unproven bet. (recommended)** Ship free/OSS/BYOK/Ollama unchanged, but log the cheap-model-reaches-correctness claim as a flagged assumption and do **not** let the single-model Phase-0 ablation be read as evidence for it. _Reasoning: the research corpus is entirely silent on this claim, so asserting it as proven would be the least-grounded load-bearing statement in the concept, and the current ablation does not test it._
- **Option C — Make it provable now: add a model-tier axis to the ablation.** Run arms a/b/c × (frontier model vs local/Ollama model) so the cheap-model-reaches-correctness claim is measured directly. _(Costlier benchmark; turns the newest belief into a tested one.)_
- **Option D — Drop the correctness framing entirely.** Keep only "free and accessible" as the pillar, with no claim about correctness parity. _(Narrowest, most defensible.)_

### Decision 4 — What is the status of the comprehension/localization interface in the concept? *(from D-7 — evidentiary vacuum)*

- **Option A — Keep it as a load-bearing "gate-quality multiplier" in the value story (operator's original).** Build-contingent on Part I but central to the pitch and the moat.
- **Option B — Reclassify it as downstream of the proven core. (recommended)** Keep it deferred behind Part I and don't let it carry weight in the moat or value claim until the core (AG-1–AG-10) proves out. _Reasoning: the research lens is entirely silent on it, which confirms the operator's own unresolved tension — it is a product bet downstream of the provable concept, not part of what the research implies._
- **Option C — Pull localization-quality forward as its own small eval now.** The operator already names it the keystone risk; treat it as core-adjacent rather than fully deferred, with a mini-eval in Phase 0/1.

---

### Adjudicated without operator (recorded, not relayed)

- **D-4 (routing wording):** adopt B — claim "routing measurably improves correctness on load-bearing claims," not "routing is the only workable approach." Positioning-accuracy fix; no build impact.
- **D-5 (upstream abstention + per-hop faithfulness):** adopt B — allow `assumption`-with-risk-tag as an output of the *acquisition* stage, and require excerpt-hash + locator on `supported_by` and an enforced `implemented_by` on claim→code. Folds into the FINDINGS-SPEC schema; no conflict with A.
- **D-6 (moat phrasing):** adopt B — moat = "the bundle enforced per-slice at build time, with continuous mechanical faithfulness," dropping the comprehension interface from the moat claim. Same moat, stated un-disprovably.

---

_End of adjudication. Agent C does not talk to the operator; the orchestrator relays Decisions 1–4._
