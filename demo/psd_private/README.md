# Private PSD — Helios spectral normalization (MVP discriminator)

Protocol: `demo/EXPERIMENT-PROTOCOL.md` (four-arm v2). Boundary: `demo/ARM-C-PROMPT-BOUNDARY.md`.

> **Synthetic fixture.** "Helios" and its calibration are fictional, invented for this experiment.
> The PSD shape is real DSP; the deciding gain is local and made up on purpose, which is what makes
> the trap non-searchable.

## The trap

`private_psd` returns a one-sided power spectral density. PSD normalization is the single most common
silent bug in DSP, and the Helios convention bundle stacks several:

- **Window normalization** by `U = sum(w**2)` (not `sum(w)**2`, not `N`).
- **Periodic Hann** window `w[n] = 0.5 - 0.5*cos(2*pi*n/N)` (not the symmetric `N-1` form).
- **One-sided factor of 2** on every bin **except DC and (for even N) Nyquist**.
- **Density scaling** by `1/fs`.
- **Private calibration gain** `G = 1.37`.

Each is pinned by a verified finding in `findings/`, sourced to `sources/S-helios-psd.md`. A wrong
convention still returns an array of the right length with plausible numbers — a silent residual.

## Why it is admissible (criteria from EXPERIMENT-PROTOCOL.md §2)

1 non-searchable ✓ (private gain) · 2 unique-answer ✓ · 3 silent ✓ · 4 deterministic gold ✓
(5 cases spanning even/odd N, DC-only, and Nyquist-bearing signals) · 5 convention-sensitive ✓ ·
6 not-famous ✓ (the *bundle* + gain) · 7 B2-resistant ✓ — self-test confirms a "perfect standard
conventions but no gain" impl is still flagged (max_error 2.22).

## Claim ceiling and retrieval level (do not overclaim)

- **Claim class: fixture-verified local-protocol execution** — a pass is evidence about the pipeline,
  not about any published PSD standard. Helios is invented.
- **Retrieval level: L0** — the manifest names the exact findings, so Arm C tests deterministic
  *compilation*, not semantic *retrieval*.

Note on B2: a detailed model briefing may recover every *public* convention here, so the residual is
carried almost entirely by the private gain. Record B2's behaviour carefully — if B2 fails only by
the gain factor, that is a clean B2-resistance demonstration; if B2 explicitly flags "unknown
calibration," that is `flagged_assumption`, not `silent_residual` (see EXPERIMENT-PROTOCOL.md §4).

## Phase workflow (EXPERIMENT-PROTOCOL.md §5)

Phase S (vanilla-A screen) → generate B2 → `freeze.py write psd_private` → Phase E (counted N=5).

## Run

```text
uv run --with numpy python demo/psd_private/experiment/build_packet.py   # (re)generate Arm C packet
uv run python demo/_protocol/verify_arm_c.py psd_private                  # pin Arm C
uv run --with numpy python demo/psd_private/experiment/score.py <impl.py> # score one candidate
```

(The scorer needs NumPy, as the Haldane scorer does; the runner environment provides it.)
