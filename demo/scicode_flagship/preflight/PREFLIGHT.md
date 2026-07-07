# Step 0 — Preflight record (F0 SciCode flagship)

_Run 2026-07-07, branch `slice/f0-scicode-flagship`. Gate: any failure fixed BEFORE corpus work._

## Environment

- Python 3.13.5, project `.venv`.
- Benchmark deps installed (eval-tier, not core — kept out of `pyproject.toml` per tech-stack.md
  "Benchmark / eval / observability tooling"): `env-freeze.txt` pins the exact versions.
  Key rows: `h5py==3.16.0 · numpy==2.5.1 · scipy==1.18.0 · sympy==1.14.0 · matplotlib==3.11.0`.
  `sympy`/`matplotlib` added so SciCode dependency blocks that import them run instead of crashing.

## Check 1 — h5py imports in the project venv

PASS. `import h5py, numpy, scipy` succeeds in `.venv`.

## Check 2 — test_data.h5 loader re-verifies against recorded gold

PASS, **137/137**. `demo/scicode_screen/targets.py` cross-checks h5 numeric targets against
gold-recomputed targets on the validation split (which ships gold). Matches the recorded
"loader verified 137/137" (EXPERIMENT-INSIGHTS §2026-06-14 later). `test_data.h5` is the local
1,049,345,865-byte file already present under `demo/scicode_screen/eval_data/`; NOT re-downloaded.

## Check 3 — historical screening outputs re-score bit-identically

`preflight/rescore_check.py` re-runs the exact `demo/scicode_screen` scorer (`score()`,
`load_targets()`, `fetch_test_rows()`) over every saved candidate `.py` in `runs_test/` and
compares `(outcome, detail)` to the recorded `screen_test.json` / `screen_test_bg.json`.

- **Overall: 84/86 bit-identical.**
- **Flagship-relevant: 12/12 bit-identical** — all six target problems in both conditions:
  - vanilla silent_residual: `Reflection_spectra_DBR_39.1` (ok=0 wrong=3), `GaAlAs_21.1`
    (ok=0 wrong=3), `Multiparticle_optical_tweezer_32.1` (ok=1 wrong=2),
    `Schrodinger_DFT_SCF_12.1` (ok=0 wrong=3), and controls `Lanczos_5.1` (ok=2 wrong=1),
    `SUPG_54.1` (ok=2 wrong=1);
  - `_bg` (SciCode background): the three headline problems + `GaAlAs_21.1` all → `correct`;
    both controls stay `silent_residual` (background does not rescue reasoning-bound problems).
- **2 non-target divergences (benign, documented):** `Gaussian_Beam_Focus_2.1` and
  `Gaussian_Beam_Intensity_28.1`. Recorded outcome was `crash` from
  `ImportError: cannot import name 'simps' from scipy.integrate`; fresh scipy 1.18 + the harness
  `_compat_shim` (aliases `simps→simpson`) now lets the code run and produce a wrong answer
  (`silent_residual`). This is the shim working as designed — an import-crash becomes a scored
  wrong answer — i.e. strictly better behaviour, not a scorer regression. Neither is a flagship
  problem. Reproducing the exact recorded crash would require pinning an older scipy (reproducing
  a removed-symbol bug); not done.

## Check 4 — subject API is live (uncounted smoke)

PASS. One uncounted `deepseek-v4-pro` call via the counted-run code path returned cleanly
(`model=deepseek-v4-pro`, reply `PONG`, usage reported). Key present in `.env`. This is a smoke
call, not a subject call on any problem, and is excluded from the 70-call authorization budget.

## Verdict

Preflight green for the flagship's needs. Proceed to Step 1 (task-blind corpora + packets).
