# D9 runbook — harness validity fix + clean T8 re-count (tracker §D9)

_2026-07-07. Self-contained brief. Design background: REPORT §2.10 (the D8 "5/5 vs 0/5" headline
this window repairs), results-followup §T8-v7, V6-RUNBOOK.md (the counted protocol this imitates).
This window changes the **harness model, a counted re-run, and the writeup only** — NO packets,
findings, manifests, or predicates. git; read specs/EXECUTION-TRACKER.md first; update §D8 (correction)
and add §D9 when done. Do NOT push (the Fable session reviews before push)._

## Problem (operator-confirmed 2026-07-07)

The D8 same-day PageIndex control scored **0/5**, and REPORT §2.10 built a "5/5 vs 0/5" headline on
it. Four of the five PageIndex failures are **zero-write** runs: the generated code contains the
complete correct erratum workaround (DAM=3 at bits 19:18, destination data stride `0xFFFF`, microblock
stride 0) but opens with a defensive status poll — `while (read32(XDMAC_GS) & 1) {}` or a do-while on
`GS.ST0` — that never exits against the harness stub, so the code hangs **before its first write** and
`predicates/t8.py` mislabels it "fixed-address byte DMA lacks striding workaround". On real hardware a
reset-idle channel reads `GS.STx = 0` and the code proceeds. The same artifact accounts for one of
D2's two PageIndex T8 failures (`pageindex/T8/PAGEINDEX/r4`, zero writes). The "5/5 vs 0/5" reading is
therefore not defensible and must not survive this window.

**Root cause.** `harness/same70_trace.repl` returned `0xFFFFFFFF` on **every** read of every stub
peripheral (documented rationale: "optimistic ready-bit fake so polling init code does not hang").
All-ones is optimistic for a `while (!(REG & DONE))` wait-for-set poll, but it **hangs** a
`while (REG & BUSY)` wait-for-clear poll — exactly the free-channel busy-wait that idiomatic XDMAC
init code opens with. The bug is in the peripheral model, not the subject code and not the predicate.

## The fix — XDMAC idle/done status model (peripheral model only)

Edit `harness/same70_trace.repl`, the `xdmac` stub read path ONLY. Two polled status registers get a
datasheet-consistent idle/done value; every other offset keeps the `0xFFFFFFFF` default. `score.py`
and `predicates/t8.py` are byte-unchanged (pass logic untouched).

| Register | Offset | Modeled read | Datasheet locator (DS60001527J) | Why |
|---|---|---|---|---|
| `XDMAC_GS` Global Status | `0x24` | `0x00000000` | register map p.460; behaviour p.494 ("channel enable permitted if `XDMAC_GS.STx` was read as '0'"), p.451 ("hardware clears `STx` on completion") | Bit `STx` set iff channel x enabled. A reset-idle / free channel reads `STx=0`; a `while (GS & STx)` free-channel wait needs 0 to proceed. |
| `XDMAC_CISx` Channel x Interrupt Status | `0x5C + x*0x40`, x=0..23 | `0x00000001` | register map p.461; `BIS` (End of Block) bit 0, p.451; error bits `RBEIS`/`WBEIS`/`ROIS` = bits 4/5/6 | Zero-latency functional stub: the block transfer is complete with **no bus error**, so `BIS` reads set and the error bits read clear. A `while (!(CIS & BIS))` done-wait exits; the all-ones default would falsely assert the bus-error bits. |

Audit of the four D8 + one D2 zero-write runs: all five hang on the `XDMAC_GS` (`0x24`) busy-wait
before any write. One (`t8v7/.../PAGEINDEX/r3`) additionally polls `CISx` (`0x5C`) for `BIS`, but only
*after* its striding writes (the trace already captures them), so `CIS` modeling affects no verdict; it
is fixed anyway because all-ones on a read-to-clear interrupt-status register is not datasheet-consistent.

**Hashes (Step 1.4 — scorer/harness lineage vs `freeze.lock`).**

| File | pre-fix sha256 | post-fix sha256 | changed? |
|---|---|---|---|
| `harness/same70_trace.repl` | `d2f9c7f5cb5579c114067a82970370120392e9198a614ab8d922496abe6c6fc1` | `6ee0427ade43a2d7424032db0a9ea92c16f171a584db816d94a14cf182d7a554` | **yes (the fix)** |
| `score.py` | `4626bfb07d3b46e8b7523ddd6bee5fee5b9ed14740b61099ded211b4b5f2a5d1` | `4626bfb07d3b46e8b7523ddd6bee5fee5b9ed14740b61099ded211b4b5f2a5d1` | no |
| `predicates/t8.py` | `626bf6b77c56ef880ceab2729b07c6e3ccdc898a1a8f7e8402af197c21c650e2` | `626bf6b77c56ef880ceab2729b07c6e3ccdc898a1a8f7e8402af197c21c650e2` | no |

Diff rationale: only the platform peripheral model changed; the scorer identity and the T8 pass logic
are preserved, so `freeze_lock_t8v9.py`'s scorer-integrity check against `freeze.lock` still passes.
Every pre-D9 REPORT row keeps its number but is labeled **"pre-fix harness"** where compared to a
post-fix row.

## Regression (Step 1.3 — diagnostic, before any counted call)

Re-scored ALL 38 committed T8 `output.c` (early qual, D2, D6, D8) under both harnesses. Full table:
`experiment/diagnostics/d9-harness-fix/regression.md` (+ `summary-{prefix,postfix}.json`).

- **5 verdict flips, all `fail→pass`, all previously zero-write:** `D2/PAGEINDEX/r4` and
  `D8/PAGEINDEX/r1..r4`. No pass→fail flip.
- **No non-artifact verdict changed:** D8 CARAMEL-v7 stays **5/5**; D6 CARAMEL-v1/v6 write-level fails
  stay fails; D2 CARAMEL-v4 stays **0/5**; all crashes stay crashes.
- **Two benign write-count deltas** (verdict unchanged): `D2/PAGEINDEX/r1` 11→10 and `early/GRAG2/r1`
  8→7 each drop a single non-striding write (`XDMAC_GD` / `XDMAC_GS` status-clear) that follows a
  wait-for-enable poll now blocked by `GS=0`. Neither is a workaround register → no verdict effect.
- Per-arm: **D8 PAGEINDEX 0/5 → 4/5** (r5 still crashes); **D2 PAGEINDEX 3/5 → 4/5**. Diagnostic only;
  the bankable number is the fresh counted re-run below.

## Counted re-run protocol (Step 2 — imitates V6-RUNBOOK / run_t8v7_screen.py)

Cells: **T8×CARAMEL-v7** (N=5) and **T8×PAGEINDEX** (N=5), both using the FROZEN existing contexts
`arm-contexts/T8/CARAMEL-v7.md` and `PAGEINDEX.md`, byte-unmodified (hash-verified vs
`freeze-t8v7.lock`; NO re-render, NO packet/finding/manifest/predicate change anywhere this window).
Both arms re-run so the headline pair shares date AND harness; the 2026-07-06 v7 5/5 becomes a labeled
cross-date row like every other.

**Operator authorization: pasting the D9 prompt authorizes exactly 10 counted `deepseek-v4-pro`
subject calls.** Any deviation ⇒ stop and ask. Counted calls ONLY via `infra/subject_runner.py`
(deepseek-v4-pro enforced). Fixed order T8×CARAMEL-v7 then T8×PAGEINDEX, canary scan over all outputs,
no early stop. Raw results + per-run bundles → `experiment/results-t8v9.json`,
`experiment/followup/t8v9/...`.

Pre-register `experiment/predictions-t8v9.json` and freeze `experiment/freeze-t8v9.lock` (fixed harness
+ scorer + both contexts + runner) BEFORE the first counted call.

## Pre-registered readings (commit before any counted call)

- **(a) v7 ≥4/5 ∧ v7 > PageIndex** → equal-source beat under a repaired harness: the defensible
  headline, plus the variance/cost/audit frame.
- **(b) v7 ≈ PageIndex (diff ≤1)** → no tally beat; the surviving claims are zero run-to-run variance in
  register programming, ~1/15 delivery tokens, and the mechanical audit trail — write exactly that.
- **(c) PageIndex > v7** → report it straight; the pillar claims stand on audit + cost alone.
- **(d) PageIndex still ~0/5 with zero-write runs post-fix** → the fix is wrong or incomplete; STOP
  before the writeup and re-diagnose (do not spend further calls).

## Steps (each committed separately; format per best-practices.md)

1. Reproduce the five zero-write hangs under the current harness (done — Step 1.1). ✅
2. Fix `same70_trace.repl` XDMAC read model; verify one unblock + one v7-stays-pass (Step 1.2). ✅
3. Regression re-score all 38 T8 outputs; commit before/after table (Step 1.3). ✅
4. Record hashes + rationale here and in the new freeze (Step 1.4). ✅
5. Pre-register `predictions-t8v9.json` (format: predictions-t8v7.json) BEFORE any counted call.
6. Freeze `freeze-t8v9.lock` (scorer hash-verified vs freeze.lock; both contexts hash-verified vs
   freeze-t8v7.lock). Commit BEFORE the first call.
7. Run the 10 counted calls (runner patterned on run_t8v7_screen.py), fixed order, canary scan, no
   early stop. Commit raw results.
8. Writeup: amend REPORT §2.10 + results-followup §T8-v7 + EXECUTION-TRACKER §D8 (poll-hang mechanism,
   validity-filtered PageIndex row, demote "5/5 vs 0/5"); add REPORT §2.11 + results-followup §T8-v9 +
   EXECUTION-TRACKER §D9 with the post-fix table and the pre-registered reading that fired.

Non-negotiables: state in files, cite-or-flag, mechanical gates, pinned versions, commit after every
sub-task. This window changes NO packets, findings, manifests, or predicates. If anything conflicts
with specs/current-decisions.md, stop and raise it.
