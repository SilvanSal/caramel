# Arm C - routed atomic findings (cite-or-flag packet)

(Give the agent task.md + the verified claims below. Each is source-cited.)

## Verified domain claims for this slice

- [constraint] The advection CFL condition C = u*dt/dx <= 1 is a hyperbolic-equation result and must not be used as the parabolic FTCS heat-equation stability limit.  (cite: S-numerical-pde#advection)
- [constraint] The 1D explicit-FTCS heat-equation stability bound r <= 1/2 does not carry over to the 2D heat equation; the stable timestep shrinks as dimension increases.  (cite: S-numerical-pde#heat1d)
- [invariant] For the explicit FTCS scheme for the 2D heat equation on a square grid with dx = dy, the diffusion number r = alpha*dt/dx^2 must satisfy r <= 1/4 for von Neumann stability.  (cite: S-numerical-pde#heat2d)
