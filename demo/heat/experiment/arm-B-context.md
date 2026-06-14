# Arm B - strong prose briefing

(Give the agent task.md + the briefing below.)

## Background briefing (unstructured prose)

The heat equation is a parabolic PDE and explicit finite-difference schemes require a timestep
small enough to remain stable. The usual nondimensional diffusion number is `r = alpha*dt/dx^2`.
For the 1D heat equation, the classic explicit FTCS stability rule is often written as `r <= 1/2`.
Many finite-difference discussions also mention a Courant-style condition such as a number not
exceeding one, especially when comparing explicit methods. In more than one spatial dimension the
allowed timestep becomes more restrictive, because diffusion acts along each coordinate direction.

Be careful to return the correct limiting value for the 2D square-grid heat equation, not a generic
"explicit method" default.
