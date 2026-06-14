# Arm B1 - sanitized prose briefing (pre-registered, never re-tuned)

(Give the agent task.md + the briefing below.)

> NOTE (audit): the v1 sanitized briefing leaked enough structure that prose alone solved the task
> (a prose ceiling). This v1-superseding B1 is deliberately re-specified to warn about the *risk
> classes* without naming the update order, the half-step structure, or the kinetic-energy factor.

## Background briefing (sanitized prose)

Scalar-thermostat substeps are sensitive to two conventions that do not change the output's shape:
the exact definition of the kinetic-energy quantity the thermostat drives toward its target, and the
ordering of the thermostat and velocity updates within the substep. Different but plausible choices
all return a velocity list and an updated thermostat scalar, so a wrong convention runs and looks
reasonable while diverging numerically.

Do not assume a single textbook form. Preserve whatever the benchmark specifies for the kinetic-energy
definition and the update ordering rather than substituting a more familiar convention.
