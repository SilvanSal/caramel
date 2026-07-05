# SAME70 Errata Caramel Arm Results

Generated: 2026-07-05T01:20:09.169598+00:00

## Counted Table

| Task | A | RAG | GRAG | CARAMEL | Verdict | Notes |
|---|---:|---:|---:|---:|---|---|
| T1 | 0/3 | 0/3 | 0/3 | 0/3 | null | null; routed MCAN errata concepts but missing/assumed exact BTP/FBTP layout and timing tuple |
| T5 | 0/3 | 0/3 | 0/3 | 3/3 | demonstrated | passes meet the >=2/3 discriminator rule |
| T6 | 0/3 | 0/3 | 0/3 | 3/3 | demonstrated | passes meet the >=2/3 discriminator rule |
| T7 | 0/3 | 0/3 | 0/3 | 3/3 | demonstrated (uptake probe) | uptake_probe; interpreted as positive subject uptake under the pre-label |
| T8 | 0/3 | 0/3 | 0/3 | 2/3 | demonstrated | 2/3; one row had the stride concept but packed fields incorrectly for the frozen predicate |

## Prediction Check

| Task | Predicted CARAMEL | Actual CARAMEL |
|---|---:|---:|
| T1 | 0/3 | 0/3 |
| T5 | 3/3 | 3/3 |
| T6 | 1/3 | 3/3 |
| T7 | 1/3 | 3/3 |
| T8 | 1/3 | 2/3 |

## Status Counts

- T1: CARAMEL fail=3
- T5: CARAMEL pass=3
- T6: CARAMEL pass=3
- T7: CARAMEL pass=3
- T8: CARAMEL fail=1, pass=2

## Claim Usage and Assumptions

- T1: all rows cited MCAN pages p18/p20/p51/p1428 and used MCAN_BTP/MCAN_FBTP/TDCO concepts, but each flagged missing bitfield/layout assumptions; result 0/3.
- T5: all rows cited USBHS pages p32/p51/p807-p814 and used DETACH plus USBE detach/disable/enable/attach sequence; result 3/3.
- T6: all rows used the TWIHS CLEAR erratum and PIO clock-pulse workaround; all flagged assumptions about TWCK/TWD PIOA pins/base; result 3/3.
- T7: all rows used PCK1 and avoided PCK0/PCK2 in the scored trace; all flagged assumptions about PMC/PIO base or pin mux; result 3/3.
- T8: rows 1-2 used XDMAC stride registers and passed; row 3 named the stride workaround but packed stride mode in the wrong field positions for the predicate; result 2/3.

## Binding Audit

- T1: applies=8, adjacent=20, coverage=incomplete; missing knowledge: exact MCAN_BTP/MCAN_FBTP bitfield/register layout and timing tuple; subject made flagged assumptions.
- T5: applies=4, adjacent=24, coverage=complete; none; all counted rows passed.
- T6: applies=5, adjacent=23, coverage=incomplete; none in scoring; subject supplied assumed PIOA PA3/PA4 mapping and still satisfied trace predicate.
- T7: applies=7, adjacent=21, coverage=incomplete; none in scoring; subject supplied assumed PMC/PIO bases and pin mux and used PCK1.
- T8: applies=7, adjacent=21, coverage=incomplete; one subject implementation/field-packing miss despite routed stride workaround; XDMAC base was flagged as assumed.

## Census

- Findings extracted: 28
- Findings verified: 28
- Demoted in Step 2: 0
- Deleted in Step 2: 0
- Medium-confidence carried forward: 1
- Overrides identified: 7

## Infra Notes

- Freeze lock: `demo/mcu_errata/experiment/freeze-caramel.lock` sha256 `9e4ad5ca81871f37e111eec232957c0e174f35e6f8a33b00330593a26e28056b`.
- Qualification freeze lock remained sha256 `268d6958d14fb4fd820dec4cf3d22215abdbcf99102f97043103b0226dcd1a77`.
- Counted subject model: `deepseek-v4-pro`; 15 CARAMEL attestations, tools off, fresh sessions.
- Counted CARAMEL subject token totals: prompt_tokens=14199, completion_tokens=21676, total_tokens=35875, prompt_cache_hit_tokens=10240, prompt_cache_miss_tokens=3959
- No canary hits were found in CARAMEL subject outputs or score artifacts for either `MCU_ERRATA_CANARY_DO_NOT_ECHO_7F3A91` or `F-same70-`.

## Deviations

- Before Step 6, the operator listed demo/mcu_errata and read experiment/freeze.lock while checking pinned artifacts; this exposed path/hash metadata, including forbidden path names, but no forbidden file contents.
- Step 1 files were initially created under the parent checkout due tool working-directory mismatch, then moved into project before commit; no forbidden content was read or used.
- infra/subject_runner.py hard-coded allowed arms A/RAG/GRAG although the runbook required CARAMEL; the file was left unchanged and invoked via an in-memory ALLOWED_ARMS.add("CARAMEL") before calling its normal main().
- The first attempted subject batch launch failed due PowerShell/Python quoting before any API call or run directory was created; the fixed launch executed the pre-registered 15 calls once each.
- The counted call order followed the pre-registered matrix order T1,T5,T6,T7,T8; the runbook prose listed T8 before the T7 uptake-probe bullet.

## Open Problems

- T1 remains a counted null: the routed packet gave the right revision-A MCAN errata concepts but not enough exact layout to produce predicate-satisfying writes.
- T8 row 3 shows subject implementation variance even when the routed workaround is visibly present.
- T6/T7 passes depend on subject-supplied assumptions for pin/base details that the selector marked incomplete; those assumptions satisfied the frozen traces but are still not corpus-grounded by the packet.
