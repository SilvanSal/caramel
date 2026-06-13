# Walking Skeleton — knowledge-core P1

_Generated: 2026-06-13_

## Verdict

**`connects`** — all five library layers compose correctly on Python 3.13.5 with zero
wiring errors. The thin tracer runs end-to-end: frontmatter parse → pydantic model →
NetworkX graph → stub validator → stub gate → CLI verdict.

---

## Exact run command

```
uv run caramel validate knowledge/findings/F-001.md
```

Run from the project root (`C:\Users\Admin\Documents\Programming\AGENTIC_PIPELINES\caramel\project`).

## Literal end-to-end run output

```
[caramel] validate F-001.md | id=F-001 status=draft | graph_nodes=1 | tier1=ok | gate=eligible | verdict=PASS
```

Exit code: 0.

---

## Resolved dependency versions (from `uv.lock`)

| Package | Resolved version | Notes |
|---|---|---|
| `networkx` | **3.6.1** | Exact match to spec target (3.6.x). BSD-3. |
| `pydantic` | **2.13.4** | Above 2.11 floor; still v2 production line. MIT. |
| `pydantic-core` | **2.46.4** | Pulled by pydantic. |
| `typer` | **0.26.7** | Within 0.12–1.0 constraint. MIT. |
| `python-frontmatter` | **1.3.0** | Within 1.1–2.0 constraint. MIT. |
| `pyyaml` | **6.0.3** | Within 6.0–7.0 constraint. MIT. |
| `pytest` | **8.4.2** | Within 8.0–9.0 constraint. MIT. |

---

## What is wired vs stubbed

### Wired (real behaviour, exercised end-to-end)

| Component | Module | What it does |
|---|---|---|
| Frontmatter parser | `python-frontmatter` (external) | Reads YAML frontmatter from `.md`; proves `safe_load` round-trip |
| Pydantic model | `src/caramel/model.py` | `Finding(id, type, kind, claim, status)` — proves frontmatter dict → pydantic v2 |
| NetworkX graph builder | `src/caramel/graph.py` | Builds a `MultiDiGraph` with one node keyed by `finding.id` |
| CLI entry-point | `src/caramel/cli.py` | `caramel validate <path>` sub-command wired via Typer; prints structured verdict line |
| Sample input | `knowledge/findings/F-001.md` | Minimal valid frontmatter consumed by the tracer |

### Stubbed (hard-coded, intentionally hollow)

| Component | Module | Stub behaviour | Real behaviour (vertical slices) |
|---|---|---|---|
| Tier-1 validator | `src/caramel/validate.py` | Always returns `ValidationResult(ok=True, errors=[])` | Full FINDINGS-SPEC v0.2 field/type/atomicity/hash/non-vacuity/confidence checks |
| Verified-gate | `src/caramel/gate.py` | Always returns `GateResult(eligible=True, failing_items=[])` | Full 7-item verified-eligibility checklist |
| Pydantic `Finding` schema | `src/caramel/model.py` | Only `id`, `type`, `kind`, `claim`, `status` | Full v0.2 schema: `supported_by[]`, `confidence_basis`, `excerpt_sha256`, `claim_role`, `verifiable`, `contradicts[]`, `implemented_by[]`, etc. |
| Graph edges | `src/caramel/graph.py` | 1-node graph, no edges | Typed edges: `supported_by`, `derived_from`, `contradicts`, `implements`, `supersedes`, `constrains` |

---

## Version / setup gotchas (seed knowledge for per-slice knowledge.md)

1. **Pydantic resolved to 2.13.4** (not 2.11.x). The constraint `>=2.11,<3.0` correctly
   allows this; the tech-stack-research.md spec of "2.11.x" is a *floor*, not a pin.
   `tech-stack.md` should note that the lockfile is the authoritative pin.

2. **Typer single-command collapse.** When a `Typer` app has exactly one registered
   command, typer collapses it into the root (no sub-command name in the call). The
   skeleton works around this by registering a second `version` command so `validate`
   remains a genuine sub-command invokable as `caramel validate <path>`. All real
   command slices (route, gate, propagate) will keep this shape naturally.

3. **`tool.uv.dev-dependencies` deprecation.** `uv 0.11.16` emits a warning when this
   key is used; the correct form is `[dependency-groups] dev = [...]`. The skeleton uses
   the correct form; no action needed for slices.

4. **Python interpreter** resolves to the Anaconda `python.exe` at
   `C:\Users\Admin\anaconda3\python.exe` (CPython 3.13.5). This satisfies the `>=3.13`
   floor. The `.venv` is created by uv and isolated; Anaconda packages do not leak in.

5. **Windows path separators.** `frontmatter.load()` is called with `str(path)` not the
   raw `Path` object to avoid any edge-case with Windows path handling in the library.

6. **`annotated-doc 0.0.4`** appeared as a transitive dependency of typer (likely a
   packaging stub for `annotated-types`/`typing-extensions` compatibility). No action
   needed; it is benign.

7. **No lockfile hash-pinning for litellm yet.** LiteLLM (Tier-3, P4) is not in the
   skeleton. When it is added, follow the security note in
   `specs/knowledge-core/tech-stack-research.md`: pin a post-incident release and enable
   hash verification in the uv lockfile.

---

## Links

- Phase plan: `specs/knowledge-core/phase-plan.md`
- Design: `specs/knowledge-core/design.md`
- Tech-stack research: `specs/knowledge-core/tech-stack-research.md`
- Sample finding: `knowledge/findings/F-001.md`
- Source modules: `src/caramel/`
