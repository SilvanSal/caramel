# Tech-Stack Research — Caramel (knowledge-core)

_Independent research phase · 2026-06-13 · supersedes the Architect's offhand version pins in design.md/tech-stack.md._

> **Why this exists.** Per jacquard, library versions are research-driven, not guessed (README §107: the pinned version is the staleness signal; the step-researcher hunts migration guides + breaking changes). The Stage-04 Architect pinned **Python 3.11** (`>=3.11,<3.13`) — stale by ~3 years and, worse, it *excludes* 3.13/3.14. This phase establishes current, evidence-backed targets.

## Decisions

| Concern | Architect pin (stale) | **Researched target (2026-06)** | Rationale |
|---|---|---|---|
| Python | `>=3.11,<3.13`, "pin 3.11.x" | **`>=3.13,<3.15`; floor 3.13, allow 3.14** | 3.14.6 is latest (2026-06-10); 3.14.0 shipped 2025-10. **3.13** = mature, full library support today; 3.14 allowed but some tooling support is still "preview/experimental" (mypy parallel, ruff PEP 758). 3.11 (Oct 2022) is near the end of its support window — wrong floor for a greenfield repo started mid-2026. |
| `uv` | pin at install | latest (Astral) | Installs/【pins】interpreters; supports 3.13 + 3.14 (preview). Lockfile is the exact-pin source of truth. |
| `networkx` | pin at install | **3.6.x** (3.6.1, 2025-12-08) | BSD-3. In-memory traversal substrate (current-decisions §1). |
| `pydantic` | v2, pin at install | **2.11.x** | v2 is the production line; 2.11 focused on model build-time perf. MIT. |
| `mypy` | pin at install | **2.0.x** (2026-05-06) | **Major bump** — `--num-workers` parallel checking (~5× w/ 8 workers). Pin 2.0; treat as a major-version decision per the version-bump policy. |
| `ruff` (+ `ruff format`) | pin at install | **0.15.x** | Lint+format one tool; PEP 758 aware for 3.14 target. |
| `pytest` | pin at install | **8.x** | Current major; golden-case harness. |
| `typer` | pin at install | current 0.1x | Thin CLI; MIT. |
| `litellm` | pin at install | **1.88.x** (1.88.1, 2026-06-09) — ⚠ **see security note** | MIT. BYOK + Ollama abstraction. |
| `python-frontmatter` + `PyYAML` | pin at install | current; `safe_load` only | MIT. Markdown-over-RDF (RF-010). |

## ⚠ Supply-chain / security note — LiteLLM

LiteLLM disclosed a **suspected supply-chain incident (March 2026)** (litellm blog). LiteLLM is on the critical BYOK path, so:
- Pin a **known-good post-incident release** (≥ the advisory's fixed version; verify against the litellm security advisory before pinning).
- Enable **hash-pinning** in the `uv` lockfile (verify artifact hashes on install).
- Subscribe to litellm security advisories; treat a litellm CVE as a `knowledge.md`-invalidating event.
- Contingency: the LLM backend is *already abstracted* behind an `EntailmentJudge`/backend interface (design.md) — if litellm risk becomes unacceptable, a thin direct Anthropic+Ollama adapter is a bounded replacement. This is a *point in favor* of the abstraction the design already mandates.

## Sources
- Python releases / EOL: python.org/downloads, endoflife.date/python (3.14.6 & 3.13.14 on 2026-06-10).
- networkx 3.6.1 release notes (networkx.org, 2025-12-08).
- pydantic changelog (docs.pydantic.dev) — v2.11.
- mypy 2.0 (2026-05-06, release notes); ruff v0.15.0 (astral.sh blog).
- litellm: pypi.org/project/litellm (1.88.1, 2026-06-09); docs.litellm.ai/blog/security-update-march-2026.

## Convention
Exact patch versions live in the **`uv` lockfile** at install (the reproducibility source of truth); `tech-stack.md` records the target floor/range + this research as the staleness baseline. A version change re-triggers `knowledge.md` re-verification (jacquard staleness rule).
