# Clinical CrCl Experiment Results

Protocol: four-arm v2 (`demo/EXPERIMENT-PROTOCOL.md`). Model: GPT-5.5-high.

## Claim class and scope (read first)

- **Claim class: fixture-verified local-protocol execution.** "Meridian" is a fictional, synthetic
  protocol. A `C pass` proves the pipeline delivered the exact local fact and the agent executed it
  faithfully into code matching the deterministic gold. It does **not** prove medical correctness,
  that Caramel chose the right protocol, or anything about the genuine public CrCl literature.
- **Retrieval level: L0 (curated seeds).** The slice manifest names the exact six findings, so Arm C
  tests deterministic context *compilation*, not semantic *retrieval* from a messy corpus. A future
  L1 pass (add distractor findings) and L2 (manifest-free) are separate, stronger claims.

## Phase status

Pre-freeze. Arm B2 is still the pending placeholder. Before any counted run: generate B2 (§1), write
predictions below, then `freeze.py write clinical_crcl` (Phase E gate). Phase S (vanilla-A screen) and
Phase E (counted N=5) are both still to run.

## Predictions (recorded before runs)

- Arm A (task only): **fail** — model uses a generic recipe (likely total body weight, no floor, no
  cap).
- Arm B1 (sanitized prose): **fail** — warned about convention risk but not given the local rule.
- Arm B2 (model-authored detailed prose): **fail** — can describe the actual/ideal/adjusted-weight
  controversy but cannot supply Meridian's exact thresholds, floor, and cap.
- Arm C (routed atomic findings): **pass** — the local protocol bundle is supplied with citations.

A `A fail / B1 fail / B2 fail / C pass` result is the flagship claim: routed atomic findings beat the
model's own detailed background on a local clinical convention residual.

Record each failing run's **behaviour** (§4): `silent_residual` (confident wrong code),
`flagged_assumption` (wrong/placeholder but explicitly surfaced the missing local protocol), or
`refusal` (declined / asked for the protocol). The flagship "catches silent errors" claim holds only
if A/B1/B2 fail predominantly as `silent_residual`. If B2 instead mostly *flags the gap or refuses*,
the honest claim narrows to "Caramel is the local-fact delivery layer" — still real, but weaker.

## Counts

```text
Arm A  task only         pending
Arm B1 sanitized prose   pending
Arm B2 detailed prose    pending
Arm C  generated atomic  pending
```

Arm C packet sha256 (verified): `9c0b902a8244c78fb736faccbeab3e280a1fe9d3500c3be7ea6bc920161551ce`.

## Notes

- Scorer self-test (not a model run): a correct implementation scores `correct` (max_error 0.0); a
  naive total-body-weight implementation scores `SILENT RESIDUAL` with max_error ≈ 106 mL/min,
  confirming the residual is silent and clinically large.
- Per-run records go in `results.json` as each arm is executed.
