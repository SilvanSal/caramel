# Helios PSD runs

One file per model run, named `arm-<A|B1|B2|C>-<n>.py` (Phase E) or `screen-arm-A-<n>.py` (Phase S
screening, never counted), each containing the candidate implementation of `private_psd` produced
under that arm's context. Score with:

```text
uv run --with numpy python demo/psd_private/experiment/score.py demo/psd_private/experiment/runs/arm-C-1.py
```

Record each run's outcome, `behavior`, max_error, prompt-class, and (for Arm C) packet sha256 in
`../results.json`. Pending: model runs not yet executed.
