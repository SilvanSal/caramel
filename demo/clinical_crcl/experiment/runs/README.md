# Clinical CrCl runs

One file per model run, named `arm-<A|B1|B2|C>-<n>.py`, each containing the candidate
implementation of `meridian_crcl` produced under that arm's context. Score with:

```text
uv run python demo/clinical_crcl/experiment/score.py demo/clinical_crcl/experiment/runs/arm-C-1.py
```

Record each run's outcome, max_error, prompt-class, and (for Arm C) packet sha256 in
`../results.json`. Pending: model runs not yet executed.
