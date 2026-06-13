# Code Style — Caramel (Jacquard v2)

_Last updated: 2026-06-13 · Stage 02 (Codebase Discovery — greenfield)_
_Linter/formatter specifics marked `_TBD_` are filled by the Architect at Stage 04._

> **Coders read this.** Researchers and reviewers (except Code-Reviewer) do not.
> **If a rule conflicts with the installed linter/formatter config, the linter wins.**
> Update this file to match when that happens.
>
> Baseline: **PEP 8**. All rules below are consistent with PEP 8 or extend it.

## Naming

- **Files/modules:** `snake_case`, short, noun-phrase. e.g. `knowledge_graph.py`, `claim_parser.py`.
- **Packages/directories:** `snake_case`, no hyphens.
- **Functions:** `snake_case`, verb-phrase. e.g. `parse_frontmatter`, `emit_assumption`.
- **Variables:** `snake_case`, noun or noun-phrase. e.g. `claim_id`, `finding_path`.
- **Constants:** `SCREAMING_SNAKE_CASE` at module scope only. e.g. `FINDINGS_SPEC_VERSION`.
- **Classes:** `PascalCase`, noun. e.g. `FindingNode`, `KnowledgeLayer`.
- **Type aliases:** `PascalCase`. e.g. `ClaimId = str`.
- **Test files:** `test_<module_name>.py` in a top-level `tests/` directory mirroring the
  source tree. e.g. `tests/test_claim_parser.py` for `src/claim_parser.py`.
- **Private helpers:** single leading underscore (`_helper`). Double underscore (`__dunder__`)
  only for Python-mandated dunder methods.

## Formatting

These defaults apply until the Architect installs and configures the formatter at Stage 04.
Once a formatter config exists, that config is the source of truth and supersedes this section.

- **Quote style:** double quotes (`"`) — consistent with `black`/`ruff` defaults.
- **Trailing commas:** yes, on multi-line collections and parameter lists (allows clean diffs).
- **Line length:** 88 columns — consistent with `black` default. _TBD — Architect confirms at Stage 04._
- **Indentation:** 4 spaces (PEP 8 standard). No tabs.
- **Blank lines:** 2 blank lines between top-level definitions; 1 between methods inside a class.
- **Semicolons:** forbidden. One statement per line.

## Import ordering

Follow `isort` / `ruff` import-sort defaults (once configured at Stage 04). Until then:

1. Standard library (`os`, `pathlib`, `typing`, etc.)
2. Third-party packages (installed dependencies)
3. Local packages — absolute imports (`from caramel.knowledge import ...`)
4. Local — relative imports (`from .utils import ...`) — use sparingly; prefer absolute.

One blank line between each group. No star imports (`from x import *`) outside `__init__.py`
re-exports.

## Type annotations

- **Required** on all public functions and methods: parameters and return type.
- **Required** on module-level constants and class attributes if not obvious from assignment.
- **Optional** (but encouraged) on private helpers when the type is non-obvious.
- Use `from __future__ import annotations` at the top of files to enable PEP 563 deferred
  evaluation, allowing forward references.
- Prefer `X | Y` over `Union[X, Y]` (Python 3.10+ syntax; confirmed after Stage 04 pins version).
- `Any` is banned outside test files and adapter shims. Use a specific type or `object`.

## File organization

```
project-root/
  src/
    caramel/          # main package
      __init__.py
      <module>.py
      <subpackage>/
        __init__.py
        <module>.py
  tests/
    test_<module>.py  # mirrors src/caramel/ structure
    fixtures/         # shared test data
  specs/              # pipeline artifacts (not code)
  docs/
    adr/              # architecture decision records
```

- **Tests live in `tests/`**, mirroring `src/caramel/`. No colocated test files.
- **Each module owns one concept.** If a module's docstring needs "and", split it.
- **Public API per package:** each `__init__.py` exports only the intentional public surface.
  Internals are not imported across package boundaries.
- **Domain logic is framework-agnostic.** Core modules do not import the CLI framework, LLM
  SDK, or any I/O adapter. Adapters live in adapter modules.
- **No circular imports.** If a circular import appears, the module boundary is wrong.

## Comments

- **Default: no comments.** Names and types carry the meaning.
- **When a comment is required:** the WHY is non-obvious — a hidden constraint, a
  workaround, a domain invariant that is not evident from the name. One short line.
- **Forbidden:** comments that narrate what the code does, reference tickets inline,
  explain removed code, or duplicate the docstring.
- **Docstrings:** required on all public functions, methods, and classes. Format:
  1–3 lines: what it does, non-obvious constraints, error modes. Use plain English.
  Private helpers get docstrings only when the WHY is non-trivial.

## Language-specific rules

- **Type hints required** on all public functions and class attributes (see Type annotations
  section above).
- **`Any` banned** outside test files and adapter shims.
- **No mutable default arguments.** Use `None` + sentinel pattern instead.
- **No bare `except:` or `except Exception:` swallowing errors.** See `best-practices.md`
  for error-handling rules.
- **f-strings preferred** over `%`-formatting and `.format()` for readability.
- **`pathlib.Path` preferred** over `os.path` string manipulation.
- **Dataclasses or `TypedDict`** for structured data; plain dicts only for truly dynamic
  mappings.
- **`__all__`** defined in every `__init__.py` that exports a public surface.
- **No `print()` in library code.** Use structured logging (see `best-practices.md`).
  `print()` is allowed only in the thin CLI entrypoint.
