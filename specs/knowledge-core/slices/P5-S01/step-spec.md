# Step Spec: P5-S01 — FINDINGS-SPEC v0.3 delta: source reliability + temporal scope

_Phase P5 · Rigor: max · 2026-07-05_

## Outcome
The Source schema gains a `reliability:` block and the Finding schema gains `scope:` +
`valid_from`/`valid_to`, per `gap-filling.md §Source reliability` and the 2026-07-05 operator
decision (`current-decisions.md §0b.3`). `caramel validate` enforces, deterministically and
offline:

1. **Tier from a closed enum.** A source's `reliability.tier` must be one of the seven tiers;
   an unknown tier is rejected (`reliability_tier_invalid`).
2. **Confidence capped by the weakest load-bearing source.** A finding's stored `confidence`
   may not exceed the cap of the lowest-tier source it directly cites
   (`confidence_exceeds_source_reliability`). This extends "derive, never self-report"
   (`confidence.py`) to source quality: an uncorroborated source cannot license `high`.
3. **Single weak source is flagged, never laundered.** A finding resting on a single
   `community`/`uncorroborated` source with no `corroborated_by` surfaces a `review_required`
   warning (advisory, mirrors the S05 difficult-source pattern) — the honest flag the operator
   requires so weak sourcing stays visible through packet, verdict, and report.

No network, no LLM. Backward compatible: a source with **no** `reliability` block contributes no
cap and no warning, so every existing golden (G-01..G-13) and R-01 stays byte-identical.

## Schema delta (FINDINGS-SPEC v0.2 → v0.3)
- **`Source.reliability`** (optional `Reliability`): `tier` (required, `ReliabilityTier` enum),
  `corroborated_by: list[str]` (independent sources stating the same fact; default `[]`),
  `rationale: str | None` (one line: why this tier).
- **`ReliabilityTier`** enum (most → least reliable): `primary_vendor`, `standard_body`,
  `peer_reviewed`, `reputable_secondary`, `expert_attestation`, `community`, `uncorroborated`.
- **`Finding.scope`** (optional `Scope`): `device_family: str | None`,
  `silicon_revisions: list[str]` (default `[]`), `condition: str | None`. Shape piloted on
  F-same70-029..034.
- **`Finding.valid_from` / `Finding.valid_to`** (`str | None`): temporal validity period
  (`gap-filling.md §Temporal validity`). Distinct from `supersedes` (a replacement event).

## Confidence cap table (`reliability.py`)
Strong primary/peer-reviewed tiers license `high`; everything weaker caps at `medium` and, when
uncorroborated/community and alone, also flags. Rationale documented in-module.

    primary_vendor | standard_body | peer_reviewed        -> high
    reputable_secondary | expert_attestation |
    community | uncorroborated                            -> medium   (community/uncorroborated: + warning when single)

The cap is applied per **weakest** directly-cited source (a chain is only as strong as its
weakest link). Synthesis findings (no `supported_by`) inherit weakness transitively through the
existing synthesis floor + parent caps, so S01 scopes the cap to direct evidence (YAGNI).

## Eval
- E-P5-01.1 `test_source_tier_from_closed_enum` — good tier constructs; unknown tier raises.
- E-P5-01.2 `test_confidence_capped_by_uncorroborated_source` — stored `high` + uncorroborated
  cited source ⇒ `confidence_exceeds_source_reliability`.
- E-P5-01.3 `test_strong_tier_permits_high_confidence` — `primary_vendor` source + `high` ⇒ no cap error.
- E-P5-01.4 `test_single_weak_source_surfaces_review_required` — lone `community` source, no
  corroboration ⇒ `review_required` warning.
- E-P5-01.5 `test_corroborated_weak_source_no_warning` — `uncorroborated` but `corroborated_by`
  non-empty ⇒ no warning (cap still applies).
- E-P5-01.6 `test_scope_and_validity_fields_parse` — Finding with `scope` + `valid_from`/`valid_to`
  round-trips; the F-same70-029 scope shape loads.
- E-P5-01.7 `test_source_without_reliability_no_cap_no_warning` — backward compat.
- R-01: full existing suite (131 tests, G-01..G-13) stays green.

## Design — files
- `src/caramel/model.py`: `ReliabilityTier`, `Reliability`, `Scope`; `Source.reliability`;
  `Finding.scope`/`valid_from`/`valid_to`.
- `src/caramel/reliability.py` (new): `tier_confidence_cap`, `check_reliability(finding,
  sources_dir) -> tuple[errors, warnings]`. Loads only the cited sources' frontmatter (excerpt.py
  pattern); reads `reliability` declaratively; never parses the underlying document.
- `src/caramel/validate.py`: wire `check_reliability` errors into `errors`, warnings into `warnings`.
- `tests/test_reliability.py`, `tests/fixtures/sources/S-vendor.md`, `S-forum.md`,
  `tests/fixtures/F-scope-temporal.md`.

## Scope guards
Schema + gate only; no document parsing, no network. Tier cap is a validator concern; routing
(S02), packet flags, and the report (S08) consume the same fields downstream. No change to the
confidence derivation ladder itself — the cap is an additional, independent ceiling.
