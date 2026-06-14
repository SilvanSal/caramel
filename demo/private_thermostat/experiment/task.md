# Phase-0 private thermostat task

Implement, in Python, a single function:

    def private_thermostat_step(v, xi: float, q: float, dt: float, target_ke: float):

returning one private Caramel scalar-thermostat substep for a list of velocities `v`.

Use only Python's standard library. Return `(v_new, xi_new)`, where `v_new` is a list of floats and
`xi_new` is a float.
