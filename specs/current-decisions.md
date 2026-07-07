# Current Decisions

_Canonical operator decisions as of 2026-07-05. If older artifacts conflict with this file, this file wins._

## 0b. 2026-07-05 Operator Decisions (gap loop, research rung, knowledge report)

Made after the SAME70 errata follow-up (`demo/mcu_errata/REPORT.md`). These authorize building;
design detail lives in `specs/knowledge-core/gap-filling.md` and `specs/knowledge-core/slice-plan-P5.md`.

1. **Gap-resolution loop: build it.** The fixpoint loop (route → emit gaps → resolve → gate →
   re-route, budget-capped) graduates from design note to implementation. The T1 arc in the errata
   experiment was one manual iteration of exactly this loop and validated its first rung.
2. **Gap resolution has two operator-visible options.** (a) **Ask the user** — the gap-spec question
   is surfaced verbatim; the answer is captured as a claim and routes forever. (b) **Autonomous
   research** — a bounded research agent finds the fact itself, restricted to serious sources.
   Both feed the same mechanical gate; resolution proposes, never certifies.
3. **Source reliability is a schema dimension.** Every source carries a reliability tier
   (vendor/standard/peer-reviewed … down to single-uncorroborated). If a fact the user cannot
   confirm is backed only by one so-so source, every solution built on it stays **visibly flagged**
   — through the packet, the gate verdict, and the knowledge report. No silent laundering of
   weakly-sourced facts into "verified".
4. **Knowledge report is a shipped deliverable.** A user-readable per-slice report — which claims
   the code rests on, quoted evidence, source + reliability, scope/validity, flagged assumptions,
   gaps and how each was resolved (which rung, who answered), overrides applied. This is the
   audit-trail pillar (§0.2) made concrete; today only machine artifacts (packets, verdict files)
   exist.
5. **Approved supporting work:** pin-mux/PIO claim extraction (removes the T6/T7 assumed-value
   asterisk), structured-layout packet rendering (T1 uptake fix), independent second-agent
   verification of findings, `scope:` retrofit of the original 28 SAME70 findings.
6. **Meta-deduction stays parked** (unchanged from 2026-07-04; propose-never-self-certify warning
   stands). Revisit after the construction corpus.
7. **GraphRAG moratorium (2026-07-05, cost).** No further GraphRAG runs unless ABSOLUTELY
   necessary. The v2 cold index consumed ~93 min of continuous flash-tier extraction (~1,400+
   LLM calls over 2 documents) and this cost recurs on every re-index/config change — structurally
   incompatible with pillar #2 (cost-democratization). The completed `output-v2/` index may be
   *queried* (cheap) to finish the pre-registered GRAG-v2 re-screen; it is never rebuilt without
   an explicit operator go. Future qualification screens replace the GraphRAG baseline arm with a
   **PageIndex-class structure-aware retrieval baseline** (see #8) — stronger, ~zero index cost,
   and now arguably the "standard tooling" the gate requires.
8. **PageIndex (VectifyAI) is a baseline and a positioning fact, not a core competitor.**
   MIT-licensed, 33.8k stars: vectorless, TOC-tree + LLM-reasoning retrieval for professional
   long documents (claims 98.7% FinanceBench via Mafin 2.5). It overlaps our structure-aware
   *retrieval* story but has NO verified atomic claims, no cite-or-flag gate, no
   contradiction/override/scope semantics, no audit trail — i.e. it retrieves, it does not
   verify. Action: add as a benchmark arm in the next qualification screen. **Open question
   (operator, undecided):** whether Caramel goes open source given that similar-adjacent
   projects publish openly — revisit after the PageIndex benchmark result exists; the
   closed-source decision (§0.1) stands until explicitly revised.

## 0. 2026-07-04 Operator Overrides

These four decisions supersede anything below or in older artifacts that conflicts:

1. **Closed source for now.** Constitution non-negotiable #8 (free for every user, Apache-2.0,
   OSS) is **suspended**. Caramel is built closed/private, startup-first. Open-sourcing later
   remains possible; the reverse is not. The abstracted BYOK/LLM-backend design stays as
   engineering practice — it is no longer an open-source commitment.
2. **Audit trails are first-class product.** The "audit is a byproduct" stance (the ship-time
   demotion in non-negotiable #5 and the "no audit-driven design" non-goal) is revised.
   Reviewable audit trails — which claim, clause, source, or assumption backed each decision —
   are a core value pillar alongside correctness.
3. **Real-world first, science later.** Watertight discriminator experiments (A/B/C arms,
   equal-source protocols, exact answer-key benchmark harnesses) are retired as the *gating*
   activity — designing airtight experiments consumed more time than they returned. Priority is
   making real projects work end-to-end and judging by results; scientific benchmarking returns
   later as validation, never as a precondition to build.
4. **Ship mode.** Documentation freeze except where docs change as a side effect of shipped
   work. No new meta-docs (indexes, maps, cascades) until a real-world demo works end-to-end.

**Open question (operator):** whether the construction-invoice framing becomes the primary
product identity or stays one wedge. Deferred until the operator has re-read the core design.

## 0.5. 2026-07-07 Operator Decisions (Fable session, post D2–D9 arc)

1. **Open-core split (resolves §0b.8's open question).** The Jacquard v1 pipeline shell
   (separate repo, already Apache-2.0) stays/goes open — adoption + credibility channel.
   Caramel — knowledge core, verification, apply-pass/validator machinery, and every
   per-domain verified corpus — stays closed as the moat. Rationale: the D2–D9 arc showed the
   durable asset is the verified corpus + audit machinery, not the retrieval algorithm.
   §0.1 (closed source for Caramel) stands unchanged.
2. **External benchmarks: skip (tracker D3 closed).** No FinanceBench-style symmetric runs; no
   new counted benchmark screens without explicit operator authorization. The D2–D9 arc is the
   benchmark record (REPORT §2.8–§2.11: near-tie in correctness vs strongest tested baseline;
   durable edge = determinism + 7.1× delivery cost + mechanical audit trail). Real-world pilots
   are the eval from here.
3. **Pilot acquisition, two tracks in parallel (tracker §F):** ACC/IFC compliance pilot via the
   operator's TUM network (primary), embedded/Mittelstand case-study outreach (parallel, cheap).
   Pharma explicitly later. Pilot framing (independent-with-partner vs thesis/IDP) stays open
   until after the first chair conversation; TUM IP implications must be in the one-pager.
4. **v-next architecture is demand-driven (tracker §G):** meta-findings relation layer
   (corpus-grounded only), compile-targets frame (batch / edit-time guards / gates /
   regulation-change impact), and the minimal Jacquard splice (stages 01/06/07/07a/08 + backstop
   rung) start only when a pilot pulls them. No ontology design up front; no general incremental
   evaluation engine pre-revenue.

## 1. Graphify

Graphify is still part of the strategy. The current decision is **adopt, do not rebuild**:

- Core routing remains files + YAML frontmatter + an in-memory graph/traversal layer.
- Graphify is the preferred substrate for graph extraction/visualization and richer cross-artifact graph work when that work is needed.
- No graph database, vector database, RDF store, or server is introduced in the core.
- `graph/graph.json` is an implementation artifact Graphify may emit, not a mandatory database layer or product dependency.

## 2. Practical Contract Benchmarking

The old manual Phase-0 ablation is retired as an active priority. The operator's current customer
traction path is practical contract and invoice-checking work, starting with construction industry
invoice review. SciCode remains useful later as a public technical benchmark, but it is no longer the
next proof target.

Current direction:

- Build practical benchmarks from real or realistically redacted construction contracts, invoices,
  amendments, payment applications, schedules of values, and change orders.
- Compare vanilla agents, prose/RAG-style baselines, Caramel routed packets, and Caramel route + gate
  on the same invoice-checking tasks.
- Measure correctness, false accepts, false flags, cited clause quality, audit clarity, setup time,
  stale-term suppression, and whether unsupported assumptions are exposed.
- Use the benchmark as customer-traction evidence and product steering.
- Treat SciCode as deferred supporting evidence, not the active benchmark path.

Tooling order:

- Do **not** globally install or adopt eval/observability tools before the invoice benchmark harness exists.
- First build a Caramel-native, deterministic invoice benchmark runner with explicit human answer keys,
  exact expected verdicts, required citations, false-accept/false-flag metrics, stale-clause checks,
  unsupported-assumption checks, setup time, token/cost metadata, and reproducible run outputs.
- Add Phoenix only after there are actual vanilla/prose/Caramel agent runs worth tracing. Phoenix is
  for debugging and demo-quality trace review, not for deciding correctness.
- Add DeepEval after the exact scorer exists, as CI/regression/reporting wrapper around Caramel's
  business answer-key benchmark, not as the source of truth.
- Keep Patronus Lynx optional and later. It may provide an advisory faithfulness signal, but it does
  not replace human answer keys, deterministic contract-rule checks, or cite-or-flag gates.

The atomic-vs-prose question remains important, but the next serious version should be answered on
messy private business documents where the decisive facts live in contracts and amendments, not on a
hand-run science toy problem.

## 3. FINDINGS-SPEC Status

`input/FINDINGS-SPEC.md` remains the baseline schema document, but it is **v0.1 under revision**, not a final implementation contract. The knowledge-validation research round should produce a v0.2 delta rather than assuming v0.1 is settled.

Keep the term `verified` for now and define it narrowly: a verified finding is one that has passed the project's current evidence/faithfulness gate and is eligible for cite-or-flag routing. It does **not** mean expert-certified truth, uncontestedness, or correctness against the world. The v0.2 research may recommend stronger subfields or labels, but do not rename the current status vocabulary before that evidence returns.

## 4. Knowledge-Code Edges

FINDINGS-SPEC v0.2 should make edge directionality explicit rather than collapsing everything into a single frontmatter field:

- `implemented_by`: finding -> artifact/code reference; used in finding frontmatter to record where a claim is implemented.
- `implements`: artifact/code reference -> finding; the reverse relation used by code annotations, gates, or graph views.
- `constrains`: finding -> artifact/test/spec reference; especially for invariant/constraint claims that ground tests.
- `derived_from`, `contradicts`, and `supersedes`: finding -> finding.
- `supported_by`: finding -> source.

The v0.1 schema may keep its current fields until the Architect formalizes v0.2, but research and architecture should treat these as explicit bidirectional/typed semantics.

## 5. Contradictions

Use inline contradiction edges in finding frontmatter for v0.2:

```yaml
contradicts:
  - id: F-XXX
    status: draft      # draft | confirmed | rejected
    proposed_by: agent-or-human
```

Automated contradiction detection remains deferred. The schema can record human-authored or machine-proposed contradiction edges now, but confirmation remains human-adjudicated.

## 6. Numerical Residual

Numerical/well-posedness failures are in scope through **invariant/constraint findings -> domain-specific tests**, not through a separate generic numerical-validation engine. External numerical validators remain optional complements where useful, but the core mechanism is still verified claims routed into code/test generation.

## 7. Knowledge-Validation Research

The deep research round in `specs/research/research-plan-knowledge-validation.md` is still needed and is not invalidated by the benchmark decision.

Reason: the central unresolved technical issue is still claim validation. Excerpt hashes prove a cited passage exists; they do not prove the claim follows from that passage. The research plan should continue and should produce the recommended validation mechanism for FINDINGS-SPEC and the Architect.

Research-agent scope for the first run: produce `specs/research/verification-mechanism.md` and a source/delta table first. Do **not** spray full RF findings, paper digests, INDEX updates, or CONCEPTS updates until that synthesis has been reviewed.

## 8. Build Priority

Proceed with:

1. FINDINGS-SPEC hardening.
2. Validation/routing/gate core.
3. Native construction invoice-checking benchmark runner/scorer with human answer keys.
4. Contract/invoice finding authoring, route packets, gate verdicts, and audit reports.
5. Optional benchmark tooling only after need is concrete: Phoenix for traces, DeepEval for
   regression/reporting, Lynx for advisory faithfulness.
6. Graphify-compatible graph artifacts where useful for review.
7. SciCode benchmark integration later, if it helps technical credibility.

Defer:

- comprehension UI,
- Mode B warm loop,
- automated contradiction-detection agents,
- Kosmos-style concurrent research,
- RDF/nanopublication export,
- audit product positioning.

## 9. S05 Source-Evidence Convention & Difficult-Source Scope (2026-06-13)

Operator decisions fixing the `excerpt_sha256` local-recompute floor (slice S05) and the home of
the difficult-source / human-check metadata.

**Source files (canonical long-term model):**
- Sources are git-versioned markdown files at `knowledge/sources/S-<id>.md` (sibling to
  `knowledge/findings/`). A `supported_by[].id` of `S-001` resolves to `knowledge/sources/S-001.md`.
- A `supported_by[].locator` is a **bare passage id** (v1 — no `§3.2` section parser). It resolves
  to a named passage block in the source body:
  ```md
  <!-- passage: p1 -->
  exact excerpt text
  <!-- /passage -->
  ```
- `excerpt_sha256` = hex `sha256` of the **normalized** passage text: text between the delimiters,
  outer whitespace stripped, line endings → LF, UTF-8, **internal whitespace preserved**.
- **No network** during validation. Missing source file or passage block → `missing_local_evidence`;
  hash present but not matching → `excerpt_hash_mismatch`.
- Do NOT use inline excerpt-in-finding as canonical (duplicates evidence, weakens shared source
  lifecycle). Do NOT use arbitrary extract paths in v1 (path-traversal/security cost).

**Difficult-source / human-check metadata — folded into S05 as declarative frontmatter + warnings:**
- S05 adds to the `Source` schema: `source_format` (required for E-01.4's HTML/arXiv-required vs
  paywalled-PDF-optional split), and optional `extraction_confidence`, `locator_ambiguity`,
  `human_checked`, `human_check_reason`.
- S05 **surfaces `review_required` warnings** when the declared metadata says extraction is
  low-confidence / unknown, locator is ambiguous, or the format is difficult (excel/ocr/diagram)
  **and** the source is not `human_checked`. These are warnings, not hard errors.
- S05 does **NOT** implement Excel/PDF/table/OCR/diagram parsing. It is a validator slice reading
  declarative metadata, not a document-ingestion/parser slice. Hard document parsing remains a
  separate ingestion feature / human-review workflow.

## 10. FINDINGS-SPEC v0.3 — `override` claim_role vs edge semantics (RATIFIED 2026-07-06)

_Drafted 2026-07-05 from the B-post B2 migration of the mcu_errata corpus (the motivating case).
**Ratified by operator 2026-07-06 (Fable session):** no `override` claim_role; `supersedes_source`
promoted to a first-class rendered edge (dedicated slice: schema + report rendering + tests —
candidate P5-S10, pairs with B-src source provisioning). The core `ClaimRole` enum is unchanged._

**Question.** The pre-core errata corpus used a `claim_role: override` (9 findings) that is not in
the core enum `{generative, invariant, constraint, procedure}`. Does the core need an `override`
role, or is "override" fully expressible as edge + scope semantics?

**Recommendation: do NOT add `override` as a claim_role.** B2 migrated all 9 overrides with no loss
of the *role* signal:
- **Every override carried an underlying declarative role.** 6 were register-state/limitation facts
  (→ `constraint`); 3 were imperative "use X not Y" directives (→ `generative`). "Override" was an
  orthogonal annotation *on top of* a normal claim role, not a role itself.
- **Applicability was already `scope`.** Each override's "on affected/rev-A silicon" is
  `scope.silicon_revisions`; scope-aware routing (P5-S02) already quarantines a finding whose scope
  excludes the task. No role was needed to express "this applies only under the erratum."
- **No `supersedes` finding→finding edge was needed (0/9).** The datasheet fact an override
  displaces either is not a separate finding, or is a sibling finding scoped to a different silicon
  revision and **coexists** (e.g. F-033/034 rev-A vs F-029/030 rev-B). Override was not a
  replacement event between two findings; `supersedes` (a replacement event, §4) does not fit.

**What pure-edge treatment could NOT express in core v0.3 — the one real gap.** Two of the nine
(F-033/034) carry a `supersedes_source:` block (finding → **source**, with locator + note) recording
"this errata supersedes the datasheet passage at p1462/p1468." The core `Finding` model has no such
field, so it **silently ignores** it — the relationship loads but is invisible to `route`, the gate,
and `caramel report`. The existing `supersedes` edge is finding→finding only (§4). So the audit
trail cannot today show "this claim overrides the vendor datasheet," which is exactly the kind of
provenance the audit-trail pillar (§0.2) promises.

**Proposed v0.3 delta (for the Architect, on ratification):**
1. Keep `override` **out** of `ClaimRole`. Migrate override findings to `constraint`/`generative` +
   `scope` (as B2 did) — this is the standing convention.
2. **Add a first-class `supersedes_source` edge** to the Finding schema: `list[{id, locator, note}]`
   (finding → source), mirroring `supported_by`'s shape. This captures the errata-overrides-datasheet
   provenance that the role was really carrying, makes it consumable by `caramel report` (surface an
   "overrides source" block), and removes the silent-ignore footgun (once modelled, a typo'd edge
   errors instead of vanishing). This is a dedicated slice (schema + report rendering + tests), not
   part of B2.
3. Do **not** overload `contradiction_scan` for override rationale. B2 found the free-text
   `contradiction_scan` tags were misused as override labels; the enum is for finding-vs-finding scan
   state and must stay `{none_found, draft, confirmed}`.

**Net:** override = (underlying role) + (`scope` applicability) + (a `supersedes_source` edge, once
added). No new claim_role. The only schema addition warranted is the finding→source supersession
edge; everything else the override role encoded is already expressible.
