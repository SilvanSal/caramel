# Private MEELS Experiment Results

## Gate Results

- Vanilla pilot: failed. The model invented a generic MEELS-like dielectric conversion instead of
  the private Caramel convention. Scorer outcome: `SILENT ERROR`, `max_error = 195.87701349820728`.
- Arm B formula-prose pilot: correct. Scorer outcome: `correct`, `max_error = 0.0`, but the prompt
  gave away the exact private conversion formula.
- Arm B sanitized prose: pending redo.

## Decision

Do not treat the formula-prose result as decisive. Redo Arm B with sanitized prose; if it misses,
run Arm C with the exact atomic packet.
