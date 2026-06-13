# Concept Adjudication: Caramel (Jacquard v2)

_Agent C — Concept-Adjudicator · Stage 03 (Conception) · 2026-06-13_
_Compares only: `concept-from-intent.md` (Agent A, operator's lens) and `concept-from-research.md` (Agent B, sealed research lens)._

**Headline: A and B agree on the core mechanism; they diverge on 6 points, 4 of which need your call.**

---

## 1. Agreements (the solid ground)

A (intent) and B (research) converge independently on the spine of the concept. These are the strongest claims in the whole stage precisely because they were derived from disjoint inputs and still match.

- **AG-1 — The failure mode is real, frequent, and invisible to standard tests.** A anchors on PKGPT tobramycin V2=149 L (11x wrong, code ran and converged); B independently reaches the same example plus SciCode and the Judge-Agent 42%-silently-wrong result. Both agree: compilation, execution, and generic test suites do not catch it. _Solid._

- **AG-2 — The mechanism is a claim-grounded context compiler with per-slice routing.** A: "route only the verified claims that slice depends on into the coder's context." B: "route exactly the verified, status-lifecycled, excerpt-hash-grounded claims a given code slice depends on." Identical core. _Solid._

- **AG-3 — Cite-or-flag at code-generation time is the enforcement primitive.** Both make the coder either cite a claim or surface a visible assumption, at build time, as the thing that makes hallucination detectable. _Solid._

- **AG-4 — Claim granularity beats document granularity.** A's whole FINDINGS-SPEC atomic-finding model; B's R5 ("knowledge atom must be at claim granularity, not document granularity," with GROUNDING.md as the document-scoped foil). _Solid._

- **AG-5 — Verification must precede generation; post-hoc citation is vacuous.** A's "must cite or flag" implies it; B states it explicitly as R2 (the RCS pattern: passages LLM-evaluated for relevance/faithfulness before the claim is written). Both reject bolt-on citation. _Solid._

- **AG-6 — The moat is the bundle/integration, not any single mechanism.** A revised positioning to "first to *bundle* X for per-slice build-time grounding" (A-05); B: "no system currently bundles all four components… the moat is integration, not invention." Exact agreement, including that individual mechanisms have prior art (GROUNDING.md, nanopublications). _Solid._

- **AG-7 — Calibrated abstention is a first-class output.** A's `assumption` flag; B's Component 2 / R6 (PaperQA2 21.9% abstention → 85.2% precision). Both treat "the literature doesn't say" as a feature, not a failure. _Solid._

- **AG-8 — Lighter-than-RDF markdown/frontmatter is the right representation.** A-09 (NetworkX over YAML frontmatter, no RDF/graph DB); B's third structural bullet (lighter-than-RDF serialization that preserves nanopub-style facet separation). Agree on the format _and_ on borrowing nanopub versioning/retraction/contested-ness semantics. _Solid._

---

## 2. Divergences

Each divergence states A's position, B's position, which side the evidence backs and why, and how material it is to the build. B's claims are source-grounded; A's are intent-grounded — flagged plainly where B's grounding warrants it.

### D-1 — Framing axis: "hard-domain category" vs "epistemic traceability gap" *(material; needs operator)*

- **A says:** caramel is a "precision instrument for a specific class of hard-domain software (clinical scoring, signal processing, pharmacometrics, scientific computing)." The domain category is load-bearing in the pitch, the CLAUDE.md identity, and the target-market framing.
- **B says:** the domain category is a *symptom of where the gap bites hardest*, not the axis. The real axis is "the gap between a model's generative confidence and its actual epistemic state about a specific domain claim," and the real taxonomy is **knowledge-claim complexity classes** (Class A structural / Class B domain-semantic / Class C contested) — not domains.
- **Evidence backs:** **B**, on the analytical point. B's reframing is source-grounded (SciCode, PKGPT, Judge-Agent all show the failure is *any domain where the model holds a confident-but-wrong constraint belief*) and it is strictly more precise: it explains *why* the hard domains fail (they are Class-B-dense) rather than treating "hard domain" as a primitive. This is the canonical #8 failure the adjudicator exists to catch: operator framed around example regs/domains; research implies the real axis is a structural property (claim complexity class).
- **But A is not wrong, just coarser:** the domain categories are a legitimate *targeting/marketing* lens even if "claim complexity class" is the truer *engineering* lens. They are not mutually exclusive — B's axis can be the internal model while A's domains remain the go-to-market surface.
- **Materiality:** High for scope and benchmark design (Class B vs Class C distinction changes what you measure and claim — see D-2), moderate for the build itself. It reframes the product's self-description, not its core data structures.

### D-2 — Knowledge curation vs automated numerical validation *(material; needs operator)*

- **A says:** (largely silent). A's concept is the knowledge layer as *the* lever for hard-domain correctness. Numerical/convergence validation is not positioned in A's concept at all.
- **B says:** R4 + Contested-concept-1 — the Judge-Agent study achieves 42%→1.5% silent-failure reduction with *automated classical validation alone, no knowledge layer*. This is "the strongest disconfirming evidence for any claim that knowledge curation alone solves the problem." B's resolution: the two address **different failure classes** — numerical validation catches well-posedness/convergence (CFL errors); semantic grounding catches wrong-threshold/wrong-variant/wrong-constant failures where the code converges on a wrong answer with no signal to check (PKGPT V2=149 L passed convergence). They are **complementary, not substitutes**.
- **Evidence backs:** **B**, decisively and with source grounding (RF-012/RF-013). This is a genuine blind spot in A: A's concept implicitly claims the knowledge layer as the correctness lever without acknowledging that a cheaper, well-documented competitor mechanism (automated numerical validation) captures a large share of the silent-failure reduction. If caramel positions the knowledge layer as catching what numerical validation already catches, the ablation will under-deliver and the positioning is exposed.
- **Materiality:** High. It changes the value claim ("we catch the residual numerical validation *cannot* — the no-convergence-signal class") and it changes the benchmark (you must separate Class B from Class C failures, or the prose/atomic arms get unfairly credited/blamed for failures a free numerical check would have caught). The frequency of Class B vs Class C in the target domains is unresolved (B's Open R2) and decides how large caramel's addressable correctness slice actually is.

### D-3 — Atomic-over-prose: accepted premise vs unproven hypothesis *(material; needs operator)*

- **A says:** A-01 (and the sharpest-statement section) — the operator "treats it as a premise (supported by v1 experience and IfcOracle), not a hypothesis to be tested before building." Phase 0 (the ablation) is explicitly **demoted from a hard gate to a deferred benchmark**. Build proceeds on the belief.
- **B says:** Contested-concept-2 + Open R1 + third structural bullet — atomic-over-prose is **genuinely unproven**. SciCode's scientist-written background (the closest analog to the prose-dump arm) *already* triples success and SciCode's authors warn it "may over-specify." Nothing in the literature shows per-claim atomicity/routing/hashing adds measurable value *over well-structured prose* at 2026 capability. B's explicit instruction: "a correct solution must treat its own value hypothesis as an empirical question — not an axiom — and measure it before building the full system."
- **Evidence backs:** **B**, on epistemics. B is source-grounded that the delta is unmeasured; A's premise rests on v1/IfcOracle experience that is real but is *not* a controlled atomic-vs-prose comparison (IfcOracle is an existence proof of the atomic arm, not a contrast against a prose arm). The operator's own constitution (non-negotiable #6, "correctness is measured, not assumed") actually sides with B — there is an internal tension between that non-negotiable and the Phase-0 demotion.
- **Materiality:** Highest. This is the load-bearing bet. If atomic ≤ prose, A's own stated fallback is "drop the knowledge layer and ship structured research documents." Building the full atomic apparatus before measuring risks building the elaborate arm of an experiment whose cheap arm may match it. The disagreement is precisely *ordering*: measure-then-build (B) vs build-thin-core-then-measure (A).

### D-4 — Per-slice routing: structurally required vs quality-at-the-margin *(low materiality; adjudicable)*

- **A says:** A-02 frames dependency-closure routing as the mechanism, implicitly necessary; the concept treats "inject only the relevant claims" as a structural requirement.
- **B says:** Contested-concept-3 — with ~1M-token windows and context-aware compression (91% of critical info at 68% smaller context), "you must route, can't dump" is *weaker* than in 2024. Lost-in-the-middle effects (11/13 LLMs below 50% baseline by 32K tokens) still support routing, but the honest claim is **"routing improves quality"** (corroborated) not **"routing is the only workable approach"** (no longer supported at 2026 context lengths).
- **Evidence backs:** **B**, on the precise wording. Routing survives as the right approach; only the *justification* shifts from feasibility to quality/correctness-at-the-margin.
- **Materiality:** Low for the build (you route either way). It only affects how the claim is *worded* in positioning — overclaiming "you must route" is falsifiable and should be softened to "routing measurably improves correctness on load-bearing claims." Adjudicable now; recommend adopting B's wording. Not an operator decision unless the operator wants the stronger claim in the pitch.

### D-5 — Contradiction detection: bundled mechanism vs deferred Level-3 *(low/moderate materiality; mostly adjudicable)*

- **A says:** ContraCrow contradiction detection is adopted for FINDINGS-SPEC **Level-3, explicitly deferred** (§4 examples table). It is a future-phase mechanism, not core.
- **B says:** R3 + Component-1 + structural bullet 2 — contradictions are **endemic, not exceptional** (ContraCrow 2.34/paper, 70% expert-validated; the 2025 nanopub knowledge-provenance extension exists *because* multi-source conflicting evidence is common). B lists "contradiction edges on every new ingest" as one of the four mandatory components and warns that a solution treating contradiction as an edge case "will systematically over-certify claims."
- **Evidence backs:** **B** on frequency (source-grounded), but with a real caveat B itself raises: Open R4 — ContraCrow's 60.4% human agreement (vs 75.5% human-human) means the mechanism may over/under-flag in contested domains. So B says "contradiction handling must be first-class" but the literature doesn't yet show it's *reliable enough* to be load-bearing.
- **Materiality:** Moderate. The divergence is about *whether the schema must carry `contradicts` from v1* (B implies yes — the atom needs the facet even if detection automation is deferred) vs *whether contradiction is a deferrable Level-3 feature* (A). These are reconcilable: keep the `contradicts` edge/facet in the schema from day one (cheap, nanopub-aligned, B-supported) while deferring the automated *detection* engine (A's deferral, justified by Open R4's reliability gap). Largely adjudicable; flag the schema-facet point to the operator as a small confirmation.

### D-6 — Magnitude of the lift on 2026 frontier models *(material; needs operator awareness, not a binary decision)*

- **A says:** A's value pillars (esp. cost-democratization, pillar 2) assume providing verified claims "significantly improves" frontier-model output and lets a *cheaper* model reach frontier-grade correctness. The lift is treated as established.
- **B says:** Contested-concept-4 + Open R1 — the 2024 result (+167% from background) "may not hold at the 2026 ~58% base capability." The with-vs-without delta on 2026 frontier models is *unpublished*. B's nuance: the lift may be *concentrated in the ~40% residual* (the silently-wrong cases), where it matters most — but this is plausible, not measured.
- **Evidence backs:** **B** on the uncertainty (the 2026 delta is genuinely unknown). Note this *interacts with* the cost-democratization pillar: the pillar needs the lift to be large enough that a small model + knowledge layer ≈ frontier model. If the lift is small on already-competent base models, the cost-democratization bet weakens even if the catch-the-residual bet holds.
- **Materiality:** Material to the *second* value pillar specifically. Not an either/or design decision — it is a measurement dependency the operator should know rides on the same Phase-0 ablation (so the ablation should be designed to report the *delta-on-cheaper-model* arm, not only correctness in aggregate).

---

## 3. Proposed synthesized concept (Problem model)

Merging the agreements with the better-supported side of each divergence:

> **Caramel is a claim-grounded context compiler that closes the epistemic traceability gap in LLM code generation.** The problem it solves is not a domain category but a structural property: LLM-generated code fails silently when the model implements a **Class-B claim** (a domain-semantic claim — the wrong constant, equation variant, physiological bound, or numerical regime) from a confident-but-wrong epistemic state, with no compilation, execution, or convergence signal to expose it. Hard domains (clinical scoring, pharmacometrics, scientific/signal computing) are the **targeting surface** because they are Class-B-dense — but the engineering axis is the claim-complexity class.
>
> **Mechanism:** verified, atomic, status-lifecycled, excerpt-hash-grounded claims are assembled **verification-first** (passages LLM-evaluated for relevance/faithfulness *before* a claim is written), carry calibrated **abstention** (`type: assumption`) when evidence is absent, and carry **contradiction facets** (`contradicts`) from v1 because contested evidence is endemic. At build time, **per-slice dependency-closure routing** delivers the minimum sufficient set of claims a code slice depends on, and a **mechanical cite-or-flag gate** requires the coder to cite a claim or surface a visible assumption. State lives in git-versioned markdown/frontmatter; no graph DB.
>
> **Positioning, evidence-corrected:**
> - The knowledge layer is positioned as **complementary to automated numerical validation**, not a replacement: it catches the wrong-claim/no-convergence-signal class that numerical validation provably cannot (PKGPT-class), while numerical validation catches well-posedness/convergence violations (CFL-class) more cheaply.
> - Routing is claimed as **"measurably improves correctness on load-bearing claims,"** not "the only workable approach" (honest at 2026 context lengths).
> - The moat is the **bundle/integration** for per-slice build-time grounding — each component has prior art; no system bundles all four. This claim is defensible; the "no one has cite-or-flag" claim is stale and dropped.
>
> **Epistemic stance (the binding correction):** caramel's central value hypothesis — that atomic, routed, hashed findings beat a well-structured prose dump on 2026-model code correctness — is **unproven** and is treated as an empirical question to be measured, not an axiom. The 3-arm ablation (vanilla / prose-dump / atomic-findings) is the instrument; it must separate Class-B from Class-C failures and must report the delta on a *cheaper* model (for the cost-democratization pillar), not just aggregate correctness. **Whether that measurement gates the build, or merely informs a build-already-in-progress, is the operator's call (see D-3).**

The synthesis adopts B on every divergence's analytical content while preserving A's domain-targeting as the market surface and A's git-markdown architecture wholesale.

---

## 4. For the operator — decisions that need your call

Each is framed as mutually-exclusive options; the operator's original framing is always rendered as a full option. One option per decision is marked **(recommended)** with one-sentence reasoning. These feed the operator relay.

### Decision 1 — How is the problem framed (axis)? *(from D-1)*

- **Option A — Hard-domain category framing (operator's original).** caramel is "a precision instrument for hard-domain software (clinical scoring, signal processing, pharmacometrics, scientific computing)." The domain list is the primary self-description everywhere (pitch, CLAUDE.md, docs).
- **Option B — Epistemic-gap / claim-complexity framing (research's).** caramel closes "the epistemic traceability gap"; the engineering axis is Class-B (domain-semantic) claim failures; domains are examples of where Class-B is dense.
- **Option C — Dual framing: epistemic axis internal, domains as market surface. (recommended)** Use B's claim-complexity model as the engineering/benchmark axis and internal truth, and keep A's domain list as the go-to-market/targeting language. _Reasoning: B's axis is strictly more precise and explains why the domains fail, but A's domains are a legitimate and concrete market surface — the two are not in conflict, only at different layers._

### Decision 2 — How is caramel positioned relative to automated numerical validation? *(from D-2)*

- **Option A — Knowledge layer as the correctness lever (operator's implicit original).** Position the knowledge layer as the mechanism for hard-domain correctness; numerical validation is not part of the concept.
- **Option B — Complementary-and-scoped. (recommended)** Explicitly position the knowledge layer as catching the Class-B / no-convergence-signal residual that automated numerical validation provably cannot, and acknowledge numerical validation as the cheaper catch for convergence/well-posedness failures. _Reasoning: B's RF-012 evidence (42%→1.5% from numerical validation alone) is strong and public; not addressing it leaves the value claim exposed and risks the ablation crediting the wrong arm._
- **Option C — Absorb numerical validation into caramel.** Add a numerical-validation stage to the pipeline so caramel covers both Class-B and Class-C. _(Heavier scope; only if the operator wants to own both classes.)_

### Decision 3 — Does the atomic-over-prose ablation GATE the build, or merely inform it? *(from D-3 — the load-bearing one)*

- **Option A — Deferred benchmark, build proceeds (operator's current stance).** Treat atomic-over-prose as an accepted premise from v1/IfcOracle experience; demote Phase 0 from a hard gate; build the thin atomic core now, run the ablation later.
- **Option B — Hard gate before full build. (recommended)** Run the cheap 3-arm SciCode-native ablation *before* building beyond the minimal apparatus needed to run it; only proceed to the full atomic pipeline if arm (c) > arm (b). _Reasoning: B's sources show the atomic-over-prose delta is genuinely unmeasured and SciCode prose already triples success — and the operator's own non-negotiable #6 ("correctness is measured, not assumed") points this way; the fallback ("ship structured research docs") is cheap to reach if the gate fails._
- **Option C — Thin-core-then-gate (hybrid).** Build only the FINDINGS-SPEC schema + validator + routing CLI (the apparatus the ablation needs anyway), run the ablation on that, and gate the *rest* of the pipeline (Stage 01 research engine, Mode B, interface) on the result. _Reasoning: gets a testable artifact and the measurement without a full build-ahead; this may be what the operator already intends by "thin testable core."_
- **Option D — Premise accepted permanently, no gate.** Commit to the atomic thesis on conviction; treat the ablation as marketing evidence (the "headline delta") rather than a go/no-go. _(Highest risk; contradicts non-negotiable #6.)_

### Decision 4 — Does the v1 schema carry the `contradicts` facet, even though automated detection is deferred? *(from D-5)*

- **Option A — Defer contradiction entirely to Level-3 (operator's original).** No `contradicts` edge or facet in the v1 schema; revisit when Level-3 lands.
- **Option B — Schema carries the facet from v1; automated detection deferred. (recommended)** Include the `contradicts` edge/facet and nanopub-style contested-ness separation in FINDINGS-SPEC v1 (cheap, B-supported, avoids a later breaking schema change), but defer the automated ContraCrow-style *detection engine* to a later phase. _Reasoning: B shows contradictions are endemic (2.34/paper) so the atom needs the facet, but Open R4 shows detection reliability (60.4% human agreement) isn't yet good enough to make automated detection load-bearing — so split schema (now) from detection (later)._
- **Option C — Full contradiction detection in v1.** Build ContraCrow-style detection into the v1 ingest. _(Not recommended — Open R4 reliability gap makes it premature.)_

---

### Adjudicated without operator (recorded, not relayed)

- **D-4 (routing wording):** adopt B — claim "routing measurably improves correctness on load-bearing claims," not "routing is the only workable approach." Pure positioning-accuracy fix; no build impact.
- **D-6 (magnitude of lift):** not a binary decision — recorded as a measurement dependency: design the Phase-0 ablation to report the delta **on a cheaper model** (cost-democratization pillar), not just aggregate correctness. Folded into Decision 3's ablation design.

---

_End of adjudication. Agent C does not talk to the operator; the orchestrator relays Decisions 1–4._
