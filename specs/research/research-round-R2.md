# Research Round R2 — Domain Research: Jacquard v2 (Caramel)

> 🗄 **ARCHIVED (2026-06-16).** Round log. Durable content lives in `input/research-findings/` (RF-*) and [domain.md](domain.md). Kept for history.

_Round: 2 of N · Date: 2026-06-12 · Researcher: Domain-Researcher (deep pass after opus critique)_

**What this round did:**
- Re-baselined the failure thesis on 2026 models (SciCode 4.6% → ~58% SOTA); reframed "fail" → "silently wrong on the residual ~40%."
- Characterized how SOTA stores scientific knowledge: Kosmos shared world model, PaperQA3, nanopublications + 2025 knowledge-provenance — feeds FINDINGS-SPEC.
- Engaged the 2026 grounding/correctness systems Round-1 missed (GROUNDING.md, Tessl Registry, Spec Kit Agents); restated the moat honestly.
- Resolved the agentic-loop fork (relay vs Kosmos shared-store).
- Fixed all integrity errors (SciCode author, PKGPT/DomAgent dates, p-value transplant, 13.2 L, warfarin, GSD URL, Superpowers stars, Snyk scope).
- Broadened silent-failure evidence (Judge Agent: 42% across 12 domains).
- Ran a disconfirming pass; populated CONCEPTS.md "Contested by."

New findings: RF-2026-06-12-008 … 014. New digests: RP-kosmos-edison-2025, RP-grounding-md-palmblad-2026, RP-nanopublications-knowledge-provenance-2025, RP-spec-kit-agents-2026.

---

## Open Questions — Round 2

_Three genuinely NEW decisions arose from the deep pass. Answer A/B/C/D or free text. Blank = researcher's recommended default applies. These shape positioning, the Stage-01 research engine, and FINDINGS-SPEC (the most important artifact)._

---

### Q-R2-A: Moat repositioning — cite-or-flag is no longer unique (GROUNDING.md, 2026)

GROUNDING.md (arXiv:2604.21744, Apr 2026) already does cite-or-flag + domain-constraints-over-intent + versioned provenance for hard-domain (mass-spec proteomics) code. Nanopublications cover the atom + contradiction; Kosmos covers per-claim traceability. So Round-1's "no competitor has cite-or-flag / excerpt-hashes" is refuted. The honest, defensible moat is narrower.

**Question:** How should the moat be positioned going forward?

A. **"First to bundle [atomic + verified + locator-hashed + per-slice-routed + cite-or-flag-gate] for build-time code grounding."** Accept that individual mechanisms exist elsewhere; the moat is the *integration for per-slice build-time grounding*. (Researcher's recommendation.)
B. **Lean on the two genuinely-thinnest-elsewhere pieces** — claim-level excerpt-hash faithfulness + status-lifecycle dirty-propagation — as the sharp edge, with per-slice routing as the delivery vehicle.
C. **Reposition as complementary infrastructure**, not a moat — caramel is the *semantic-grounding* layer that pairs with automated numerical validation (Judge-Agent style) and with GROUNDING.md-style field docs (caramel could even *emit* them). Compete on integration + UX, not defensibility.
D. **Other / discuss.** _______

**Answer:** **Deferred pending a build-vs-integrate evaluation (round 3).** Operator raised the key question: rather than rebuild competitors' complex functionality, should caramel **use their APIs** (FutureHouse/PaperQA, Kosmos, nanopub tooling)? The moat framing — A (integration-moat) vs C (complementary-infrastructure) — depends on that answer; both are consistent with heavy API delegation. Round 3 evaluates which systems expose usable APIs (coverage, cost, licensing) and recommends build/integrate/borrow per component; moat positioning finalized after. (Leaning A or C.)

---

### Q-R2-B: Stage-01 research-engine architecture — relay loop vs multi-agent-over-shared-store

Kosmos (Nov 2025) superseded PaperQA2's single loop with a multi-agent system over a shared structured world model (≈200 rollouts, data-heavy, long-horizon). Caramel's relay loop is right for *bounded* per-project research; caramel's on-disk findings corpus already plays the world-model role, so the shared-store pattern is reachable as "the relay loop with concurrency."

**Question:** What is the Stage-01 direction?

A. **Relay loop for Phase 1; document shared-store concurrency as the Appendix-class scale upgrade** (benchmark it only if research becomes data-heavy). (Researcher's recommendation — cheapest, no rewrite.)
B. **Go multi-agent-over-shared-store now** — treat the findings corpus as a first-class shared world model with concurrent research sub-agents from Phase 1.
C. **Defer to Stage 04 (Architect)** — research has characterized the fork; the choice is architectural.
D. **Other / discuss.** _______

**Answer:** **A for Phase 1 (relay loop), with the relay-vs-shared-store upgrade formally deferred to Stage 04 (Architect) — i.e. A now, C for the upgrade decision.** Operator: "I don't understand well enough to answer now." Plain framing recorded for later: relay loop = one researcher works → reports → is re-dispatched to go deeper (current design); shared-store = concurrent researchers over one shared knowledge corpus (Kosmos-style), more powerful but more complex. Keep the relay loop now (no rewrite cost, loses nothing); Architect decides if/when to upgrade.

---

### Q-R2-C: FINDINGS-SPEC storage format — markdown-frontmatter vs richer schema (now informed by nanopublications)

The established atom for "verified claim + provenance + contradictions" is the nanopublication (RDF: assertion/provenance/publicationInfo + 2025 knowledge-provenance graph for supporting+conflicting evidence). Caramel's "no OWL/RDF/SHACL" cap is now defensible (local single-project, semantic work delegated to LLM judges, peers converging on markdown) — but the rejection should be *recorded as informed*, and two ideas are worth borrowing.

**Question:** Confirm the storage direction for FINDINGS-SPEC v0.1.

A. **Keep markdown-frontmatter; record the informed markdown-over-RDF rationale (citing nanopublications); borrow (i) explicit separation of assertion/provenance/identity/contested-ness facets and (ii) nanopub versioning/retraction semantics for the `superseded`/`retracted` lifecycle.** (Researcher's recommendation.)
B. **Keep markdown but borrow nothing** — the current FINDINGS-SPEC is sufficient; just add a one-line "we considered nanopublications/RDF and rejected them because…" note.
C. **Adopt a richer/hybrid schema** — e.g. emit nanopub-compatible RDF as an export byproduct (for interop / future ecosystem) while authoring in markdown. (Heavier; only if interop is a near-term goal.)
D. **Other / discuss.** _______

**Answer:** **A — keep markdown-frontmatter and borrow the best ideas** (nanopublication facet separation: assertion / provenance / identity / contested-ness; plus versioning + retraction semantics for the `superseded`/`retracted` lifecycle). Operator: "borrow from the best or use their api." The "use their API" angle (e.g. emitting/consuming nanopub-compatible records, option C's export idea) is folded into the round-3 build-vs-integrate evaluation rather than decided here.

---

_Researcher's note: if the operator leaves all three blank, the recommended defaults (A/A/A) are internally consistent and require no schema rewrite — they refine positioning and record an informed rationale rather than change the build. The one item that genuinely needs operator attention regardless of these answers is that **Phase-0 must run on 2026 frontier models and prove atomic (c) > prose (b)** — at ~58% base capability this is no longer obvious, and it is the kill-condition for the whole knowledge-layer thesis (RF-011, RF-013)._

_Orchestrator (2026-06-12): Operator was shown the Phase-0 kill-condition explicitly and chose to **keep Phase 0 dropped** — proceed on conviction (v1/IfcOracle prior); the ablation remains a later published benchmark, not a gate. Risk acknowledged and logged; constitution non-negotiable #6 unchanged. The operator's build-vs-integrate / "use their API" instinct (raised on Q-R2-A and Q-R2-C) opens a **Round 3** evaluation before the research-approval gate; the moat wording (Q-R2-A) is finalized after it._

_Round-2 answers recorded: 2026-06-12 by orchestrator (operator confirmed). Round 3 = build-vs-integrate / API-delegation evaluation, then the research-summary approval gate._
