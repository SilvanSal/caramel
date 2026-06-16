# Tech Stack — Caramel (Jacquard v2)

_Last updated: 2026-06-16 · Stage 04 (Architect) + **tech-stack research phase** (`specs/knowledge-core/tech-stack-research.md`)_
_Versions are research-backed as of 2026-06; exact patch pins live in the `uv` lockfile at install._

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
| Language | Python | **>=3.13,<3.15** (floor 3.13; 3.14 allowed) | Corrected by tech-stack research: 3.14.6 latest (2026-06-10), 3.13 = mature full-library-support floor. The earlier `<3.13` cap wrongly excluded current Python; 3.11 (Oct 2022) is near EOL. `tomllib` present since 3.11, fine. |
| Runtime | CPython | 3.13.x (3.14.x supported) | PyPy not required. 3.14 free-threaded build not relied upon. |
| Package manager | `uv` | pin at first install | Fast, produces a lockfile, reproducible installs; single resolve+run tool (Stage 04) |

## Frameworks and libraries

_All rows TBD. The Architect will fill this at Stage 04. Constraints noted below inform those choices._

| Name | Version | Purpose | Notes |
|---|---|---|---|
| `litellm` | **1.88.x** (MIT) — ⚠ security | LLM backend abstraction (BYOK; Claude default + Ollama v1 path) | LiteLLM-class abstraction. Must abstract provider; never hardcode Anthropic/Ollama. Non-negotiable #8. Tier-3 only — no LLM on the deterministic path. **⚠ Pin a known-good post-incident release** (suspected supply-chain incident, litellm blog 2026-03) and **hash-pin in the uv lock**; treat a litellm CVE as a `knowledge.md`-invalidating event. See `specs/knowledge-core/tech-stack-research.md`. |
| Claude Agent SDK / API (Anthropic) | pin at install | Default cloud LLM backend (via LiteLLM) | BYOK — user supplies API key. Optional if user runs local path. |
| Ollama client | pin at install | Local LLM path (v1 requirement); default Tier-3 NLI judge host | First-class, not a fallback. User with no API key must run validate/route/gate end-to-end (Tier-1/2 need no LLM at all). |
| `networkx` | **3.6.x** (BSD-3) | In-memory typed multigraph: dependency-closure routing + JTMS propagation | 3.6.1 (2025-12-08). Named Graphify substrate; **no graph DB**. Graph is a derived per-run index, not a store. |
| `pydantic` | **2.11.x** (MIT) | Tier-1 declarative schema/field validation for FINDINGS-SPEC v0.2 | v2 production line. Deterministic, fast, clear error lists. |
| `python-frontmatter` + `PyYAML` | pin at install (MIT) | Parse FINDINGS-SPEC thin typed YAML frontmatter | `safe_load` only. Markdown-over-RDF (RF-010). |
| PaperQA2 (or equivalent) | _TBD — separate feature (Stage-01 research engine)_ | Agentic literature retrieval | **Out of scope for knowledge-core.** Integrate (self-host, Apache-2.0), do not build (RF-015). Deferred to the research-engine feature. |
| `typer` | pin at install (MIT) | Thin CLI wrapper (`validate`/`route`/`gate`/`propagate`) | No server framework. |
| `pytest` | pin at install | Unit + integration tests; golden-case harness | Domain-specific assertion support. |

## Benchmark / eval / observability tooling

_Approved for benchmark harnesses, demos, CI experiments, and agent-run analysis. These tools are not part of the deterministic Caramel core and must not be required for `validate`/`route`/`propagate`/`gate`._

| Name | Version | Purpose | Notes |
|---|---|---|---|
| Native Caramel invoice scorer | internal | Deterministic business answer-key benchmark runner | Build first, before external eval tooling. Scores invoice verdicts, required citations, false accepts, false flags, stale-clause suppression, unsupported-assumption flags, setup time, and reproducible run metadata. |
| `deepeval` | pin only after native scorer exists (Apache-2.0) | LLM/agent eval regression/reporting wrapper | Optional wrapper for vanilla/prose/Caramel comparisons, CI reports, and regression tests. Generic LLM-judge metrics must not replace the human answer key. Confident AI cloud is optional only. |
| Arize Phoenix (`arize-phoenix` / `openinference-*`) | pin only after real traces exist (ELv2) | Local/self-hosted tracing, observability, datasets, experiments | Optional dev/benchmark observability service. Phoenix is source-available under Elastic License 2.0, so it is not bundled into Apache-2.0 core and Caramel must not provide it as a hosted managed service. Use for trace review/debugging, not correctness scoring. |
| Patronus Lynx | no direct core package; pin model/API adapter only if used (CC-BY-NC-4.0 weights) | Optional RAG faithfulness / hallucination judge for benchmark outputs | Defer. Optional advisory evaluator only. Lynx weights are not Apache-2.0-compatible for commercial bundling, so do not ship them in core. Human answer keys and deterministic Caramel findings remain canonical. |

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
| Linter | `ruff` | **0.15.x** | PEP 8 baseline; PEP 758-aware if target is 3.14. |
| Formatter | `ruff format` | **0.15.x** | Single tool with the linter. |
| Type checker | `mypy` | **2.0.x** | Major bump (2026-05-06): `--num-workers` parallel checking. Type hints required on all public functions. Treat the 2.0 jump as a major-version decision. |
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
| Confident AI cloud | Hosted DeepEval reporting / collaboration | BYOK / user account | No - opt-in only | Optional reporting layer for DeepEval runs. Local DeepEval remains default. |
| Arize cloud / hosted Phoenix | Hosted observability | BYOK / user account | No - opt-in only | Optional only. Core and open benchmark runs must work without it. |
| Patronus API | Hosted Lynx/evaluator access | BYOK user key | No - opt-in only | Optional evaluator access. Results are advisory, not a replacement for human answer keys or deterministic gates. |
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

- **Any benchmark/eval tool as a core dependency** - DeepEval, Phoenix, and Lynx are optional benchmark, observability, and evaluator layers only.
- **Bundling non-Apache-compatible models in core** - Lynx weights are CC-BY-NC-4.0 and cannot be shipped as a commercial/core Caramel dependency.

## Version bump policy

- **Patch versions:** auto, no approval required.
- **Minor versions:** requires updated `knowledge.md` for any affected slice.
- **Major versions:** requires a dedicated slice or a constitution revisit.
- **Any new dependency:** must update this file in the same commit and pass license-compatibility check.
