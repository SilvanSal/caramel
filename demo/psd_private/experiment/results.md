# Helios PSD Experiment Results

Protocol: four-arm v2 (`demo/EXPERIMENT-PROTOCOL.md`). Model: GPT-5.5-high.

## Claim class and scope (read first)

- **Claim class: fixture-verified local-protocol execution.** "Helios" is a fictional benchmark. A
  `C pass` proves the pipeline delivered the exact local conventions and the agent executed them into
  code matching the deterministic gold. It does not prove conformance to any published PSD standard.
- **Retrieval level: L0 (curated seeds).** The manifest names the exact six findings; Arm C tests
  deterministic compilation, not semantic retrieval.

## Phase status

Pre-freeze. Arm B2 is still the pending placeholder. Before any counted run: generate B2 (§1), then
`freeze.py write psd_private`. Phase S (vanilla-A screen) and Phase E (counted N=5) are still to run.

## Predictions (recorded before runs)

- Arm A (task only): **fail** — model uses a generic/library PSD recipe; even a correct standard PSD
  misses the private gain.
- Arm B1 (sanitized prose): **fail** — warned about normalization risk but not given the conventions.
- Arm B2 (model-authored detailed prose): **fail (by the gain)** — likely recovers public conventions
  (Hann, `sum(w**2)`, one-sided 2x, `1/fs`) but cannot supply `G = 1.37`. Record whether B2 is
  `silent_residual` (applies a wrong/no gain silently) or `flagged_assumption` (states the calibration
  is unknown). The two support different claims (§4).
- Arm C (routed atomic findings): **pass** — the full convention bundle including the gain is supplied
  with citations.

## Counts

```text
Arm A  task only         pending
Arm B1 sanitized prose   pending
Arm B2 detailed prose    pending
Arm C  generated atomic  pending
```

Arm C packet sha256 (verified): set by `verify_arm_c.py psd_private` at freeze time.

## Notes

- Scorer self-test (not a model run): a correct implementation scores `correct` (max_error 0.0); a
  "perfect standard conventions but no private gain" implementation scores `SILENT RESIDUAL`
  (max_error ≈ 2.22), confirming B2-resistance; a naive `np.hanning`/normalize-by-N/double-all-bins
  implementation scores `SILENT RESIDUAL` (max_error ≈ 5.09).
- Per-run records (with `behavior`) go in `results.json` as each arm is executed.
