# GPT Analysis Report

> 🗄 **ARCHIVED (2026-06-16).** Critique pass; its main finding (several doc generations live at once) is resolved by [current-decisions.md](../specs/current-decisions.md) and [KNOWLEDGE-MAP](../KNOWLEDGE-MAP.md). Kept for history.

_Date: 2026-06-13_
_Author: GPT critical-review pass_
_Scope: Local repository artifacts plus a light external spot-check of the most load-bearing source claims._

## Executive verdict

Caramel/Jacquard v2 has a real strategic spine: do not compete on generic orchestration, build the small verified-knowledge layer that routes claim-level domain truth into code generation and forces cite-or-flag. The strongest part of the project is the repeated narrowing of scope: PaperQA2/SciCode/FutureHouse/nanopub/GROUNDING.md are mostly integrate-or-borrow, while caramel builds FINDINGS-SPEC, validation, per-slice routing, and the code gate.

The main risk is not that the idea is bad. The main risk is that the docs currently contain several generations of decisions at once. A future Claude coder could follow the wrong fossil: Phase 0 as no-build manual benchmark, Phase 0 as deferred benchmark, Phase 0 as cheap SciCode pre-Phase-1 gate, or thin-core-then-gate. The canonical direction appears to be thin-core-then-gate, but the specification files are not yet synchronized.

My recommendation: proceed only with the thin core needed to run the ablation: FINDINGS-SPEC v0.2, validator, route CLI/library, cite-or-flag gate skeleton, and benchmark harness glue. Do not build the broader research engine, Mode B, UI, or stage framework until the ablation protocol and schema are cleaned up.

## Evidence base ingested

Local files read included: `CLAUDE.md`, `README.md`, `specs/constitution.md`, `specs/intake-brief.md`, `specs/intake-qa.md`, `specs/research/research-summary.md`, `specs/research/research-critique.md`, `specs/research/research-round-R1.md`, `specs/research/research-round-R2.md`, `specs/research/build-vs-integrate.md`, `specs/research/domain.md`, `specs/research/hallucination-traps.md`, `specs/research/research-plan-knowledge-validation.md`, `specs/knowledge-core/concept.md`, `specs/knowledge-core/concept-adjudication.md`, `specs/knowledge-core/conception-decisions.md`, `specs/knowledge-core/concept-from-research.md`, `specs/knowledge-core/concept-from-intent.md`, `input/FINDINGS-SPEC.md`, `input/caramel.md`, `input/research-findings/INDEX.md`, and `input/research-findings/CONCEPTS.md`.

External spot-checks found corroborating primary/near-primary pages for SciCode, PaperQA2, GROUNDING.md, Judge Agent, and Kosmos. I did not perform a full citation audit.

## What Claude/research got right

1. The 2026 reframing is correct and important: the pitch should not be "LLMs cannot do hard-domain code." It should be "frontier models are good enough to be trusted and still silently wrong on a dangerous residual." That is a much stronger and more honest frame.

2. The moat was correctly narrowed. Individual mechanisms are not unique: cite-or-flag, atomic provenance, field grounding docs, and per-claim traceability all have prior art. The credible claim is the bundle enforced per-slice at build time.

3. Build-vs-integrate is directionally excellent. Self-host PaperQA2 for research machinery, reuse SciCode for measurement, borrow nanopublication/GROUNDING.md/Kosmos concepts, and build only the verified-knowledge core. That is the right engineering instinct.

4. The concept-stage triangulation is substantially better than the early research stage. It surfaces the atomic-vs-prose uncertainty, the cost-democratization evidentiary gap, the semantic/numerical split, and the need for a strong prose arm. This is the kind of adversarial thinking the project needs.

5. The new knowledge-validation research plan is exactly the right next research thread. Excerpt hashes prove a quoted passage exists; they do not prove the claim follows from the passage. The plan correctly identifies entailment/attribution, atomicity, calibration, and belief revision as the real core science.

## Critical issues

### 1. Canonical decision drift across files

There are multiple live histories of Phase 0 and the build gate:

- `input/caramel.md`: Phase 0 gates everything and no product code is built first.
- `specs/intake-qa.md`: Phase 0 was dropped as a hard gate and deferred.
- `specs/research/research-round-R2.md`: still records the operator choosing to keep Phase 0 dropped.
- `specs/constitution.md`: reinstates Phase 0 as a cheap SciCode-native pre-Phase-1 step.
- `specs/knowledge-core/concept.md` and `conception-decisions.md`: resolve this as thin-core-then-gate.
- `input/research-findings/INDEX.md` still has open/deferred language in places that conflicts with the concept layer.

This is dangerous because the project is explicitly file-state-driven. A downstream agent with a narrow read list can easily ingest a stale decision and do the wrong thing.

Recommendation: create a short canonical `specs/current-decisions.md` or update the existing docs so every read-list points to the same current truth: thin core first, then ablation gates the rest.

### 2. The ablation is still underspecified

The decision "SciCode supplies arms (a) and (b)" is not enough. Published SciCode results are historical results, not necessarily a runnable same-day comparison across the exact model, prompt, task subset, timeout, and scoring policy caramel needs.

Open protocol questions:

- What exact SciCode tasks/subtasks form the semantic-failure subset?
- Are arms (a), (b), and (c) rerun under the same current model, budget, prompt envelope, and retry policy?
- How is arm (c) produced if the full research engine is gated behind the result?
- What is the minimum apparatus allowed before the gate: schema/validator/routing only, or PaperQA2 adapter too?
- What effect size counts as positive, not just non-negative?
- How are failures classified as semantic vs numerical vs ordinary implementation bugs?
- How is leakage prevented when arm (c) is distilled from the same background used by arm (b)?

Recommendation: write `specs/phase-0-ablation-protocol.md` before implementation. It should define task set, models, prompts, budgets, scoring, statistical threshold, failure taxonomy, and kill/redirect rule.

### 3. FINDINGS-SPEC is behind the concept

`input/FINDINGS-SPEC.md` is the most important artifact, but it lags the latest decisions:

- It says Graphify plus a typing pass compile to `graph/graph.json`, while current constitution says graph artifacts are deferred.
- It documents Level-2 and Level-3 behavior prescriptively, while current design defers most of that machinery.
- It lacks the concept-stage `invariant/constraint` claim kind needed to turn domain constraints into tests.
- It does not encode the latest inline draft `contradicts` shape: `{id, status: draft|confirmed|rejected, proposed_by}`.
- It mixes `implements`, `implemented_by`, `constrains`, and `depends_on` language in ways that will be awkward to validate mechanically.
- `confidence: contested` is not really confidence; contestedness should be a status/facet, not a confidence level.
- It has no namespace/tag solution for build-time vs product findings, despite intake choosing a single schema with a namespace/tag.

Recommendation: produce `FINDINGS-SPEC v0.2` before code. Treat v0.1 as obsolete draft input, not implementation contract.

### 4. "Verified" semantics are too strong for the current mechanism

The corpus correctly identifies the circularity hole: excerpt hash + locator is attribution infrastructure, not verification. It says "this passage existed here," not "this claim follows," not "this claim is true," and not "this claim is non-contested."

The current status vocabulary risks overclaiming. An automated LLM judge plus excerpt hash should probably yield `source-attributed` or `machine-verified`, not plain `verified`, unless the project very explicitly defines verified as "not sourceless invention."

Recommendation: use tiered statuses before implementation:

- `draft`
- `source-attributed`
- `machine-checked`
- `expert-verified` optional
- `disputed`
- `superseded` / `retracted`

If the project keeps `verified`, define it narrowly and visibly.

### 5. Cost-democratization is a hypothesis, not a pillar yet

The free/OSS/BYOK/local requirement is a valid product constraint. The stronger claim, that cheap/local models plus the knowledge layer reach frontier-grade domain correctness, is unproven. The concept docs do flag this, but the constitution and CLAUDE.md present it as a value pillar.

Recommendation: keep "free for every user" as a non-negotiable. Treat "cheap model reaches frontier-grade correctness" as an explicit Phase-0 measurement target, not a settled claim. The model-tier axis should include both coding and knowledge-extraction quality, because local models may fail during distillation, not only during code generation.

### 6. Evidence integrity still needs one more audit

Light external spot-check:

- Confirmed: SciCode exists at arXiv:2407.13168; the abstract supports 80 problems, 338 subproblems, optional background, and Claude 3.5 Sonnet 4.6% in the realistic setting.
- Confirmed: PaperQA2 arXiv:2409.13740 supports the high-level PaperQA2 and ContraCrow claims, including 2.34 +/- 1.99 contradictions/paper and 70% expert validation.
- Confirmed: GROUNDING.md arXiv:2604.21744 exists and supports hard constraints/convention parameters for epistemic grounding in agentic coding.
- Confirmed: Judge Agent arXiv:2603.25780 exists and supports 42% to 1.5% silent-failure reduction across 134 cases / 12 domains.
- Confirmed: Kosmos arXiv:2511.02824 exists and supports the structured world model, 200 rollouts, 1,500 papers, 42,000 LOC/run, and 79.4% statement accuracy.
- Not confirmed in quick search: `PKGPT`, DOI `10.3390/pharmaceutics18040501`, and the tobramycin V2 = 149 L claim. This does not kill the project because Judge Agent and SciCode carry the broader silent-failure evidence, but PKGPT should not remain a flagship example until independently re-verified.
- Not confirmed in this pass: the claimed 2026 SciCode leaderboard values and PaperQA3/Edison details. They may be real, but they need a dedicated citation pass before being used as headline numbers.

Recommendation: run a targeted source audit and mark every unconfirmed headline claim as `unverified` in the relevant research finding.

### 7. The phrase "free" can mislead

The latest docs correctly say software is free and inference is BYOK/local. But some passages still imply end-to-end free operation. Self-hosted PaperQA2 on a strong cloud model still costs tokens; local inference may be slower or lower quality.

Recommendation: use three terms consistently:

- `free software`: no license/subscription fee
- `BYOK cloud`: user pays their own inference provider
- `local zero-marginal-cost`: Ollama/llama.cpp path, quality measured separately

Avoid saying the full pipeline is free unless the local path passes the quality gate.

### 8. The routing implementation is probably not "tens of lines" once robust

Dependency closure over YAML frontmatter may be conceptually simple, but a production validator/router needs schema validation, ID resolution, status gating, cycle detection, dirty propagation, source integrity propagation, namespace handling, deterministic error messages, and tests. Still small, but not trivial.

Recommendation: call it a small library with deterministic validators, not a tiny script. That keeps expectations healthy without scope-bloating.

### 9. The cite-or-flag gate can be gamed

A coder can cite a vaguely relevant finding and still implement the wrong variant. The project recognizes per-hop faithfulness, but the code-hop is less developed than passage-to-claim.

Recommendation: the gate should require:

- domain-critical units declare `implemented_by` or `assumption`
- cited claims include a relation type: `implements`, `constrains`, `tests`, `assumes`
- invariant/constraint claims generate or require domain-specific tests where possible
- reviewers check semantic fit, not just citation presence
- assumptions carry risk and escalation class

### 10. Security is deferred too far for a skill-pack strategy

The research notes skill ecosystem risks and malicious skills. If caramel plans to distribute as Claude Code/Superpowers-compatible skills, prompt injection, malicious skill metadata, untrusted project files, and source-document attacks are not late ecosystem concerns; they affect the core research/coding loop.

Recommendation: Stage 04 should include a minimal threat model for skills, source ingestion, and generated tool calls. It does not need a full security product, but it needs guardrails before plugin/skill packaging.

## Strategic recommendations

1. Freeze canonical truth before coding.

Write or update a single file that says: current gate = thin-core-then-ablation; broader pipeline waits; interface waits; contradiction detection engine waits; local model is required but measured; PaperQA2 is integrated after the ablation apparatus is defined.

2. Promote `research-plan-knowledge-validation.md` from optional research to prerequisite.

The plan names the real scientific gap. The project should not finalize FINDINGS-SPEC status semantics until this research returns with an entailment/attribution recommendation.

3. Update FINDINGS-SPEC to v0.2.

This is the next central artifact. It should include invariant/constraint claims, draft contradiction edges, namespace/tagging, tiered verification, exact field names, and which Level-2/Level-3 behaviors are schema-now vs engine-later.

4. Specify the ablation like a benchmark paper.

The ablation is now load-bearing. Treat it as a scientific protocol, not a milestone note.

5. Keep the moat language humble.

Best wording: "first to bundle atomic, source-attributed, status-lifecycled claims with per-slice routing and a mechanical cite-or-flag gate for build-time code grounding." Avoid "nobody else has verified claims" or "cannot retrofit."

6. Do not let the UI, Mode B, Kosmos-style concurrency, RDF export, or audit product back into the core.

Those are all plausible later products. None should consume effort before the core measurement.

## Suggested immediate next files

1. `specs/current-decisions.md`
2. `specs/phase-0-ablation-protocol.md`
3. `input/FINDINGS-SPEC-v0.2.md` or an update to `input/FINDINGS-SPEC.md`
4. `specs/research/verification-mechanism.md`
5. `specs/research/citation-audit.md`

## Go / no-go call

Go for thin core only.

No-go for full pipeline implementation until:

- stale Phase-0 decisions are reconciled,
- the ablation protocol is explicit,
- FINDINGS-SPEC is updated,
- verification semantics are hardened beyond excerpt hashes,
- PKGPT and other unconfirmed headline claims are either verified or demoted.

The project is worth continuing, but the next move should be consolidation, not acceleration.

## External sources spot-checked

- SciCode, arXiv:2407.13168: https://arxiv.org/abs/2407.13168
- PaperQA2, arXiv:2409.13740: https://arxiv.org/abs/2409.13740
- GROUNDING.md / epistemic grounding, arXiv:2604.21744: https://arxiv.org/abs/2604.21744
- Judge Agent, arXiv:2603.25780: https://arxiv.org/abs/2603.25780
- Kosmos, arXiv:2511.02824: https://arxiv.org/abs/2511.02824
