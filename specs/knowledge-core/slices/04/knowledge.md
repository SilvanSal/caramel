# Knowledge: Slice S04 — Tier-1 atomicity validator

_Feature: knowledge-core · Slice: S04 · Created: 2026-06-13 · Rigor: standard_

> Step-Researcher output. Everything the Coder needs without reading domain research or prior
> slices' knowledge. Pinned to `tech-stack.md` versions.

## What this slice delivers

A deterministic, offline atomicity check: a `claim` that bundles two independent predicates with
a bare top-level coordinating conjunction is flagged `split-required` and is not `verified`-
eligible. A single-predicate claim — including one whose second quantity appears only as a
*qualifier* — passes.

## The rule (authoritative — design.md §"Atomicity heuristic", RF-017)

> reject bare conjunctions / multiple top-level predicates; require qualifiers
> (unit/threshold/population/method/scope) be present in-claim. Borderline cases flagged
> `split-required`, escalatable to a Tier-3 atomicity judge.

`design.md` `claim` field row: *"one independently-checkable predicate + required qualifiers;
reject bare conjunctions [validator-now]."*

### The conservative heuristic S04 implements

Non-atomic ⟺ the claim contains a **bare top-level coordinating conjunction** (` and `, or `;`)
that joins **two independent predicates**, where a segment is an "independent predicate" iff it
contains its own relational/equality operator from `{= ≈ < > <= >= ≤ ≥}`. **Both** sides of the
conjunction must carry an operator.

Rationale for narrowness (slice-plan S04 "Known risk"): a wrong flag forces a needless split but
does not corrupt the gate. Far worse is flagging a legitimate single predicate. So:

| Claim | Verdict | Why |
|---|---|---|
| `the critical temperature is kT_c/J ≈ 2.269 and the magnetization exponent β = 1/8` | **split-required** | top-level `and`; both sides have an operator (≈, =) |
| `kT_c/J = 2.269 with β = 1/8 as a consequence` | atomic | connector is `with`, not `and`; one predicate + qualifier |
| `The Courant number must be <= 1 for explicit Euler and leapfrog schemes.` | atomic | `and` joins a noun list; only the left side has an operator |
| `The Courant number must be <= 1 for explicit Euler stability.` | atomic | single predicate |

### Out of scope (deferred to Tier-3 atomicity judge, P4)

Detecting two top-level predicates *not* joined by a coordinating conjunction (e.g. comma-spliced
or sentence-juxtaposed predicates). Too false-positive-prone for a Tier-1 deterministic rule.
S04 implements only the conjunction heuristic; the rest escalates to the future judge.

## Existing code this builds on (all real after S01–S03)

- `model.py`: `Finding.claim: str` (required, typed). That is the only field S04 needs.
- `validate.py`: `validate(graph)` already aggregates `check_confidence` (S02) and
  `check_structural` (S03) over each finding node. S04 adds `check_atomicity` to the same loop.
- `build_graph` attaches the typed `Finding` to its node (S02). The CLI prints `result.errors`.

## Implementation notes / gotchas

- **Pure regex on `claim` only.** No I/O, no network — keeps S07's no-network assertion trivially
  true. Compile the two regexes at module scope.
- **Splitting boundary.** Split on a case-insensitive ` and ` **with surrounding spaces** (so
  "stand"/"android"/"band" substrings are never matched) and on `;`. Do **not** treat `with`,
  `for`, `when`, `where`, `as a consequence` as conjunction boundaries — those introduce
  qualifiers, not independent predicates.
- **Operator presence is the predicate signal.** Use a regex alternation
  `(<=|>=|≤|≥|≈|=|<|>)`; order multi-char operators first so a leading `<` in `<=` doesn't matter
  for mere presence detection. Presence on **both** sides → two predicates → flag.
- **Unicode in claims is fine.** Frontmatter YAML `safe_load` reads UTF-8; `≈`/`β` survive. But
  keep the *error string* ASCII (Windows console mojibake) — do not echo the claim text in the
  error; reference the finding id instead.
- **Flag is status-independent.** Unlike S03's `missing_entailment_verdict` (which only bites at
  `verified`), a non-atomic claim is malformed at *any* status — flag it regardless of `status`.
  It is an error (`ok=False`) and keeps the finding out of `verified` eligibility.

## Carried notes (status — not S04's job)

- Difficult-source extraction metadata → **S05** (operator-deferred; re-plan note in S03 handoff).
- `draft`↔`disputed` normalization, `None`-aggregate → `medium` → **S06** gate.
- `evidence_count ge=0`, S01 `_minimal_finding`/import cleanups → when the schema/test_model.py is
  next touched (not S04).

## Test corpus shape

- `tests/test_atomicity.py` — pure unit tests for `is_atomic` (the table above) + `check_atomicity`.
- `tests/fixtures/F-ising-bad-atom.md` — a draft evidence finding (with a `support` entailment so
  only `split-required` fires, not S02/S03 errors) carrying the G-03 two-predicate claim.

## See also

- `specs/knowledge-core/design.md` §"Tier 1" (atomicity heuristic) and `claim` field row
- `specs/knowledge-core/eval-spec.md` E-01.5 and golden case G-03
- RF-2026-06-13-017 (atomic predicate + qualifiers; `verifiable` flag)
