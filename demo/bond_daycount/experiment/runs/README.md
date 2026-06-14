# Private bond day-count runs

One file per model run, named `arm-<A|B1|B2|C>-<n>.py` (Phase E) or `screen-arm-A-<n>.py` (Phase S,
never counted), each defining `accrued_interest`. Score with:

```text
uv run python demo/bond_daycount/experiment/score.py demo/bond_daycount/experiment/runs/arm-C-1.py
```

Record each run's outcome, `behavior`, max_error, prompt-class, and (Arm C) packet sha256 in
`../results.json`. Pending: model runs not yet executed.
