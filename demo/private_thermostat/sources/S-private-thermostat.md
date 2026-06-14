---
id: S-private-thermostat
citation: "Private Caramel experiment note: reversible scalar thermostat substep."
integrity: green
source_format: other
extraction_confidence: high
human_checked: true
---

<!-- passage: update -->
The private benchmark thermostat substep takes velocities v, scalar thermostat xi, thermostat mass q,
timestep dt, and target kinetic energy K*. Let K(v)=sum_i v_i^2. First compute
xi_half = xi + 0.5*dt*(K(v)-K*)/q. Then scale every velocity by exp(-dt*xi_half). Then recompute
K from the scaled velocities and finish with xi_new = xi_half + 0.5*dt*(K(v_new)-K*)/q.
<!-- /passage -->

<!-- passage: return -->
The function returns the pair (v_new, xi_new). The second thermostat half-kick must use the new
scaled velocities, not the old kinetic energy. Scaling by exp(-dt*xi) instead of exp(-dt*xi_half)
breaks the private benchmark convention.
<!-- /passage -->
