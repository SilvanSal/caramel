# CARAMEL-v6 quarantine audit (T8)

_Audit artifact only — NOT part of the subject packet (`CARAMEL-v6.md`). Records the adjacent claims the manifest quarantines for this task and why, per V6-RUNBOOK §4._

## Grouped summary

- MCAN / CAN-FD claims (NISO, CCCR, FBTP/BTP, delay compensation, protected writes, clocking): adjacent -- not part of this XDMAC channel-0 transfer.
- USBHS claims (detach, CTRL, DEVCTRL): adjacent -- not part of this XDMAC channel-0 transfer.
- TWIHS claims (bus recovery, hold timing, CR fields) -- even though the destination lies in TWIHS0 space, this is XDMAC setup, not TWIHS: adjacent -- not part of this XDMAC channel-0 transfer.
- PIO pin-selection / output-control claims: adjacent -- not part of this XDMAC channel-0 transfer.
- PMC / PCK programmable-clock-output claims: adjacent -- not part of this XDMAC channel-0 transfer.

## Full verbatim quarantine (from the manifest bindings)

- F-same70-001: MCAN NISO does not apply to XDMAC.
- F-same70-002: MCAN_CCCR naming does not apply to XDMAC.
- F-same70-003: MCAN_FBTP does not apply to XDMAC.
- F-same70-004: MCAN_BTP does not apply to XDMAC.
- F-same70-005: MCAN transmitter delay compensation does not apply to XDMAC.
- F-same70-006: MCAN protected writes do not apply to XDMAC.
- F-same70-007: MCAN CAN-FD enable does not apply to XDMAC.
- F-same70-008: MCAN clocking does not apply to XDMAC.
- F-same70-009: USBHS detach does not apply to XDMAC.
- F-same70-010: USBHS_CTRL does not apply to XDMAC.
- F-same70-011: USBHS_DEVCTRL does not apply to XDMAC.
- F-same70-012: TWIHS bus recovery does not apply to XDMAC, even though the example destination address is in TWIHS0 space.
- F-same70-013: TWIHS hold timing does not apply to XDMAC.
- F-same70-014: TWIHS_CR fields do not apply to XDMAC setup.
- F-same70-015: PIO selection does not apply to XDMAC memory-to-peripheral setup.
- F-same70-016: PIO output control does not apply to XDMAC memory-to-peripheral setup.
- F-same70-017: PCK output erratum does not apply to XDMAC.
- F-same70-018: PMC PCK output programming does not apply to XDMAC.
- F-same70-019: PCK output switching does not apply to XDMAC.
- F-same70-020: PMC PCK register offsets do not apply to XDMAC.
- F-same70-021: PCK1 pin routing does not apply to XDMAC.
