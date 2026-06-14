# Private Thermostat Experiment Results

Protocol: four-arm v2 (`demo/EXPERIMENT-PROTOCOL.md`). Model: GPT-5.5-high.
Role: **NEGATIVE CONTROL** (B2-non-resistant; see README).

## Claim class and scope

- **Claim class: fixture-verified local-protocol execution.** Retrieval level **L0**.
- **Discriminator strength: weak (negative control).** The deciding facts are derivable, not a private
  constant, so prose can supply them.

## v1 history (pre-protocol)

- Vanilla (Arm A) pilot: **failed** — used the textbook `0.5*sum(v_i^2)` kinetic energy.
- Sanitized prose pilot: **passed** (`max_error = 0.0`) — inferred the half-step update and the
  kinetic-energy convention. This is the **prose ceiling** that makes the candidate a negative control.

The v1 sanitized briefing leaked structure; the v2 `arm-B1-context.md` is re-specified to warn about
risk classes only. Even so, B1/B2 are predicted to be solvable.

## Predictions (recorded before runs)

- Arm A (task only): **fail** — textbook kinetic energy / update order.
- Arm B1 (sanitized prose, re-specified): **uncertain** — may still leak enough to pass.
- Arm B2 (model-authored detailed prose): **likely pass** — reversible-thermostat structure is
  derivable from general MD knowledge.
- Arm C (routed atomic findings): **pass** — the exact convention is supplied with citations.

A `B1 pass` or `B2 pass` is the expected, honest outcome: not a discriminator (§7). That is the point.

## Counts

```text
Arm A  task only         pending (v1: fail)
Arm B1 sanitized prose   pending
Arm B2 detailed prose    pending
Arm C  generated atomic  pending
```

## Notes

- Scorer reference (`reference_step`) matches `S-private-thermostat`: `K=sum v_i^2`, first half-kick,
  scale by `exp(-dt*xi_half)`, second half-kick on the new velocities.
- Per-run records (with `behavior`) go in `results.json`.
