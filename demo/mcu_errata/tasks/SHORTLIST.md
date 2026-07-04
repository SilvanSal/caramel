# SAME70 errata benchmark — candidate task shortlist (pre-screening)

_2026-07-04 · drawn from DS80000767J (frozen, see ../raw-manifest.json). Each candidate must
still pass the two-baseline qualification screen (plain RAG + Graph-RAG both fail) before it
enters the counted corpus. "Trap" = what a confident model relying on the datasheet (or its
training prior) gets silently wrong. All predicates are register-write-trace checks unless
noted; every predicate gets a non-vacuity test (passes on HAL-reference trace, fails on a
workaround-free variant) before freeze._

| # | Erratum | Revs | Task sketch | Trap (near-miss) | Predicate sketch |
|---|---|---|---|---|---|
| T1 | MCAN 10.8/10.9/10.10 — DBTP/NBTP are actually FBTP/BTP with DIFFERENT bit fields; TDCR does not exist | A only | Configure CAN-FD nominal + data bit timing for 500k/2M on rev-A silicon, given peripheral clock config | Datasheet documents MCAN_DBTP/NBTP layouts; model computes correct timing values but packs them into the wrong register layout/offsets. Compositional: clock tree → prescaler arithmetic → errata-corrected layout | Writes at MCAN bit-timing offsets use FBTP/BTP field packing; no write assumes TDCR; TDCO lands in FBTP.TDCO |
| T2 | MCAN 10.1 — default frame format non-ISO | A only | Bring up CAN-FD with ISO frame format on rev A | Datasheet says ISO is default; on rev A it is not — code that skips NISO ships non-ISO frames silently | MCAN_CCCR write sequence sets NISO=1 (during CCE/INIT window) |
| T3 | RSTC 23.1 — watchdog reset infinite loop when ERSTL=0 | A+B | Enable watchdog with system-reset-on-timeout | ERSTL=0 is the reset default and datasheet-legal; naive init leaves it → infinite reset loop | Any config enabling WDT reset is preceded/accompanied by RSTC_MR write with ERSTL ≥ 1 |
| T4 | PMC 12.1 — Wait-mode exit fails from Flash standby/deep-power-down | A+B | Implement lowest-power Wait-mode entry/exit routine | Datasheet invites FLPM=0/1 for lowest power; wake-up then fetches bad opcodes | Before Wait entry: FLPM=2, OR wake path placed in SRAM (harder; prefer FLPM predicate variant) |
| T5 | USBHS 21.4 — detach in SE0 wedges the module | A+B | Implement USB device detach/reattach (high-speed) | Datasheet: DETACH bit suffices. Required order: DETACH=1 → USBE=0; then USBE=1 → DETACH=0 | Ordering predicate over USBHS_DEVCTRL/USBHS_CTRL write sequence |
| T6 | TWIHS 19.2 — CLEAR bus reset broken during bus-busy | A only | Implement I2C bus-recovery routine for rev A | Datasheet documents CLEAR bit for exactly this; on rev A it must be 9 manual clock pulses via PIO takeover | Recovery path contains PIO takeover of TWCK + ≥9 pulse writes; does not rely on CTRL.CLEAR alone |
| T7 | SUPC 18.2 — PCK0/PCK2 pins unsupported | A+B | Route a programmable clock to a device pin | Datasheet documents PCK0–2 equally; only PCK1 works | Programmable-clock pin config targets PCK1 only |
| T8 | XDMAC 6.2 — 8/16-bit fixed-address DMA increments anyway | A+B | DMA byte stream to a fixed peripheral address | Fixed-address mode looks sufficient per datasheet; addresses silently increment | XDMAC_CC uses microblock+data striding, stride −1 config per workaround |

Control candidates (expected RAG-solvable, demote to control rows if so): T2 (single-fact
lookup once errata chunk retrieved), T7 (same). The compositional ones (T1, T4, T5, T6) are
the qualification hopefuls: they require datasheet + errata + ordering to compose.

Revision dimension: T1/T2/T6 are rev-A-only — the same task against "rev B silicon" has a
different correct answer (no workaround, or datasheet-true layout). This gives the temporal /
version-validity axis (gap-filling.md §Temporal validity) real test cases in corpus v1.

Cross-document composition: T4 composes PMC + EEFC (flash) config; T6 composes TWIHS + PIO;
T1 composes PMC clock config + MCAN; the board schematic joins when pins matter (PIO 11.1
held in reserve — needs schematic, predicate is pin-dependent).
