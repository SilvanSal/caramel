# SciCode PSD experiment runs

Counted Phase-E subject outputs are saved here as `arm-A-<n>.py`, `arm-B1-<n>.py`,
`arm-B2-<n>.py`, `arm-C-<n>.py`. Screening runs use a `screen-` prefix and are never counted.
Each counted run is a single-shot, tool-less, fresh-context completion per
`demo/EXPERIMENT-PROTOCOL.md` §6, with a `bundle_sha256` recorded in `results.json`.
