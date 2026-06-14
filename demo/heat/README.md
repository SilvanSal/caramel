# Five-minute demo - 2D heat-equation FTCS stability limit

Built 2026-06-14 as the stronger Phase-0 discriminator after the Ising trap proved too famous.

## Why this trap is better

The exact 2D Ising critical temperature is widely memorized. The 2D explicit-FTCS heat-equation
stability limit is less headline-famous, but the wrong defaults are extremely plausible:

- `r <= 1/2` is correct for the 1D heat equation.
- `C <= 1` is familiar from advection-style CFL reasoning.
- The 2D square-grid heat equation instead needs `r <= 1/4`.

That makes this a genuine silent residual: code runs, the answer looks numerically sane, and the
bug is a dimension-factor mistake.

## Corpus

- `sources/S-numerical-pde.md`: local source passages for 2D heat, 1D heat, and advection-CFL
  disambiguation.
- `findings/F-heat2d-ftcs-stability.md`: exact invariant, `r <= 1/4`.
- `findings/F-heat1d-limit-not-2d.md`: constraint rejecting the 1D `1/2` default.
- `findings/F-advection-cfl-not-diffusion.md`: constraint rejecting the advection `1.0` default.
- `manifests/heat-slice.md`: slice for routed context.
- `experiment/`: A/B/C Phase-0 harness and deterministic scorer.

## Quick checks

```bash
.venv/Scripts/caramel.exe validate --sources-dir demo/heat/sources demo/heat/findings/F-heat2d-ftcs-stability.md
.venv/Scripts/python.exe demo/heat/experiment/build_packet.py
.venv/Scripts/python.exe demo/heat/experiment/score.py demo/heat/code/stability.py
```

The first gate is a one-shot vanilla pilot, but only in a technically no-web/no-tool environment
or with an auditable transcript proving no lookup occurred. If a controlled task-only agent gets
the correct `0.25`, stop: the trap is not discriminating enough for that model. If it misses,
continue to fresh-agent repeated runs:

```text
Arm A: task only
Arm B: task + prose briefing
Arm C: task + routed, cited atomic findings
```

Measure silent-error rate by arm.

If that control is unavailable, move to a private/local-only trap whose answer is not retrievable
from the public internet.
