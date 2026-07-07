# Caramel

> Codename **caramel** — the project being built. The current brief in
> [`input/caramel.md`](input/caramel.md) is the *Jacquard v2 — Design Blueprint*.

## The thesis (read this first)

**Caramel does not make a model smarter. It relocates reasoning from inference time to
compile time — and caches the verified result.**

A model asked to write hard-domain code re-derives the domain on every run: the stability
condition, the transfer-matrix element, the register packing, the clause threshold. That
re-derivation is per-run, unverifiable, and nondeterministic — when it fails, it fails
*silently* (code compiles, tests pass, physics is wrong). Caramel replaces it with
derivation done **once**, verified against sources, frozen as an atomic finding, and
delivered as something the model transcribes instead of re-invents. Measured fingerprint:
five identical correct outputs where the strongest retrieval baseline swings from 3/5 to
0/5 across samples of the same input (`demo/mcu_errata/REPORT.md` §2.8–§2.11).

The spectrum of what gets relocated:

1. **Pure facts** (register addresses, clause thresholds) — never derivable; pure knowledge.
2. **Crystallized derivations** (CFL conditions, transfer matrices, unit conventions) — the
   sweet spot. This is what science *is*: cached, peer-verified reasoning. Caramel gives the
   model the privilege human engineers already have — not re-deriving the field every morning.
3. **Task-specific composition** (the apply pass) — reasoning still happens, but once, at a
   point where a mechanical gate checks it against claims before delivery.
4. **Irreducible novel reasoning** — not substitutable, by design and by measurement
   (reasoning-bound problems are our negative controls and correctly do not respond).

What can never be cached is **the judgment that a cached result applies here** — applying a
frozen derivation outside its validity domain is itself a silent residual. As substitution
increases, correctness concentrates in that one judgment. So Caramel's job, precisely: cache
the settled reasoning, and make the remaining applicability judgment **visible, cited, and
mechanically gated** (cite-or-flag, coverage notes, `applies_when`).

This repository is the **project**, not the tool that builds it. It is constructed
with the **Jacquard pipeline**, which lives in a separate sibling repository at
`../jacquard/`. The two are intentionally kept apart:

| | Repo | What it is |
|---|---|---|
| Tool | `../jacquard/` → `SilvanSal/jacquard` | The AI build pipeline (agents, stages, hooks, templates). |
| Project | this repo (`caramel/project/`) | The thing being built. Gets its own `specs/`, `knowledge/`, `reports/`, `.claude/`, and code. |

Because the pipeline is a *sibling* directory rather than nested inside this repo,
pushing this project to a private GitHub remote never carries the Jacquard pipeline
with it — the separation is structural, not a `.gitignore` rule someone has to remember.

## How this gets built

Jacquard operates on this directory as its **target project**. A Claude Code session
reads the pipeline playbook from `../jacquard/` and writes all artifacts and code
*here*. Stage outputs that will appear in this repo over time:

```
project/
├── input/              # your materials (briefs, papers, wireframes) — caramel.md is here now
├── specs/              # pipeline artifacts: constitution, research, design, slices
├── knowledge/          # atomic verified domain findings (the context compiler)
├── reports/            # plain-language milestone reports for the operator
├── CLAUDE.md           # project conventions (written at Stage 02)
├── .claude/            # bootstrapped agents, hooks, settings (Stage 02 bootstrap)
└── ...built code
```

To start or resume a build, open a Claude Code session with access to both this
directory and `../jacquard/`, point it at the Jacquard `00-START-HERE.md`
orchestrator entrypoint, and let it run against this project root.
