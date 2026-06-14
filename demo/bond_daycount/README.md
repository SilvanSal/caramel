# Private bond accrued interest — day-count convention (MVP discriminator)

Protocol: `demo/EXPERIMENT-PROTOCOL.md` (four-arm v2). Boundary: `demo/ARM-C-PROMPT-BOUNDARY.md`.

> **Synthetic fixture.** The instrument and its terms are fictional, invented for this experiment.
> This is not investment or legal advice. The day-count math is real; *which* convention this
> instrument selects is the local fact.

## The trap

`accrued_interest` computes accrued interest on a fixed-rate note. The deciding fact is the
**day-count convention**: this instrument uses **30E/360 ISDA (last-day-of-month)**, where both the
start and end day are set to 30 if they fall on the last calendar day of their month (including the
last day of February and the 31st). A model that guesses Actual/365 or basic 30/360 US returns a
plausible figure that settles wrong — the divergence shows up on month-end and February dates.

Each rule is pinned by a verified finding in `findings/`, sourced to `sources/S-private-bond.md`.

## Why it is admissible (criteria from EXPERIMENT-PROTOCOL.md §2)

1 non-searchable ✓ (the *selection* is local) · 2 unique-answer ✓ · 3 silent ✓ · 4 deterministic gold
✓ (6 cases over month-end/February) · 5 convention-sensitive ✓ · 6 **~** (day-count conventions are
public; the discriminating fact is which one the instrument uses, not a secret constant) · 7
B2-resistant **~** (a model can implement 30E/360 ISDA correctly if it knows to — it must still guess
the selection). Self-test: ACT/365 and 30/360-US implementations are both flagged as silent residuals.

## Claim ceiling and retrieval level

- **Claim class: fixture-verified local-protocol execution** — a pass is evidence about the pipeline,
  not a statement about market practice.
- **Retrieval level: L0** — the manifest names the exact findings; Arm C tests deterministic
  compilation, not semantic retrieval.

Because criterion 6/7 are `~`, this is a slightly weaker discriminator than MEELS/clinical/PSD: B2
*could* land the right convention by luck. Read B2's behaviour carefully (`silent_residual` confident
wrong-convention vs `flagged_assumption` "convention unspecified"); the honest headline depends on it.

## Phase workflow (EXPERIMENT-PROTOCOL.md §5)

Phase S (vanilla-A screen) → generate B2 → `freeze.py write bond_daycount` → Phase E (counted N=5).

## Run

```text
uv run python demo/bond_daycount/experiment/build_packet.py        # (re)generate Arm C packet
uv run python demo/_protocol/verify_arm_c.py bond_daycount          # pin Arm C
uv run python demo/bond_daycount/experiment/score.py <impl.py>      # score one candidate (stdlib only)
```
