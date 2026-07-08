def f_Schrod(energy, l, r_grid):
        """Compute the coefficient f(r) = l(l+1)/r^2 - 2*energy - 2/r for Z=1 in atomic units."""
        # Formula from S-001#p3 and S-002#p5 with Z=1 (S-002#p6):
        # f(r) = l(l+1)/r^2 - 2*energy - 2/r
        f_r = l * (l + 1) / r_grid**2 - 2.0 * energy - 2.0 / r_grid
        return f_r
