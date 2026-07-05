# Caramel Finding Verification

Verified on 2026-07-05 during runbook Step 2.

## Census

- Findings extracted: 28
- Findings verified: 28
- Findings demoted in Step 2: 0
- Findings deleted in Step 2: 0
- Medium-confidence findings carried forward: 1 (`F-same70-021`, because the pin-table text extraction is compact but still supports the PCK1 routing statement)

## Module Scan

- MCAN: five errata/data-sheet overrides were made explicit: CCCR naming/content, FBTP vs DBTP, BTP vs NBTP, absent TDCR with TDCO in FBTP, and NISO frame-format workaround. Datasheet initialization, FD enable, and clocking claims do not contradict those overrides.
- USBHS: the high-speed detach/attach sequence is consistent between the errata and the current datasheet note. No contradiction left unresolved.
- TWIHS/PIO: the erratum overrides use of TWIHS_CR.CLEAR during bus busy recovery; PIO mode/output claims supply the GPIO clock-pulse mechanism. No contradiction left unresolved.
- PMC/PCK: the erratum overrides general PCK0/PCK2 output availability; PCK1 remains the carried-forward output choice. No contradiction left unresolved.
- XDMAC: the byte/half-word fixed-address erratum overrides ordinary fixed-address expectations; the stride-register findings provide the workaround mechanism. No contradiction left unresolved.

## Result

All 28 findings are supported by their cited extracted-corpus snippets and remain eligible for the selector pass.
