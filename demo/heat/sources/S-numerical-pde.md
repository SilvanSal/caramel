---
id: S-numerical-pde
citation: "Standard finite-difference numerical-methods reference: von Neumann stability of explicit schemes for parabolic PDEs."
integrity: green
source_format: html
extraction_confidence: high
human_checked: true
---

<!-- passage: heat2d -->
For the explicit forward-time centred-space (FTCS) scheme applied to the 2D heat equation on a
uniform grid with spacing dx = dy = h, von Neumann analysis gives the stability condition
alpha*dt*(1/dx^2 + 1/dy^2) <= 1/2, i.e. with dx = dy the diffusion number r = alpha*dt/h^2 must
satisfy r <= 1/4. In d spatial dimensions the bound is r <= 1/(2d).
<!-- /passage -->

<!-- passage: heat1d -->
For the 1D heat equation the explicit FTCS scheme is stable iff r = alpha*dt/dx^2 <= 1/2. This 1D
bound does NOT carry over to higher dimensions: the stable timestep shrinks as the dimension grows.
<!-- /passage -->

<!-- passage: advection -->
The Courant-Friedrichs-Lewy condition for explicit advection schemes, Courant number C = u*dt/dx <= 1,
is a hyperbolic-equation result and must not be confused with the parabolic (diffusion) stability limit.
<!-- /passage -->
