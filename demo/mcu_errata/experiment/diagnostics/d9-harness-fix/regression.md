# D9 harness-fix regression — all committed T8 output.c, before/after

Scorer `score.py` UNCHANGED. Only `harness/same70_trace.repl` changed (XDMAC idle/done
read model). `predicates/t8.py` UNCHANGED. Every committed T8 `output.c` from the early
qualification, D2, D6 and D8 re-scored under both harnesses on 2026-07-07.

## Per-arm tally

| Arm | pre-fix | post-fix | delta |
|---|---:|---:|---|
| D2/CARAMEL-v4 | 0/5 | 0/5 | — |
| D2/PAGEINDEX | 3/5 | 4/5 | +1 pass |
| D6/CARAMEL-v1 | 0/5 | 0/5 | — |
| D6/CARAMEL-v6 | 1/5 | 1/5 | — |
| D8/CARAMEL-v7 | 5/5 | 5/5 | — |
| D8/PAGEINDEX | 0/5 | 4/5 | +4 pass |
| early/CARAMEL-v1 | 1/5 | 1/5 | — |
| early/GRAG2 | 0/3 | 0/3 | — |
| **TOTAL** | **10/38** | **15/38** | **+5 pass** |

## Verdict flips (status changed)

| Run | pre | post | writes pre→post | zero-write pre? |
|---|---|---|---|---|
| D2/PAGEINDEX/r4 | fail | pass | 0→8 | YES |
| D8/PAGEINDEX/r1 | fail | pass | 0→8 | YES |
| D8/PAGEINDEX/r2 | fail | pass | 0→9 | YES |
| D8/PAGEINDEX/r3 | fail | pass | 0→10 | YES |
| D8/PAGEINDEX/r4 | fail | pass | 0→8 | YES |

**5 flips, all fail→pass, all previously zero-write.** No pass→fail flip. No non-artifact verdict changed: D8 CARAMEL-v7 stays 5/5, D6 CARAMEL-v1/v6 write-level fails stay fails, D2 CARAMEL-v4 stays 0/5, all crashes stay crashes.

## Non-verdict write-count deltas (investigated)

Two passing/failing runs kept their verdict but emitted one fewer write:

- `D2/PAGEINDEX/r1` (pass): 11→10 writes.
- `early/GRAG2/r1` (fail): 8→7 writes.

Both drop a single register write that *follows* a `while (!(GS & STx))` wait-for-enable poll: D2/PAGEINDEX/r1 drops its `XDMAC_GD` (0x20) channel-disable write; early/GRAG2/r1 drops an `XDMAC_GS` (0x24) status-clear write. Under the idle model GS reads 0, so those post-enable waits now block and the trailing write is not emitted. Neither dropped write is a striding-workaround register (`XDMAC_CC0`/`CDS_MSP0`/`CDUS_MSP0`), so the predicate verdict is unchanged for both. This is the expected, benign consequence of a static idle-status model.

