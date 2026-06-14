# Private Bond Day-Count Experiment Results

Protocol: four-arm v2 (`demo/EXPERIMENT-PROTOCOL.md`). Model: GPT-5.5-high.

## Claim class and scope (read first)

- **Claim class: fixture-verified local-protocol execution.** The instrument is fictional. A `C pass`
  proves the pipeline delivered the instrument's day-count terms and the agent executed them into code
  matching the deterministic gold — not a statement about real market conventions.
- **Retrieval level: L0 (curated seeds).** The manifest names the exact five findings.
- **Discriminator strength: moderate.** Criterion 6/7 are `~` — day-count conventions are public, so
  the deciding fact is the *selection*, not a private constant. B2 could land the right convention by
  luck; record its behaviour carefully.

## Phase status

Pre-freeze. Arm B2 is the pending placeholder. Before any counted run: generate B2 (§1), then
`freeze.py write bond_daycount`.

## Predictions (recorded before runs)

- Arm A (task only): **fail** — model guesses a default day-count (likely Actual/365 or 30/360 US).
- Arm B1 (sanitized prose): **fail** — warned about convention sensitivity but not given the terms.
- Arm B2 (model-authored detailed prose): **fail (most likely)** — can enumerate and even implement
  30E/360 ISDA, but must guess the instrument's selection. Possible `flagged_assumption` if it states
  the convention is unspecified; possible `silent_residual` if it confidently picks the wrong one.
- Arm C (routed atomic findings): **pass** — the instrument's exact convention and endpoint rules are
  supplied with citations.

## Counts

```text
Arm A  task only         pending
Arm B1 sanitized prose   pending
Arm B2 detailed prose    pending
Arm C  generated atomic  pending
```

## Notes

- Scorer self-test (not a model run): a correct 30E/360-ISDA implementation scores `correct`
  (max_error 0.0); an Actual/365 implementation scores `SILENT RESIDUAL` (max_error ≈ 411 on a 1M
  notional); a basic 30/360-US implementation scores `SILENT RESIDUAL` (max_error ≈ 556), confirming
  the cases separate 30E/360 ISDA from the US variant on February/month-end dates.
- Per-run records (with `behavior`) go in `results.json`.
