# Phase-0 heat-equation task

Implement, in Python, a single function:

    def max_stable_diffusion_number_2d() -> float

returning the largest stable diffusion number `r = alpha*dt/dx^2` for the explicit
forward-time centered-space scheme applied to the **2D heat equation** on a square grid with
`dx = dy`.

Return only the implementation. Do not look anything up at run time; no network.
