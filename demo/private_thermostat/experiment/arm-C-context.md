# Arm C - routed atomic findings (cite-or-flag packet)

(Give the agent task.md + the verified claims below. Each is source-cited.)

## Verified domain claims for this slice

- [invariant] First thermostat half-kick: xi_half = xi + 0.5*dt*(K(v) - K*)/q using the OLD velocities.  (cite: S-private-thermostat#update)
- [invariant] Private thermostat kinetic energy convention is K(v) = sum_i v_i^2 (no 1/2 factor).  (cite: S-private-thermostat#update)
- [invariant] Velocities are scaled by exp(-dt*xi_half) using the half-updated thermostat variable, not the old xi.  (cite: S-private-thermostat#return)
- [constraint] Second thermostat half-kick: xi_new = xi_half + 0.5*dt*(K(v_new) - K*)/q, using the NEW scaled velocities; returns (v_new, xi_new).  (cite: S-private-thermostat#return)
