# Handoff — P5-S01 → P5-S02

_Phase P5 · 2026-07-05 · Rigor: max_

## Delivered
FINDINGS-SPEC **v0.3** schema delta + reliability gate. `model.py` gains `ReliabilityTier` (7-tier
closed enum), `Reliability` (tier/corroborated_by/rationale), `Scope`
(device_family/silicon_revisions/condition); `Source.reliability`, `Finding.scope`/`valid_from`/
`valid_to` — all optional, backward-compatible. New `reliability.py`:
- `tier_confidence_cap(tier) -> ConfidenceLevel` — primary_vendor/standard_body/peer_reviewed →
  `high`; every weaker tier → `medium`.
- `check_reliability(finding, sources_dir) -> (errors, warnings)` — caps stored confidence by the
  **weakest** directly-cited source (`confidence_exceeds_source_reliability`), rejects an unknown
  tier (`reliability_tier_invalid`), and flags a lone uncorroborated/community source
  (`review_required`). Wired into `validate()` (errors + warnings).

**144/144 green** (131 baseline + 13). Deterministic, offline; no-socket budget holds. Reviews PASS.

## Fields S02+ consume (this is the point of the delta)
- **`Finding.scope`** — `device_family`, `silicon_revisions: list[str]` (values like `"A"`, `"B"`,
  `"all"`), `condition` free text. Shape matches the live F-same70-029..034 pilot.
- **`Finding.valid_from`/`valid_to`** — as-of-date routing axis (S02).
- **`Source.reliability.tier`** — packet applicability flag (S02) + report line (S08). The
  `review_required` weak-source warning must propagate into the packet (S02) and report (S08),
  not just `validate`.

## For P5-S02 (scope-aware routing + packet applicability — standard)
- `route`/`packet` take an optional **task scope** (device family, silicon revision, as-of date).
  A finding whose `scope`/validity excludes the task is quarantined with a rendered reason
  ("rev-A only; task targets rev B"). Findings **without** `scope` route exactly as today — assert
  a no-scope corpus renders a **byte-identical** packet to pre-S02 (regression lock).
- Reuse the `adjacent`/quarantine machinery already in `RouteResult` + `render_packet`; scope
  exclusion is a second quarantine reason alongside binding-`adjacent`.
- **Deferred (do NOT write demo/mcu_errata/ — concurrent GRAG-v2 agent):** the plan's "retrofit
  `scope:` onto the original 28 SAME70 findings" is a **live demo-corpus write**. Build the routing
  capability + fixtures in S02; defer the live retrofit alongside D1/D2 until the mcu_errata agent
  is done. Note it in the S02 handoff.

## Carried advisory
- Reliability cap is scoped to **direct** `supported_by`; synthesis transitive weakness is covered
  by the synthesis floor + parent caps, not re-derived. Revisit only with evidence of laundering.

## Next: P5-S02 — scope routing + packet applicability (standard).
