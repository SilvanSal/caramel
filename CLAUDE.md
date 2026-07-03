# CLAUDE.md — Caramel (Jacquard v2)

> Top-level pointer every Claude Code session reads first. Deliberately short.
> Links out to the three convention files (the "triad") and captures the project
> identity every coder must understand before writing a line.
>
> Bootstrapped from the Agentic Coding Pipeline (Stage 02 — Codebase Discovery,
> 2026-06-13). Pipeline rules are enforced by `.claude/` hooks and agents.
>
> Current operator decisions live in `specs/current-decisions.md`; that file wins over
> older planning artifacts when they conflict.

## Project identity (read before writing code)

Caramel builds **Jacquard v2** — an AI coding pipeline for **hard-domain software**
(clinical scoring, signal processing, financial regulation, scientific computing) that
does not hallucinate the domain. Its mechanism: a **knowledge layer of atomic, verified
domain claims** that acts as a context compiler. At code-generation time, the coder
receives exactly the verified claims the slice depends on and must either cite a claim or
surface a visible assumption.

**Three value pillars:**
1. **Catch the silent residual** — domain errors that compile, run, and pass generic
   tests but are wrong (e.g. a 3x CFL error, a 10x clinical volume).
2. **Cost-democratization** — the knowledge layer lets a cheaper/smaller model reach
   frontier-grade domain correctness; correctness is not gated behind frontier-API spend.
3. **Reviewable audit trail** (added 2026-07-04) — every decision traces to the claim,
   clause, source, or explicit assumption that backed it; a serious reviewer can check it.

This is **NOT** a general-purpose codegen tool and NOT for throwaway scripts or CRUD apps.

## Non-negotiables every coder must honour

These are drawn from `specs/constitution.md` §Non-negotiables and may not be weakened:

1. **State lives in files, never in context.** Markdown on disk, git-versioned. Any
   context window can be cleared with zero loss.
2. **Cite-or-flag.** Every domain-critical code unit links to a verified finding
   (`implemented_by`) or a flagged `assumption`. No silent domain invention.
3. **Gates are mechanical.** A stage advances because a validator passed (tests green,
   schema valid, citations complete, reviewer verdict present) — never because a prompt
   said so.
4. **No long-lived orchestrator.** Fresh thin coordinator per phase; coordinators route
   and never edit files; handoff files are the only carry-over.
5. **Payoff test.** Every feature must make the next slice of domain work more correct,
   cheaper to verify, or more reviewable. Audit trails are a first-class pillar
   (revised 2026-07-04), no longer a byproduct.
6. **Correctness is measured, not assumed — eventually.** Rigorous benchmarking is
   deferred behind real-world projects (revised 2026-07-04); until measured results
   exist, claims stay explicitly labelled unvalidated.
7. **Stages are reusable units, not a hardcoded chain.**
8. **Closed source, startup-first** (suspends the former "free for every user" —
   2026-07-04). The LLM backend stays abstracted (BYOK-capable, local-model feasible)
   and no paid service becomes a hard core dependency, as engineering practice.

## For every coder session, before writing code

Read in this order:
1. This file (`CLAUDE.md`).
2. `tech-stack.md` — what you are allowed to use and version constraints.
3. `specs/current-decisions.md` — current operator decisions and overrides.
4. `code-style.md` — how to write Python for this project.
5. `best-practices.md` — how "done" is defined (testing, commits, error handling).

Then read the current slice's step-spec, knowledge.md, and the previous slice's
handoff.md as directed by the orchestrator prompt.

## Read-access lists (enforced)

Role-based access. Do not read outside your list. If you need something outside it,
stop and ask the orchestrator.

- **Researchers** — constitution + research artifacts. Not the triad, not code.
- **Coders** — step-spec + knowledge + handoff + triad. Not domain research, not prior
  slices' knowledge.
- **Reviewers** — only what their review needs. Code-Reviewer sees the diff, not the
  design docs.

## Hard rules for every session

1. **Never write application code without a step-spec.** If there is not one, stop and
   raise it.
2. **Never skip the review cluster.** Every slice goes through code + security review.
3. **The orchestrator auto-advances after each slice's handoff.md is written.**
4. **No backwards-compat shims, no "just in case" code, no dead flags.** Delete
   decisively.
5. **Commit after every sub-task** using the format in `best-practices.md`.
6. **Pin versions.** Never silently upgrade a dependency past what `tech-stack.md` lists.

## Project-specific overrides

- **No database, no vector DB, no graph DB.** Files + git + dependency-closure over
  frontmatter only. Locked by the constitution. Any proposal to add a DB requires a
  constitution revision, not just an architecture decision.
- **LLM backend is always abstracted.** Never hardcode a provider. The BYOK abstraction
  (LiteLLM-class) is the only interface to LLM calls. Claude is the default; Ollama is
  a first-class v1 path.
- **Paid external services are strictly opt-in.** FutureHouse, paid OpenAlex volume,
  Kosmos, and any similar services must be off by default and gated on the user
  supplying their own API key or eligibility.

## Links

- Constitution: `specs/constitution.md`
- Tech stack: `tech-stack.md`
- Code style: `code-style.md`
- Best practices: `best-practices.md`
- Features: `specs/[feature]/...`
- Error registry: `specs/error-registry.md`
