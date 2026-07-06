# PageIndex demo-layer install

This directory contains the PageIndex baseline-arm dependency for the
`mcu_errata` experiment layer only. It is intentionally not a Caramel core
dependency.

- Upstream: https://github.com/VectifyAI/PageIndex
- License: MIT
- Pinned commit: `f413c66fee0bfbb7291c389333f9cc1adac68d57`
- Upstream commit date: 2026-07-03T20:20:31+08:00
- Upstream commit subject: `fix: prevent KeyError crash and context exhaustion in TOC processing (#188)`

Install the demo dependencies into an isolated environment when rendering the
PageIndex arm:

```bash
python -m pip install -r demo/mcu_errata/infra/pageindex/requirements-pageindex.txt
```

The renderer expects an operator-supplied LLM key only for LLM-assisted sample
rendering. Tree construction for the extracted `.txt` sources is deterministic
and uses only `demo/mcu_errata/extracted/*.txt`.
