# Best Practices — Caramel (Jacquard v2)

_Last updated: 2026-06-13 · Stage 02 (Codebase Discovery — greenfield)_
_Rows marked `_TBD_` are defaults that the Architect may revise at Stage 04._

> **Coders read this. Code-Reviewer reads this.** Nobody else does.
> **"Done" is defined here.** If this file says tests must pass, they must pass.
>
> These are sensible defaults for a Python CLI targeting hard-domain correctness.
> They are marked as defaults so Stage 04 can revise them — but they apply fully
> until a revision is committed to this file.

## Coding principles

- **YAGNI.** Do not build for hypothetical future requirements. Three similar lines beat a
  premature abstraction.
- **KISS.** Prefer the dumbest thing that works. Cleverness is a tax future readers pay.
- **DRY with judgment.** Deduplicate behavior, not shape. Two functions that look alike but
  change for different reasons stay separate.
- **Single responsibility.** A function does one thing. A module owns one concept. If the
  summary needs "and", split it.
- **Pure where possible.** Push side effects (I/O, LLM calls, filesystem) to the edges;
  keep the core (parsing, graph traversal, claim evaluation) deterministic and testable.
- **Fail fast at trust boundaries, trust internally.** Validate at the edge once; do not
  re-check inside.
- **Names over comments.** If the name does not explain it, rename before commenting.
- **Small units.** Prefer short functions and short files. If either grows without a clear
  reason, split it.
- **No dead code.** Delete unused branches, flags, and `# removed` stubs. Git remembers;
  the repo should not.

## Architecture

- **Layer by dependency direction.** CLI and adapters (LLM, filesystem, API) depend on the
  domain core — never the reverse. No cycles between modules.
- **Domain logic is framework-agnostic.** Core modules (knowledge layer, claim evaluation,
  citation linking) do not import the CLI framework, LLM SDK, or any I/O adapter.
- **No database, no vector DB.** State is files + git. This is non-negotiable (constitution
  §Non-negotiables #1 and #8).
- **LLM calls are always behind the abstraction layer.** No module calls a provider SDK
  directly. The abstraction (LiteLLM-class, filled at Stage 04) is the only interface.
- **Public API per module.** Each package exposes a small, intentional surface. Internals
  are not importable across package boundaries.
- **No hidden global state.** Dependencies come in as parameters or injected values.
- **Record non-trivial decisions as ADRs.** `docs/adr/NNNN-title.md` (context, decision,
  consequences). One per load-bearing choice. ADRs are append-only; superseded ADRs are
  marked superseded, not deleted.
- **Backwards-compat shims are banned within a release.** Change the call sites; do not
  leave a compatibility layer to "migrate later".

## Error handling

- **At trust boundaries** (user input, external APIs, filesystem, LLM responses): validate
  explicitly, raise a specific exception with a message that tells the user what went wrong
  and what to do. Use error codes from `specs/error-registry.md`.
- **YAML / frontmatter parsing:** only ever safe-load. `python-frontmatter` uses `SafeLoader`
  by default — **never pass a `Loader=` override** (and never call `yaml.load` without
  `SafeLoader`). Finding/source `.md` files are untrusted input; arbitrary-tag execution must
  be impossible. _(Security-Reviewer hardening, S01.)_
- **Inside internal code:** trust callers. Do not re-validate. Do not add defensive checks
  for conditions that cannot happen.
- **Exception types:** define domain-specific exception classes (e.g. `CitationMissing`,
  `FindingSchemaError`) rather than raising bare `Exception` or `ValueError` everywhere.
  _TBD — Architect specifies the exception hierarchy at Stage 04._
- **Never swallow errors silently.** Either handle or re-raise. Bare `except:` and empty
  `except Exception: pass` blocks are forbidden.
- **Never log-and-reraise.** Pick one: log the error at the boundary, or re-raise it.
  Doing both doubles every error in the logs.
- **LLM call failures:** treat as I/O errors at the adapter boundary. Raise a typed
  exception; never silently return empty/None to callers.

## Logging

- **Library:** Python `logging` module (stdlib). No `print()` in library code.
- **Log level:** `INFO` by default; `DEBUG` behind a `--verbose` / `CARAMEL_LOG_LEVEL=DEBUG`
  flag. _TBD — Architect confirms log level names and env var at Stage 04._
- **Format:** structured — at minimum `timestamp | level | logger_name | message`.
  _TBD — JSON vs human-readable format chosen at Stage 04._
- **Do not log:** PII, LLM API keys, any secret or credential, full file contents unless
  behind DEBUG and explicitly safe.
- **Logger names:** use `logging.getLogger(__name__)` in every module. Never use the root
  logger directly in library code.
- **CLI entrypoint** configures the root logger once, at startup. Library modules never
  call `logging.basicConfig()`.

## Testing

_These are defaults for a domain-correctness project. The testing bar is high: the
whole point of the product is catching silent domain errors, so the tests must do the same._

- **Philosophy: TDD-leaning.** Write the test before or alongside the implementation.
  Tests are the executable spec for domain behaviour.
- **Domain-specific assertions required.** Tests must assert domain semantics, not just
  "function returned without error" or "output is non-empty". A test that only checks
  that code runs is not a passing test for a slice — it is a placeholder. Flag it as
  `@pytest.mark.stub` until real assertions are added.
- **Test naming:** `test_<behaviour>_<condition>`. e.g. `test_parse_frontmatter_missing_claim_id_raises`,
  `test_emit_assumption_writes_visible_flag`. Describe what is expected, not what the
  code is called.
- **Test location:** `tests/` directory mirroring `src/caramel/` structure. No colocated
  test files.
- **Test data / fixtures:** in `tests/fixtures/`. Factories or builder helpers preferred
  over large inline dict literals. Domain-realistic data (realistic claim text, realistic
  FINDINGS-SPEC frontmatter) preferred over `"foo"` placeholders.
- **Mocks:** mock at the I/O boundary — LLM adapter, filesystem, external API calls. Do
  not mock internal domain logic. Do not mock `pathlib.Path` or `os` unless unavoidable.
- **Coverage target:** _TBD — Architect sets threshold at Stage 04._ Default intention:
  all public domain-core functions covered; adapter shims covered with integration tests
  that hit a real Ollama or a recorded response fixture.
- **Flaky tests:** fix or delete. Do not `@pytest.mark.skip` without an expiry note.
  Do not retry on failure to mask flakiness.
- **What "tests pass" means:** all unit + integration tests green, no skipped tests
  without an explicit reason logged in the test file, no new lint errors, no new type
  errors.

## Commit messages

Format (conventional commits — matches the existing git log style):

```
<type>(<scope>): <imperative summary under 72 chars>

<Optional body: why, not what. Wrap at 72 chars.>

<Optional footers: Refs slice S0N, Closes #123>
```

**Types:** `feat`, `fix`, `refactor`, `test`, `docs`, `chore`, `build`.
**Scope:** the slice ID (e.g. `S01`) or module name (e.g. `knowledge`, `cli`, `conventions`).

Examples from this project:
- `docs(conventions): Stage 02 codebase discovery — standards triad (greenfield)`
- `feat(knowledge): parse FINDINGS-SPEC frontmatter from markdown`
- `test(knowledge): add domain-semantic assertions for claim citation check`
- `chore(deps): pin pytest to 8.x in tech-stack.md`

Rules:
- Imperative mood in summary ("add", not "added" or "adding").
- No period at end of summary line.
- Body explains WHY, not WHAT.
- Co-author line required when an AI agent wrote the commit:
  `Co-Authored-By: Claude Opus 4.8 <noreply@anthropic.com>`

## Branching

- **Model: trunk-based on `master`.** Short-lived feature branches merged within a day or
  two. No long-running feature branches. _TBD — Architect confirms if GitHub Flow or
  direct-to-master is preferred at Stage 04._
- **Branch names:** `slice/S<NN>-<short-name>` for pipeline slices, e.g.
  `slice/S01-knowledge-parser`. `fix/<short-name>` for hotfixes.
- **Merge requirements:** passing tests + lint + type-check (CI gate, once configured).
  Reviewer cluster green (code + security review per slice).
- **No force-push to `master`.** Revert commits instead.

## Dependencies

- **Adding a new dependency:** requires updating `tech-stack.md` in the same commit.
  License must be compatible with Apache-2.0.
- **Removing a dependency:** must also remove all imports in the same commit; reviewer
  enforces no dangling references.
- **Never use a dependency whose last release is > 2 years old** without an explicit note
  in `tech-stack.md` explaining why it is still the right choice.
- **No transitive-only pins** in the lockfile as direct dependencies. If you need it,
  declare it.

## Documentation

- **Code is the primary doc.** Names, types, and tests carry meaning first. Prose fills
  gaps only.
- **Public API docstrings.** Every exported function/class has a 1–3 line docstring:
  what it does, non-obvious constraints, error modes. See `code-style.md`.
- **README at project root.** Must answer: what it is, how to run, how to test, where
  the specs live. No marketing prose.
- **ADRs for decisions.** `docs/adr/NNNN-title.md`. Per-slice summaries in
  `specs/[feature]/slices/[N]/handoff.md`. Do not conflate them.
- **Stale docs are deleted, not left "for later".**

## What "done" means for a step

All of the following, or the step is not done:

1. All sub-tasks in `step-spec.md` committed.
2. Eval criteria listed in the step-spec pass (per `eval-spec.md`).
3. Test suite is green. No skipped tests without an explicit reason logged.
4. Domain-specific assertions present — not just compile/run checks.
5. No new lint errors.
6. No new type errors.
7. `handoff.md` written by the Handoff-Writer subagent.

If any of these fail, the step returns to the Coder via Stage 08's block path.

## Things never to do

- Never use `--no-verify`, `--no-gpg-sign`, or equivalent hook-bypass flags.
- Never run destructive git operations (`reset --hard`, `push --force`, `branch -D`)
  without explicit user approval.
- Never commit secrets (API keys, `.env` contents, credentials).
- Never introduce a feature flag for backwards compatibility inside a single release.
- Never leave `_removed`, `deprecated:`, or commented-out code blocks.
- Never call an LLM provider SDK directly — always use the abstraction layer.
- Never add a database, vector DB, or graph DB without a constitution revision.
- Never make a paid external service a required dependency of the core.
