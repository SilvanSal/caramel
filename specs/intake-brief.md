# Intake Brief
_Intake pass: 2026-06-12_

## Problem statement

Jacquard builds "hard domain software — software in domains the model only half-knows (clinical scoring, signal processing, financial regulation, scientific computing), where a confidently wrong threshold, equation variant, or constraint produces code that compiles, passes shallow tests, and is silently incorrect." The single mechanism behind everything is "a knowledge layer of atomic, verified domain claims that acts as a context compiler" — at the moment any slice of code is generated, the coder receives "exactly the verified claims that slice depends on — not an 80-page research dump, not a prompt-based read-list it might ignore — and must either cite a claim or surface a visible assumption." The v2 design ("caramel") takes a "core-first" approach gated entirely behind a Phase 0 ablation experiment in which three arms (vanilla Claude Code, prose-dump research, hand-curated atomic findings) are run manually on 3–5 hard-domain build tasks; "build nothing past this until it returns." Every pipeline leader surveyed (Superpowers, GSD, Spec Kit, OpenSpec, BMAD) "treat the knowledge their agents build from as out of scope" — none can answer "is the domain claim this code rests on true, contested, or invented?" — and that "unanswered question is Jacquard's seam."

## Stated constraints

- **Phase 0 gates everything:** No product code committed until the ablation experiment returns a positive result; the result must be recorded in `specs/` first. (caramel.md §6, constitution.md non-negotiable #6)
- **State lives in files, never in context:** Markdown on disk, git-versioned; any context window can be cleared with zero loss. (caramel.md §5, constitution.md non-negotiable #1)
- **No database:** No graph DB, no vector DB, no server in the core — files + git + dependency-closure over frontmatter only. (constitution.md tech-stack locks)
- **LLM provider locked to Claude (Agent SDK):** Specific SDK/version deferred to Stage 02. (constitution.md tech-stack locks)
- **Deployment target:** Local CLI / developer machine. No server in the core. (constitution.md integration context)
- **License:** Apache-2.0; all added dependencies must be license-compatible. (constitution.md compliance)
- **Ontology hard caps:** 6 node types, 6 edge types, 5 provenance kinds — no OWL/RDF/SHACL. (FINDINGS-SPEC.md, caramel.md §2)
- **Gates are mechanical:** A stage advances only because a validator passed (tests green, schema valid, citations complete, reviewer verdict present), not because a prompt said so. (constitution.md non-negotiable #3)
- **No long-lived orchestrator:** Fresh thin coordinator per phase; coordinators route and never edit files. (constitution.md non-negotiable #4)
- **Cite-or-flag invariant:** Every domain-critical code unit must link to a finding (`implemented_by`) or a flagged `assumption`. (constitution.md non-negotiable #2)
- **No improvised mid-build blocking prompts:** Interaction only at declared checkpoints and phase boundaries. (caramel.md §4, §5)
- **Language/runtime/framework:** TBD — deferred to Stage 02. (constitution.md tech-stack locks)
- **Graphify** is named as the substrate to adopt (not rebuild) if the graph engine (Appendix A) is ever unlocked — MIT license, NetworkX + Tree-sitter. (caramel.md Appendix A, constitution.md tech-stack locks)
- **FINDINGS-SPEC v0.1** is the contract between markdown and the knowledge graph; the schema is already drafted. (FINDINGS-SPEC.md)
- **Build-time payoff test:** Every feature must make the next slice of domain code more correct, or cheaper for a human to verify, at build time; ship-time-only payoffs are byproducts. (constitution.md non-negotiable #5, caramel.md §1)
- **Sub-agent nesting cap:** Depth ≤ 1; no stage-agent → spawn → spawn chains. (constitution.md pipeline invariant #3)
- **Composable outward:** The knowledge layer and research stage must work standalone as skills inside Superpowers / Spec Kit / vanilla Claude Code. (caramel.md §5, constitution.md integration context)

## Implied user types

- **Domain-expert developer / pipeline operator** — A developer (comfortable with git, terminals, code review, technical vocabulary) who also authored Jacquard v1 and the v2 design blueprint; drives the pipeline interactively at Stages 01 and 03; may operate tooling directly. — [stated] (constitution.md human profile)
- **Hard-domain software team** — Teams building correctness-critical software in regulated domains (medical, compliance, scientific computing); the "beachhead" adopter willing to try an unproven tool because the pain of silent domain hallucination is sharpest for them and the audit byproducts satisfy them for free. — [stated] (caramel.md §12)
- **Knowledge curator / researcher** — A user who lives primarily in the curation loop: ingesting papers, adjudicating contradictions, approving gate decisions, running Mode B warm-loop sessions from a phone or desktop. Distinct from the developer in that their primary surface is the comprehension interface, not the CLI. — [inferred] (caramel.md §7, §8)
- **Domain expert (non-coder)** — A subject-matter expert who can author or verify findings (hand-curating atomic claims for Phase 0 arm (c)) but may not write code; the "grounded inquiry" ("ask" affordance on any node) in Part II is likely designed for this persona. — [inferred] (caramel.md §7)

## Referenced prior art

- **Superpowers (obra / Jesse Vincent)** — Category leader in methodology enforcement for Claude Code (~147k stars); skills auto-trigger as mandatory workflows; proven delivery mechanism for stages; named host ecosystem for caramel's research/knowledge skill pack. Its failure modes (over-engineering, improvised blocking Q&A) directly shaped caramel's declared-checkpoint rule. (landscape-report.md)
- **GSD (Get Shit Done)** — ~51k stars; best-engineered answer to context rot; source of caramel's core pipeline mechanics: state-in-files, per-phase fresh coordinators, atomic commits, goal-backward review, framework-tests-itself. (landscape-report.md)
- **GitHub Spec Kit** — ~90k stars, vendor-backed; spec-first and eval-first framing; the "constitution" idea echoes in FINDINGS-SPEC; named integration target ("Jacquard findings → Spec Kit constitution"). (landscape-report.md)
- **OpenSpec** — ~52k stars; its `changes/`-proposal state machine is the direct model for caramel's Mode B warm-loop change management and the UI "writes to knowledge and decisions, never code" rule. (landscape-report.md)
- **BMAD-METHOD** — ~47k stars; cautionary tale for ceremony overhead; validated the multi-role agent team instinct of original Jacquard. (landscape-report.md)
- **Tessl** — Commercial skill/spec registry with published before/after benchmarks; norm-setter for evidence-as-adoption-currency; named as a possible future channel for domain finding-packs (Appendix F). (landscape-report.md)
- **FutureHouse / PaperQA2** — Research-excellence reference for agentic literature retrieval; named delegation target for life-science/chemistry paper discovery; source of the nine-point research excellence bar. Also mentioned as optional upstream API in integration context. (caramel.md §3, §10, landscape-report.md)
- **ContraCrow** — Contradiction-detection pattern from FutureHouse; directly adopted as the FINDINGS-SPEC Level-3 semantic inference model for contradiction detection across findings. (caramel.md §3, FINDINGS-SPEC.md)
- **Graphify** — MIT-licensed markdown/code → NetworkX knowledge-graph (Tree-sitter ASTs + LLM concept extraction); deferred to Appendix A; named as the substrate to adopt (never rebuild) if global graph views are unlocked. (caramel.md Appendix A, landscape-report.md)
- **Jacquard v1** — The operator's own prior pipeline (https://github.com/SilvanSal/jacquard); caramel is v2, core-first redesign; operator authored it. (caramel.md §1, constitution.md human profile)
- **Perplexity Deep Research** — Named alongside FutureHouse as the state-of-the-art agentic RAG loop from which the nine-point research excellence bar is distilled. (caramel.md §3)

## Identified conflicts

- **FINDINGS-SPEC.md header vs. caramel.md non-goals:** The FINDINGS-SPEC.md header states "Graphify + Jacquard's typing pass compile it into `graph/graph.json`" as if this is the current build path, whereas caramel.md Appendix A and constitution.md explicitly defer the graph engine and `graph.json` ("deferred, not a core lock"). The spec document reads as if Graphify integration is active; the blueprint treats it as contingent.
- **FINDINGS-SPEC.md Level-2 propagation rules vs. Appendix B deferral:** FINDINGS-SPEC.md documents Level-2 propagation rules (NetworkX traversals) as part of the spec, while caramel.md Appendix B defers the "Level-2 propagation rule engine" until projects grow large enough that manual dirty-tracking breaks down. It is unclear whether Level-2 rules are part of the Phase 1 core build or deferred.
- **FINDINGS-SPEC.md Level-3 LLM judge agents vs. Appendix B deferral:** Similarly, FINDINGS-SPEC.md documents Level-3 semantic inference (contradiction detection, faithfulness checks) as part of the spec, while Appendix B defers "Level-3 LLM judges." The spec document describes them prescriptively; the blueprint gates them behind an unlock condition.
- **caramel.md §4 in-phase checkpoints:** The blueprint states "exactly which phases get in-phase checkpoints, and how they're declared and surfaced, is deferred — it needs its own design pass," yet the pipeline invariants and non-negotiables treat declared interaction as a hard constraint. The mechanism is mandated but undesigned.

## Unstated assumptions

- **Phase 0 arms are self-comparable:** The experiment assumes that 3–5 hard-domain build tasks can be chosen such that all three arms (vanilla, prose-dump, hand-curated findings) are meaningfully comparable — i.e., that correctness of generated code can be scored in a consistent, low-ambiguity way across arms. No scoring rubric, judge, or adjudicator for the metric is described.
- **"Hand-curated atomic findings" are achievable at Phase 0 scope:** The blueprint assumes that arm (c) findings can be authored by a human (the operator) faking the context compiler's output at quality sufficient to be a fair test — without having built the research engine that would normally produce them. The time, effort, and domain expertise required to do this at the scale of 3–5 build tasks is not estimated.
- **The operator is the sole authoring resource for Phase 0:** No mention of additional contributors, domain-expert collaborators, or reviewers for Phase 0; the experimental arms appear to assume single-operator authorship and evaluation.
- **Dependency-closure over frontmatter is sufficient without a graph engine:** The blueprint assumes that dependency-closure computed over YAML frontmatter (without Graphify or a graph DB) is sufficient for routing during Phases 0–3. The computational approach (plain file reads vs. an in-memory NetworkX graph vs. something else) is not specified for the core CLI.
- **Stages from v1 are reusable / forkable into v2:** The blueprint's "reusable stage skeletons" in Phase 1 assumes that v1 pipeline stage structure is a valid starting point, or that stages can be written from scratch quickly. Whether v2 forks v1 or is written fresh is not stated.
- **Mode B localization quality is good enough:** The warm loop and the comprehension interface both rest on mapping a vague complaint to the right node neighborhood reliably enough to act. The blueprint flags this as a "keystone risk" and assigns it a mini-eval, but assumes the mini-eval can be run manually without a working localization implementation.
- **"Composable outward" is achievable with the chosen delivery mechanism:** The blueprint assumes that packaging stages as skills inside Superpowers / Spec Kit / vanilla Claude Code is straightforward — the delivery mechanism and packaging format are not specified.
- **Apache-2.0 compatibility of all dependencies is easily verifiable:** This is stated as a constraint but no audit process or dependency list is described.
