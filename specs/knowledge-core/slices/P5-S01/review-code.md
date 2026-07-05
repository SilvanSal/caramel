# Code Review — P5-S01

_Code-Reviewer · 2026-07-05 · max (adversarial)_

**PASS** (1 advisory). Schema delta is additive and backward-compatible: `Source.reliability`,
`Finding.scope`/`valid_from`/`valid_to` are all optional with safe defaults, so every pre-v0.3
finding and source constructs unchanged (144/144 green, G-01..G-13 + R-01 stable). `ReliabilityTier`
is a closed `str, Enum` — an unknown tier raises at `Source` construction (E-P5-01.1) and is
reported as `reliability_tier_invalid` when `check_reliability` reads a cited source's raw block.

Cap logic is deterministic and pure over local files: weakest cited tier drives the cap
(`min` over a fixed order map — order-independent), stored confidence above the cap →
`confidence_exceeds_source_reliability`, matching the "derive, never self-report" precedent in
`confidence.py`. A `None` confidence or a source with no reliability block contributes nothing
(the backward-compat path, E-P5-01.7). The lone-weak warning is correctly gated on
`len(supported_by) == 1` AND no `corroborated_by`, so two independent weak sources do not trip it
(E-P5-01.5, `test_two_weak_sources_are_not_single`).

**Advisory:** the cap is scoped to a finding's **direct** `supported_by`; a synthesis's transitive
weak ancestry is covered indirectly by the existing synthesis floor + the parents' own caps, not
re-derived here. Documented in the module + step-spec as a deliberate YAGNI boundary; revisit only
if a synthesis is shown to launder a weak grandparent. Non-blocking.
