# Tech-Stack Research — Caramel (knowledge-core)

_Independent research phase · 2026-06-13 · supersedes the Architect's offhand version pins in design.md/tech-stack.md._

> **Why this exists.** Per jacquard, library versions are research-driven, not guessed (README §107: the pinned version is the staleness signal; the step-researcher hunts migration guides + breaking changes). The Stage-04 Architect pinned **Python 3.11** (`>=3.11,<3.13`) — stale by ~3 years and, worse, it *excludes* 3.13/3.14. This phase establishes current, evidence-backed targets.

_Updated 2026-06-16 for optional benchmark/eval/observability tooling._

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

## Addendum - benchmark / eval / observability tooling (2026-06-16)

The practical benchmark pivot needs tooling around the core, not inside it. The construction invoice-checking benchmark should compare vanilla agents, prose-prompted agents, and agent + Caramel with reproducible cases, traces, answer keys, and evaluator disagreement records.

| Tool | Current role | License / constraint | Caramel decision |
|---|---|---|---|
| Native Caramel invoice scorer | Deterministic business answer-key runner for construction invoice tasks; checks exact verdicts, required citations, false accepts, false flags, stale-clause suppression, unsupported assumptions, setup time, and reproducible run metadata. | Internal code, Apache-2.0. | Build first. This is the source of truth for the first benchmark and should be cheap to implement with plain Python/Pytest/YAML before any external eval tool is installed. |
| DeepEval | Open-source LLM/agent evaluation framework; useful for Pytest-like eval cases, task completion, answer relevancy, hallucination-style metrics, and regression tests. | Apache-2.0. Hosted Confident AI platform is optional. | Add only after the native invoice scorer exists, as a regression/CI/reporting wrapper. Do not let generic judge metrics replace exact business answer keys. |
| Arize Phoenix | Local/self-hosted AI observability and evaluation platform for traces, datasets, experiments, prompt/version comparison, and OpenTelemetry/OpenInference instrumentation. | Elastic License 2.0. Self-hosting is permitted, but it is not Apache-2.0 and must not be provided by Caramel as a hosted managed service. | Add only after there are real vanilla/prose/Caramel agent traces worth inspecting. Use for debugging/demo trace review, not for deciding correctness. |
| Patronus Lynx | Hallucination/RAG faithfulness judge; given context, question, and answer, it classifies whether the answer is faithful to the supplied document. | Hugging Face Lynx model weights are CC-BY-NC-4.0, not Apache-2.0-compatible for commercial bundling. API usage is BYOK/opt-in. | Defer. Use only as an optional advisory evaluator. Do not bundle weights, do not require it for core, and do not treat Lynx verdicts as ground truth. Human answer keys and deterministic Caramel findings win. |

Architecture consequence:
- Caramel core remains files + frontmatter + in-memory traversal + deterministic gates.
- The native invoice scorer sits at the benchmark truth layer.
- DeepEval sits later at the regression/reporting wrapper layer.
- Phoenix sits later at the observability/experiment layer.
- Lynx sits later at the optional evaluator layer.
- FutureHouse API and similar domain services remain opt-in accelerators, not core.

## Sources
- Python releases / EOL: python.org/downloads, endoflife.date/python (3.14.6 & 3.13.14 on 2026-06-10).
- networkx 3.6.1 release notes (networkx.org, 2025-12-08).
- pydantic changelog (docs.pydantic.dev) — v2.11.
- mypy 2.0 (2026-05-06, release notes); ruff v0.15.0 (astral.sh blog).
- litellm: pypi.org/project/litellm (1.88.1, 2026-06-09); docs.litellm.ai/blog/security-update-march-2026.

- DeepEval: github.com/confident-ai/deepeval; deepeval.com (Apache-2.0 open-source LLM evaluation framework).
- Arize Phoenix: github.com/Arize-ai/phoenix; arize.com/docs/phoenix; Phoenix license docs (Elastic License 2.0; self-hosting permitted).
- Patronus Lynx: github.com/patronus-ai/Lynx-hallucination-detection; huggingface.co/PatronusAI/Llama-3-Patronus-Lynx-70B-Instruct; patronus.ai Lynx docs/model cards (RAG faithfulness / hallucination detection; CC-BY-NC-4.0 model weights).

## Convention
Exact patch versions live in the **`uv` lockfile** at install (the reproducibility source of truth); `tech-stack.md` records the target floor/range + this research as the staleness baseline. A version change re-triggers `knowledge.md` re-verification (jacquard staleness rule).
