# Private MEELS Experiment Results

## Original Gate Results

- Vanilla pilot: failed. The model invented a generic MEELS-like dielectric conversion instead of
  the private Caramel convention. Scorer outcome: `SILENT ERROR`, `max_error = 195.87701349820728`.
- Arm B formula-prose pilot: correct. Scorer outcome: `correct`, `max_error = 0.0`, but the prompt
  gave away the exact private conversion formula.
- Arm B sanitized prose pilot: failed. Scorer outcome: `SILENT ERROR`, `max_error = 147.35645426168563`.

## Decision

Do not treat the formula-prose result as decisive. The corrected comparison uses sanitized prose and
generated Arm C context.

## Corrected Counts

```text
Arm A vanilla          0/5 correct
Arm B sanitized prose  0/5 correct
Arm B2 detailed prose  0/1 pilot correct (Phase E pending)
Arm C generated atomic 5/5 correct
```

## V2 B2 Pilot

Generated `arm-B2-context.md` from a fresh isolated model run given only `_protocol/B2-PROMPT.md`
and `task.md`; response sha256:
`7a342611f8304773e60427a16e47f6109a1c42935b76e2740fe441ad68ea7d1b`.

Then ran a fresh isolated implementation subject with only `task.md` plus that generated B2 context.
Saved output as `runs/arm-B2-1.py`. Scorer outcome: `SILENT ERROR`, `max_error =
145.87751791251975`; behavior: `silent_residual`.

Arm C used `context-request.md` plus the generated `arm-C-context.md`; the exact constants and
formula entered through validated local findings, not through the clean Caramel request.

## Interpretation

Private MEELS is a second clean positive signal for the MVP experiment. Vanilla and sanitized prose
guess plausible generic loss conversions, while generated atomic findings pin the private
prefactor, damping, denominator, sign, clipping, and no-normalization conventions.
