# Tech Stack — Caramel (Jacquard v2)

_Last updated: 2026-06-13 · Stage 02 (Codebase Discovery — greenfield)_
_Next update: Stage 04 (Architect) must fill all `_TBD_` rows before Phase-1 code begins._

> **Pinning is non-negotiable.** Every row below has an exact version once filled.
> A Coder may not install a different version without an explicit update to this file
> approved at orchestrator level.
>
> **Constitution tech-stack-locks applied here** (these rows are fixed and may not be
> changed without a constitution revision):
> - Language: **Python** (locked at Stage 00.5)
> - Database: **none — locked** (files + git + dependency-closure only)
> - LLM backend: **abstracted/BYOK, Claude default + v1 Ollama local path** (locked at Stage 01)
> - Deployment: **local CLI, no server in core** (locked)
> - License: **Apache-2.0** (locked, inherited from Jacquard v1)

## Runtime

| Concern | Choice | Version | Notes |
|---|---|---|---|
| Language | Python | **>=3.11,<3.13** (pin `3.11.x` in lockfile) | Constitution-locked Python; 3.11 floor for `tomllib`/typing; committed Stage 04 (knowledge-core) |
| Runtime | CPython | 3.11.x | PyPy compatibility not required |
| Package manager | `uv` | pin at first install | Fast, produces a lockfile, reproducible installs; single resolve+run tool (Stage 04) |

## Frameworks and libraries

_All rows TBD. The Architect will fill this at Stage 04. Constraints noted below inform those choices._

| Name | Version | Purpose | Notes |
|---|---|---|---|
| `litellm` | pin at install (MIT) | LLM backend abstraction (BYOK; Claude default + Ollama v1 path) | LiteLLM-class abstraction committed at Stage 04. Must abstract provider; never hardcode Anthropic or Ollama directly. Constitution non-negotiable #8. Tier-3 judges only — no LLM on the deterministic path. |
| Claude Agent SDK / API (Anthropic) | pin at install | Default cloud LLM backend (via LiteLLM) | BYOK — user supplies API key. Optional if user runs local path. |
| Ollama client | pin at install | Local LLM path (v1 requirement); default Tier-3 NLI judge host | First-class, not a fallback. User with no API key must run validate/route/gate end-to-end (Tier-1/2 need no LLM at all). |
| `networkx` | pin at install (BSD-3) | In-memory typed multigraph: dependency-closure routing + JTMS propagation | Named Graphify substrate; **no graph DB**. Graph is a derived per-run index, not a store. |
| `pydantic` | v2, pin at install (MIT) | Tier-1 declarative schema/field validation for FINDINGS-SPEC v0.2 | Deterministic, fast, clear error lists. |
| `python-frontmatter` + `PyYAML` | pin at install (MIT) | Parse FINDINGS-SPEC thin typed YAML frontmatter | `safe_load` only. Markdown-over-RDF (RF-010). |
| PaperQA2 (or equivalent) | _TBD — separate feature (Stage-01 research engine)_ | Agentic literature retrieval | **Out of scope for knowledge-core.** Integrate (self-host, Apache-2.0), do not build (RF-015). Deferred to the research-engine feature. |
| `typer` | pin at install (MIT) | Thin CLI wrapper (`validate`/`route`/`gate`/`propagate`) | No server framework. |
| `pytest` | pin at install | Unit + integration tests; golden-case harness | Domain-specific assertion support. |

## Data layer

| Concern | Choice | Notes |
|---|---|---|
| Database | **None — locked by constitution** | No graph DB, no vector DB, no relational DB. Files + git. |
| ORM / query builder | None | N/A |
| Migration tool | None | N/A |
| Cache | None (in core) | In-process caching (Python dicts/dataclasses) is fine; no persistent cache store. |
| Queue | None | N/A |
| Primary state format | Markdown + YAML frontmatter | FINDINGS-SPEC v0.1 is the baseline under revision; `graph/graph.json` deferred (Appendix A, unlocked separately). |

## Build / dev tooling

| Concern | Choice | Version | Notes |
|---|---|---|---|
| Package manager | `uv` | pin at install | Produces a lockfile; reproducible installs. |
| Test runner | `pytest` | pin at install | Domain-specific assertion support; golden-case harness. |
| Linter | `ruff` | pin at install | PEP 8 baseline. |
| Formatter | `ruff format` | pin at install | Single tool with the linter. |
| Type checker | `mypy` | pin at install | Type hints required on all public functions. |
| Pre-commit hooks | `pre-commit` | pin at install | Runs `ruff` + `ruff format` + `mypy` gates on commit. |

## Deployment

| Concern | Choice | Notes |
|---|---|---|
| Hosting | Local developer machine | No server, no hosted service. CLI invoked directly. |
| CI/CD | _TBD — Stage 04_ | Candidates: GitHub Actions (if public repo). Must run tests + lint + type-check. |
| Secrets management | User-supplied env vars or `.env` file (never committed) | BYOK: LLM API keys, optional service keys. `.env` in `.gitignore`. |
| Observability | Structured logging to stderr/file | No external observability service in core. |

## Approved external APIs

Third-party APIs that are allowed; all optional unless marked Default.

| API | Purpose | Auth | Default? | Notes |
|---|---|---|---|---|
| Semantic Scholar / arXiv | Literature discovery | None / anonymous | **Yes — default free path** | Works-for-everyone discovery path. |
| Anthropic Claude API | LLM generation (cloud path) | BYOK user API key | **Yes — default cloud LLM** | User must supply key; never bundled. |
| Ollama (local) | LLM generation (local path) | None (local HTTP) | **Yes — v1 local path** | First-class. User with no API key runs this. |
| FutureHouse API | Life-science/chemistry discovery accelerator | BYOK user key or academic eligibility | No — opt-in only | Off by default; prompt user for key/eligibility before enabling. |
| OpenAlex (above free tier) | Extended literature search | BYOK | No — opt-in only | Free tier default; paid volume is opt-in. |

## Explicitly forbidden

Constitution non-goals enforced as hard bans:

- **Graph databases** (Neo4j, TigerGraph, etc.) — constitution §Non-negotiables #1, §Non-goals.
- **Vector databases** (Pinecone, Weaviate, Chroma, etc.) — constitution §Non-goals.
- **Server frameworks** (FastAPI, Flask, Django, etc.) in the core — deployment is local CLI only.
- **OWL / RDF / SHACL** — no ontology maximalism (constitution §Non-goals).
- **Line-level provenance tooling** — function/module granularity only.
- **Any dependency with license incompatible with Apache-2.0** — GPL-only dependencies are forbidden.
- **Any paid dependency required to run the core** — constitution non-negotiable #8.
- **Graphify graph-engine + Tree-sitter AST/concept extraction** — deferred pending graph-engine unlock (Appendix A). Do not introduce until explicitly unlocked. **Clarification (Stage 04):** `networkx` as an *in-memory traversal layer over frontmatter for core routing/propagation* is **permitted** — `specs/current-decisions.md` §1 explicitly keeps "an in-memory graph/traversal layer" in the core and names NetworkX the adopt-not-rebuild substrate. The graph is a derived per-run index, never a persisted store or `graph/graph.json` product dependency. What stays deferred is the **Graphify extraction/visualization engine**, not the traversal primitive.

## Version bump policy

- **Patch versions:** auto, no approval required.
- **Minor versions:** requires updated `knowledge.md` for any affected slice.
- **Major versions:** requires a dedicated slice or a constitution revisit.
- **Any new dependency:** must update this file in the same commit and pass license-compatibility check.
