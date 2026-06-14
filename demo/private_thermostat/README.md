# Private thermostat substep — NEGATIVE CONTROL (MVP harness)

Protocol: `demo/EXPERIMENT-PROTOCOL.md` (four-arm v2). Boundary: `demo/ARM-C-PROMPT-BOUNDARY.md`.

> **Synthetic fixture + negative control.** The convention is fictional, and this candidate is kept
> deliberately as a *weak discriminator* to show the protocol is not rigged to always favour Arm C.

## What this is

`private_thermostat_step` performs one scalar (Nose-Hoover-like) thermostat substep. The deciding
facts — a symmetric half-kick / half-scale / half-kick ordering and a kinetic-energy definition
`K(v)=sum_i v_i^2` (no 1/2 factor) — are pinned by findings in `findings/` and routed into Arm C.

## Why it is a negative control, not a flagship

Under the admission criteria (EXPERIMENT-PROTOCOL.md §2) this candidate is **B2-non-resistant**: its
deciding facts are *derivable* from general molecular-dynamics knowledge of reversible thermostats,
not a private constant. The v1 run confirmed the risk: vanilla (Arm A) failed by using the textbook
`0.5*sum(v_i^2)` kinetic energy, but a *sanitized prose* pilot solved it exactly — a **prose ceiling**.

So the prediction is `A fail` but **`B2 (or even B1) may pass`**. That is the honest, useful result:
it demonstrates the harness distinguishes B2-resistant traps (MEELS, clinical CrCl, PSD gain) from
prose/knowledge-soluble ones. Per §7, a `B1 pass` or `B2 pass` here means "not a discriminator," and
that is exactly what this candidate is retained to show.

## Scorecard (criteria from EXPERIMENT-PROTOCOL.md §2)

1 non-searchable ✓ · 2 unique-answer ✓ · 3 silent ✓ · 4 deterministic gold ✓ (3 cases) ·
5 convention-sensitive ✓ · 6 not-famous ✓ · 7 **B2-resistant ✗** → negative control.

## Claim ceiling and retrieval level

- **Claim class: fixture-verified local-protocol execution.**
- **Retrieval level: L0.**

## Run

```text
uv run python demo/private_thermostat/experiment/build_packet.py     # (re)generate Arm C packet
uv run python demo/_protocol/verify_arm_c.py private_thermostat       # pin Arm C
uv run python demo/private_thermostat/experiment/score.py <impl.py>   # score one candidate (stdlib)
```
