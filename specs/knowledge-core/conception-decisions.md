# Conception Decisions — Caramel (Stage 03)

_Operator-resolved · 2026-06-13 · feature slug: `knowledge-core`_
_Round 1 (Sonnet A/B/C) produced the divergences below; operator resolved them. Round 2 re-runs A & B on **Opus** for higher reasoning fidelity ("this is the most important step"). These resolutions stand unless the Opus round materially changes a divergence._

> **Current-decision note:** `specs/current-decisions.md` is the canonical override for later operator decisions.

## The solid spine (A & B agreed, independently — Round 1)

The failure mode is real/frequent/invisible to generic tests · mechanism = claim-grounded context compiler with per-slice routing · cite-or-flag at generation is the enforcement primitive · claim-granularity > document-granularity · verification-before-generation (post-hoc citation is vacuous) · the moat is the bundle/integration, not any single mechanism · calibrated abstention (`assumption`) is first-class · markdown/frontmatter over RDF (borrowing nanopub facet/versioning/retraction semantics).

## Resolved decisions

**D1 — Problem axis → DUAL FRAMING.**
Engineering + benchmark axis and internal truth = **claim-complexity class**: Class-A structural / **Class-B domain-semantic** / Class-C contested. The hard-domain list (clinical scoring, signal processing, pharmacometrics, scientific computing) is the **go-to-market / targeting surface** — domains are where Class-B is dense, not the axis itself. The benchmark must measure **Class-B vs Class-C separately**.

**D2 — Positioning vs automated numerical validation → COMPLEMENTARY-AND-SCOPED** (pre-resolved at the Opus-4.8 critic gate; in constitution).
The knowledge layer catches the **Class-B / no-convergence-signal residual** that numerical validation provably cannot (PKGPT V2=149 L passed convergence); numerical validation catches well-posedness/convergence (CFL-class) more cheaply. Not a replacement.

**D3 — Does the atomic-over-prose ablation gate the build? → THIN-CORE-THEN-BENCHMARK** (updated by `specs/current-decisions.md`).
Build only the apparatus the automated benchmark needs — FINDINGS-SPEC schema + validator + per-slice routing/gate CLI — then run SciCode-style comparisons (vanilla-a / prose-dump-b / atomic-findings-c) against appropriate baselines. The benchmark informs claims, priority, and possible redirection; it is **not** a manual hard gate that blocks all implementation. The benchmark must also report the **delta on a cheaper model** (cost-democratization pillar), not just aggregate correctness.

**D4 — `contradicts` facet in v1 schema? → FACET NOW, DETECTION LATER.**
Operator: "note down found contradictions but process them in detail later — that's fine." So FINDINGS-SPEC v1 carries the `contradicts` edge + nanopub-style contested-ness facet from day one (cheap, avoids a breaking schema migration), but the automated ContraCrow-style **detection engine is deferred** (Open R4: detection reliability only 60.4% human agreement — not load-bearing-grade yet).

## Adjudicated without operator (recorded)

- **D-4 routing wording:** claim "routing **measurably improves correctness** on load-bearing claims," NOT "routing is the only workable approach" (honest at 2026 ~1M-token context).
- **D-6 magnitude of 2026 lift:** unmeasured; a measurement dependency, not a binary — the automated benchmark must report the **delta on a cheaper model** (folded into D3). The cost-democratization pillar rides on this delta being large enough.

## Round 2 (Opus A/B/C) — outcomes

The deeper Opus pass confirmed the spine (10 agreements) and **sharpened the axis**: the silent residual splits into a **numerical sub-class** (automated validation owns it, out of scope) and a **domain-semantic sub-class** (caramel owns it). D1/D2/D4 carried over unchanged; two refinements + one new decision:

- **D2 refinement:** arm (b) must be a **strong** SciCode-background-quality prose dump on the **semantic-failure subset** (else a c>b result isn't trustworthy).
- **D3 (NEW) — cost-democratization correctness claim:** the sealed research is an **evidentiary vacuum** on it. Operator resolution: **Option C** — add a frontier-vs-local **model-tier axis** to the SciCode ablation to measure it directly (local arm ≈ $0); proceed on conviction meanwhile ("alea iacta est").
- **Interface:** deferred behind the proven core (out of the moat claim).
- **Adjudicated:** routing wording softened; per-hop faithfulness (excerpt-hash+locator on `supported_by`, enforced `implemented_by`); moat = "the bundle enforced per-slice at build time, with continuous mechanical faithfulness."

## Post-adjudication refinements (operator, 2026-06-13)

- **Q5 — numerical sub-class → INVARIANT-FINDINGS → TESTS (supersedes the interim "numerical as a Phase-2 stage").** There is no generic numerical validator and we won't pre-specialize per domain (a CFL check is dead weight for pharma). So drop the separate stage: FINDINGS-SPEC carries an **invariant/constraint claim kind**, and the cite-or-flag coder turns those claims into **domain-specific test assertions** per project. **One mechanism (verified claims) catches both sub-classes** — generative claims ground code (semantic errors), invariant claims ground tests (numerical errors). Domain-neutral mechanism, per-project content. External automated numerical validation remains an optional complement where invariants aren't captured.
- **Architecture note (GOFAI/neural hybrid):** the knowledge layer is a *symbolic* spine (truth-maintenance over typed edges, `contradicts`, status lifecycle, and dependency-closure routing) with a *neural* front-end (LLM extraction + entailment-based faithfulness). The deep knowledge-validation research round (`research-plan-knowledge-validation.md`) hardens the neural-faithfulness part and the belief-revision spine.

Canonical synthesis: `concept.md`. Round-1 (Sonnet) artifacts preserved under `_round1-sonnet/`.
