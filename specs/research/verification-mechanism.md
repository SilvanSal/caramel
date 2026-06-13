# Verification Mechanism — FINDINGS-SPEC Hardening (Knowledge-Validation Round, first-run synthesis)

_Stage 01 deep round · 2026-06-13 · scope: `specs/current-decisions.md` §3/§7 first-run write only (this file + tracker). No RF-*, digests, INDEX, or CONCEPTS yet._

## 0. Context check (kept the round on-target)

- Moat = a **build-time context compiler**: atomic verified claims routed per-slice into code generation under a **cite-or-flag** gate. NOT generic RAG/fact-checking.
- The only verification today is `supported_by.excerpt_sha256` — proves the quoted passage **exists**, not that the **claim follows from it** (the circularity hole the critic flagged).
- Four validation surfaces, not one: **passage→claim** (faithfulness), **claim→claim** (synthesis follows from parents), **claim→code** (`implemented_by` honors the claim), **invariant→test** (`constrains` yields a non-vacuous test).
- Hard caps hold: 6 nodes / 6 edges / 5 provenance kinds; NetworkX over frontmatter; **no graph/vector/RDF DB**; free/BYOK/**local-runnable** (constitution #8).
- `verified` stays narrowly defined (passed the faithfulness gate; not world-truth) per current-decisions §3.
- Tiering vocabulary used below: **schema-now** (field/shape), **validator-now** (deterministic, free/local), **LLM-judge-later** (agent proposes, runs on BYOK or a local NLI model), **human-only** (adjudication).

## 1. Headline finding

The literature converges on a single correction: **faithfulness = entailment, not existence.** A claim is attributable only if the cited passage **entails** it (AIS/AutoAIS/NLI). The excerpt-hash is a *tamper/existence* check (keep it, it's free), but the **gate to `verified` must be an entailment verdict** (`support | partial | neutral | contradict`), with `neutral`/insufficient → routed to `assumption`. Crucially, **do not use the model's own confidence** to decide this: 2026 work shows high-confidence hallucinations have *low* semantic entropy (the model is confidently wrong) — which is precisely caramel's silent-residual failure mode. Confidence must be derived from **source-entailment strength**, not self-report. This single change, applied to all four surfaces, is the round's deliverable.

## 2. Source table

| # | Source (year) | Literature | Contributes | Free/local? |
|---|---|---|---|---|
| S1 | **Measuring Attribution in NLG / AIS** (Rashkin et al., arXiv:2212.08037, CL 2023) | Attribution | The AIS definition: output must be *attributable to identified sources*; the formal target for `supported_by` | n/a (definition) |
| S2 | **AutoAIS / TRUE** (NLI faithfulness) | Attribution | NLI premise=passage, hypothesis=claim → faithful/unfaithful; automates AIS at sentence level | **Yes** (small NLI model runs local) |
| S3 | **A Comparative Analysis of Faithfulness Metrics vs Humans** (arXiv:2408.12398; 2406.15264) | Attribution | NLI attribution = **high precision, low recall** vs humans → use as proposer + human fallback, not silent autogate | Yes |
| S4 | **VeriCite** (arXiv:2510.11394, 2025) | Attribution | Reliable citation verification in RAG; recent system design | Yes |
| S5 | **FActScore** (Min et al. 2023) | Atomic extraction | Factual precision over **atomic** claims; baseline for atomicity | Yes |
| S6 | **SAFE** (Wei et al. 2024) | Atomic extraction | Claim-wise verify + **decontextualization** stage (self-contained facts) | Yes |
| S7 | **VeriScore** (arXiv:2406.19276, 2024) | Atomic extraction | Extract only **verifiable** claims; verifiable vs unverifiable split | Yes |
| S8 | **Molecular Facts: Desiderata for Decontextualization** (arXiv:2406.20079, 2024) | Atomic extraction | Atomicity **+ minimal decontextualization** balance; over-decontext adds errors | Yes |
| S9 | **Claimify / VeriFact / FaStfact / DecMetrics** (2505.09701, 2510.12839, 2509.04483, 2025) | Atomic extraction | Refined/faster verifiable-claim extraction; structured decomposition scoring | Yes |
| S10 | **SciFact / SciFact-Open** (Wadden et al.) | Claim verification | Pipeline = **retrieval → sentence selection → textual entailment**, verdict `SUPPORT/REFUTE/NEI`; `NEI` is first-class | Yes |
| S11 | **SciClaims / Matter-of-Fact / ClimateCheck 2026 / FactDetect** (2503.18526, 2506.04410, 2026) | Claim verification | Recent end-to-end scientific claim analysis; full-text claim extraction | Yes |
| S12 | **Semantic Entropy** (Farquhar/Kuhn, Nature 2024) | Calibration | Sampling+meaning-clustering detects uncertainty-driven hallucination | Yes |
| S13 | **Entropy Alone is Insufficient for Safe Selective Prediction** (arXiv:2603.21172, 2026) | Calibration | **KEY caveat:** high-confidence hallucinations have low entropy → self-confidence fails on the silent residual | Yes |
| S14 | **SConU / Adaptive Conformal Prediction for Factuality** (ACL 2025) | Calibration | Conformal **coverage guarantees** for abstention thresholds | Yes |
| S15 | **UQ for Hallucination Detection: survey** (arXiv:2510.12040, 2025) | Calibration | Map of methods; grounds the "calibration ≠ correctness" boundary | n/a |
| S16 | **Reason Maintenance / JTMS** (truth-maintenance systems) | KB consistency | Formal grounding for caramel's **dirty-propagation**: justifications + retraction | **Yes** (deterministic) |
| S17 | **Rational Belief Revision in LLMs / Model Editing** (arXiv:2406.19354, 2024) | KB consistency | `supersedes` semantics: revise when new belief more reliable; consistency on update | n/a |
| S18 | **KG Validation by integrating LLMs + human-in-the-loop** (ScienceDirect, 2025) | KB consistency | Validates the **agent-proposes / human-adjudicates** split for edges | Yes |
| S19 | **Contradiction Graph Analysis / HalluMat** (arXiv:2512.22396, 2025) | KB consistency | Multi-stage verification; contradiction clusters as a consistency signal | Yes |
| S20 | **VeriEquivBench** (arXiv:2510.06296, 2025) | Claim→code | **Bidirectional code⟺spec equivalence**; "verification gives no guarantee about *spec quality* — models pass with trivial specs" | Partial (Dafny) |
| S21 | **CLEVER / VERINA** (2505.13938, 2505.23135, 2025) | Claim→code | Verifiable code-gen; spec-cert + impl-cert; the **trivial-spec** failure = the claim→code analog of the hash hole | Partial (Lean) |

## 3. Recommended mechanism — a 3-tier faithfulness stack over the existing L1/L2/L3

caramel already has the right *shape* (L1 deterministic / L2 NetworkX / L3 LLM-judge). The round specifies **what runs where**, across all four surfaces:

**Tier 1 — deterministic, now, free/local** (`validator`):
- Keep `excerpt_sha256` as a **tamper/existence** check (cheap, offline).
- **Atomicity validator**: `claim` must be one declarative proposition — reject conjunctions/multiple predicates; require decontextualization (no dangling pronouns/refs) per Molecular Facts (S8); require `verifiable: true|false` (S7).
- **Test non-vacuity validator** for invariant claims: a `constrains` test must **fail on a violating mutant** (mutation check) — prevents trivially-passing assertions (the VERINA/VeriEquivBench trivial-spec lesson, S20/S21).

**Tier 2 — graph propagation, now, free/local** (`NetworkX`, JTMS-grounded, S16):
- Treat `supported_by`/`derived_from`/`implements` as **justifications**; `disputed`/`superseded`/`integrity:red` retraction deterministically marks transitive dependents **dirty** (this is a justification-based truth-maintenance system — name it that).
- `confidence(synthesis) ≤ min(parents)`; `contradicts` between two `verified` → mandatory adjudication item.

**Tier 3 — LLM-judge *proposers*, BYOK or local NLI, human-adjudicated where it gates** (S2/S3/S10/S18):
- **passage→claim entailment** (the core fix): NLI verdict `support|partial|neutral|contradict`; `support` required for `verified`, `neutral/insufficient` → `assumption` (SciFact `NEI`, S10). Runs on a small **local NLI model** → free.
- **claim→claim derivation entailment**: does the synthesis follow from the conjunction of parents? (S17)
- **claim→code honor check**: does the implementation honor the cited claim (not just link to it)? + **non-vacuity**. (S20/S21)
- **contradiction & duplicate detection**: proposers only; confirmation human-only (S18/S19, current-decisions §5).

**Calibration cross-cut (the binding caveat, S13):** `confidence` must be derived from **source-entailment strength** (+ optional conformal abstention, S14), **never** from model self-reported confidence or low token entropy — because the silent residual is exactly the *confident* wrong claim. Record `confidence_basis`.

## 4. FINDINGS-SPEC v0.2 delta table

`current (v0.1) → problem → evidence → proposed v0.2 schema/rule → engine tier → failure mode prevented`

| Current (v0.1) | Problem | Evidence | Proposed v0.2 | Tier | Prevents |
|---|---|---|---|---|---|
| `supported_by.excerpt_sha256` only | Proves quote **exists**, not that claim **follows** | S1,S2,S3,S10 | Add `entailment: {verdict: support\|partial\|neutral\|contradict, method, model, checked_at}`; **`verdict:support` required before `verified`**; keep hash as tamper check | hash schema/validator-now; entailment **LLM-judge-now (local NLI), human fallback** | Claim that doesn't follow from its cited passage (the circularity hole) |
| `claim:` = "one declarative sentence" | Not enforceably atomic or self-contained | S5,S6,S8 | Rule: one atomic proposition, **decontextualized** (no dangling refs), reject conjunctions; add `verifiable: bool` | validator-now; atomicity judge later | Multi-claim files break routing; vague claims un-checkable |
| `kind: evidence \| assumption` (binary) | No first-class "verifiable but unverified / NEI" path | S7,S10 | Entailment `neutral/insufficient` **auto-routes to `assumption`**; `assumption` requires `assumption_risk` | validator-now | Unsupported claims silently treated as evidence |
| `confidence: high\|medium\|contested` | Reads as model self-confidence; **high-conf hallucinations have low entropy** | **S13**,S12,S14 | `confidence` derived from **entailment strength** (+ optional conformal); add `confidence_basis`; **forbid model self-reported confidence** | schema-now; conformal later | Trusting a confidently-wrong claim (core silent failure) |
| `derived_from` + `confidence ≤ min(parents)` | Checks arithmetic, not that synthesis **follows** from parents | S17 | Add `derivation_entailment` judge; neutral/contradicted → flag, block `verified` | LLM-judge-later | Synthesis-level confabulation (real parents, invented conclusion) |
| `implemented_by` / gate checks edge **exists** | Edge presence ≠ code **honors** claim; trivial specs pass | **S20,S21** | Gate adds claim↔code **honor verdict** + non-vacuity; record on the edge | LLM-judge-later (formal where available) | Code that cites the right claim but implements it wrong |
| `constrains` (invariant claim_role) | Invariant test may be **vacuous** | S20,S21 | `claim_role: invariant` ⇒ generated test must pass a **mutation/non-vacuity** check (fails on a violating mutant) | validator-now + judge | Trivially-passing tests giving false numerical assurance |
| `contradicts: []` | No contested-handling / TMS grounding | S16,S18,S19 | Inline `{id, status: draft\|confirmed\|rejected, proposed_by}` (current-decisions §5); JTMS justifications so retraction dirties dependents | schema-now; detection judge-later; **confirm human-only** | Building on contested claims; stale beliefs surviving retraction |
| `status: verified` (single bar) | Conflates "passed gate" with stronger trust | current-decisions §3; S10 | Bind `verified` to a checklist: atomic + decontextualized + entailment=support + non-NEI + `confidence_basis` set; reserve optional `expert_verified` for later | validator-now | Ambiguous "verified"; over-trust |

## 5. Why this beats the field (and stays free)

Open-source agentic pipelines (Superpowers, GSD, Spec Kit, OpenSpec) have **no claim-validation layer at all** — they ground on prompts and repo context, with zero entailment checking. Adopting AIS-grade **entailment faithfulness across all four surfaces**, with JTMS-grounded propagation and a calibration rule that explicitly distrusts model self-confidence, is a rigorously-sourced layer none of them have. Every load-bearing check runs **deterministically or on a small local NLI model** → no paid dependency, consistent with constitution #8. The only human-in-the-loop is *adjudication of contested edges*, which is where the literature (S3 low recall, S18) says humans are actually needed.

## 6. Open questions / deferred to Architect or later rounds

- Exact local NLI model choice + cost/latency of per-claim entailment at 10²–10³ nodes → Stage 04.
- Conformal-prediction calibration (S14): worth the complexity for v1, or `confidence_basis` heuristic first? → measure.
- claim→code honor check without a formal verifier (S20/S21 use Dafny/Lean; caramel has neither) → LLM-judge reliability needs its own mini-eval.
- Whether `verifiable:false` claims should be storable as `convention`/`decision` rather than `assumption` → schema detail for the Architect.

## 7. Next steps (after operator review of this synthesis)

Per current-decisions §7 / plan §0, RF-* findings, paper digests, and INDEX/CONCEPTS updates are **deferred** until this synthesis is reviewed. On approval: write one RF per delta-row cluster (≈6–8 findings), digests for S1/S2/S8/S10/S13/S16/S20, and update INDEX/CONCEPTS.
