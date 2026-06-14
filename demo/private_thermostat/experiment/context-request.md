# Clean Context Request To Caramel

Route the verified context needed to implement the private thermostat substep task in
`demo/private_thermostat/experiment/task.md`.

Target symbol:

```text
private_thermostat_step
```

Domain:

```text
scalar (Nose-Hoover-like) thermostat substep / reversible velocity update
```

Use the private thermostat experiment slice manifest:

```text
demo/private_thermostat/manifests/thermostat-slice.md
```

Do not add the kinetic-energy definition, update order, half-step structure, or expected outputs to
this request. Those must come only from Caramel's routed findings.
