# Private Thermostat Experiment Results

## Gate Results

- Vanilla pilot: failed. It used the common `0.5*sum(v_i^2)` kinetic-energy convention.
- Arm B sanitized prose pilot: correct. Scorer outcome: `correct`, `max_error = 0.0`.

## Decision

Skip Arm C for this candidate. Sanitized prose was enough to infer the private update order and
kinetic-energy convention.
