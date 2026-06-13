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
| Language | Python | _TBD — Architect fills at Stage 04_ | Minimum: 3.11 (constitution locked Python; version pinned at Stage 04) |
| Runtime | CPython | _TBD — Stage 04_ | PyPy compatibility not required |
| Package manager | _TBD — Stage 04_ | _TBD_ | Candidates: `uv`, `poetry`, `pip + pip-tools` |

## Frameworks and libraries

_All rows TBD. The Architect will fill this at Stage 04. Constraints noted below inform those choices._

| Name | Version | Purpose | Notes |
|---|---|---|---|
| LiteLLM-class abstraction | _TBD — Stage 04_ | LLM backend abstraction (BYOK; Claude default + Ollama v1 path) | Must abstract provider; never hardcode Anthropic or Ollama directly. Constitution non-negotiable #8. |
| Claude Agent SDK (Anthropic) | _TBD — Stage 04_ | Default cloud LLM backend | BYOK — user supplies API key. Optional if user runs local path. |
| Ollama client | _TBD — Stage 04_ | Local LLM path (v1 requirement) | First-class, not a fallback. User with no API key must be able to run end-to-end. |
| PaperQA2 (or equivalent) | _TBD — Stage 04_ | Agentic literature retrieval | Subject to Architect evaluation; may be replaced by a lighter custom retrieval layer. |
| YAML / frontmatter parser | _TBD — Stage 04_ | Parse FINDINGS-SPEC frontmatter | Must support thin typed YAML frontmatter (FINDINGS-SPEC v0.1 baseline under revision; v0.2 pending validation research). |
| CLI framework | _TBD — Stage 04_ | Thin CLI wrapper | Candidates: `typer`, `click`, `argparse`. No server framework. |
| Test runner | _TBD — Stage 04_ | Unit + integration tests | Candidate: `pytest`. |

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
| Package manager | _TBD — Stage 04_ | _TBD_ | Must produce a lockfile; reproducible installs required. |
| Test runner | _TBD — Stage 04_ | _TBD_ | pytest strongly preferred (domain-specific assertion support). |
| Linter | _TBD — Stage 04_ | _TBD_ | Candidates: `ruff`, `flake8`. PEP 8 baseline. |
| Formatter | _TBD — Stage 04_ | _TBD_ | Candidates: `ruff format`, `black`. |
| Type checker | _TBD — Stage 04_ | _TBD_ | Candidates: `mypy`, `pyright`. Type hints required on all public functions. |
| Pre-commit hooks | _TBD — Stage 04_ | _TBD_ | Linter + formatter + type-check gates on commit. |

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
- **Graphify / NetworkX + Tree-sitter** — deferred pending graph-engine unlock (Appendix A). Do not introduce until explicitly unlocked.

## Version bump policy

- **Patch versions:** auto, no approval required.
- **Minor versions:** requires updated `knowledge.md` for any affected slice.
- **Major versions:** requires a dedicated slice or a constitution revisit.
- **Any new dependency:** must update this file in the same commit and pass license-compatibility check.
