# Caramel

> Codename **caramel** — the project being built. The current brief in
> [`input/caramel.md`](input/caramel.md) is the *Jacquard v2 — Design Blueprint*.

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
