# CARAMEL Context

_Rendered by the SciCode apply pass (build_apply.py): the bound claims and their verbatim evidence, synthesized once into a worked, cited implementation recipe. No finding ids._

## Coverage

coverage: complete

coverage_note: The bound claims determine the computation; no unsourced value was needed.

## Worked Recipe

Compute the coefficient function f(r) = l(l+1)/r^2 - 2*energy - 2/r (in atomic units, Z=1) on a given radial grid.

1. Interpret the inputs: 'energy' is the eigenvalue E (in atomic units), 'l' is the angular momentum quantum number (non-negative integer), and 'r_grid' is a 1D array of radial coordinates r (in atomic units). We take Z=1 as specified in the task.  -- cite: [task]
2. From S-001#p3, the general form of f(r) is f(r) = l(l+1)/r^2 - (2m/hbar^2)*(E - V(r)).  -- cite: [S-001#p3]
3. From S-002#p3, the Coulomb potential in SI units is V(r) = -Z*e^2/(4*pi*epsilon_0*r).  -- cite: [S-002#p3]
4. Switch to atomic units. According to S-002#p2, the factor 2m/hbar^2 becomes 2 in atomic units.  -- cite: [S-002#p2]
5. According to S-002#p4, in atomic units the potential simplifies to V(r) = -Z/r.  -- cite: [S-002#p4]
6. The task instructs to use Z=1. Therefore V(r) = -1/r, as confirmed by S-002#p6.  -- cite: [S-002#p6, task]
7. Substitute V(r) = -1/r and 2m/hbar^2 -> 2 into the expression from S-001#p3 to get the coefficient in atomic units for Z=1: f(r) = l(l+1)/r^2 - 2*(E - (-1/r)) = l(l+1)/r^2 - 2*E - 2/r. This final form matches S-002#p5 with Z=1.  -- cite: [S-001#p3, S-002#p5]
   - derived -2/r term from [V(r) = -1/r, 2*(E - V(r))] -- Expanding: -2*(E - (-1/r)) = -2*E - 2/r
8. Compute the array f_r element-wise for each r in r_grid using the formula f(r) = l(l+1)/r^2 - 2*energy - 2/r. Return f_r as a 1D array of floats.  -- cite: [S-002#p5, task]

## Delivered Evidence Spans

### S-001#p4

```
The term l(l+1)/r^2 is the centrifugal (angular-momentum) barrier; E is the energy eigenvalue and
V(r) is the potential energy.
```

### S-002#p2

```
In these units the factor 2m/hbar^2 that multiplies the
energy term becomes simply 2.
```

### S-002#p4

```
which in atomic units reduces to V(r) = -Z/r.
```

### S-002#p6

```
For the hydrogen atom Z = 1, so V(r) = -1/r
```

### S-001#p1

```
substituting the reduced radial function u(r) = r * R(r) turns the
radial Schrodinger equation into a one-dimensional second-order ordinary differential equation for
u(r)
```

### S-001#p2

```
u''(r) = [ l(l+1)/r^2 - (2m/hbar^2) * (E - V(r)) ] * u(r).
```

### S-001#p3

```
Hence the equation has the form u''(r) = f(r) u(r) with the coefficient function

    f(r) = l(l+1)/r^2 - (2m/hbar^2) * (E - V(r)).
```

### S-002#p3

```
For a hydrogen-like atom of nuclear charge Z the potential energy is the attractive Coulomb
potential

    V(r) = - Z * e^2 / (4*pi*epsilon_0 * r)
```

### S-002#p5

```
Substituting this into the reduced radial equation and
using atomic units, the coefficient function becomes

    f(r) = l(l+1)/r^2 - 2 * (E - V(r)) = l(l+1)/r^2 - 2*E - 2*Z/r
```

## Cite or Flag

Every formula, convention, and numeric constant in the recipe above is either cited to a reference locator or flagged as an explicit ASSUMPTION. Keep those citations in your code comments. Any value not supplied by a cited claim, the delivered evidence spans, or the task is flagged above -- do not silently choose one.
