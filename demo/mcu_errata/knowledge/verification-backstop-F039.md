# Backstop verification record - F-same70-039

_2026-07-06. D8 in-corpus recall backstop. Checked by `codex-d8-recall-backstop`;
independent: false._

## Candidate

- Source artifact: `demo/mcu_errata/experiment/recall-backstop/t8-xdmac-cc-field-bit-positions.json`
- Residual: `XDMAC_CC channel configuration register field bit positions (TYPE, DSYNC, SWREQ, MBSIZE, CSIZE, DWIDTH, SIF, DIF, SAM, DAM, PERID)`
- Candidate fact: "The XDMAC_CC register field bit positions are: TYPE at bit 0, MBSIZE[1:0] at bits 2:1, DSYNC at bit 4, SWREQ at bit 6, CSIZE[2:0] at bits 10:8, DWIDTH[1:0] at bits 12:11, SIF at bit 13, DIF at bit 14, SAM[1:0] at bits 17:16, DAM[1:0] at bits 19:18, PERID[6:0] at bits 30:24."
- Candidate quote: `0x78 XDMAC_CC0` followed by the `7:0`, `15:8`, `23:16`, and `31:24` field rows.
- Candidate locator: datasheet p461; project source passage locator `S-DS60001527#p461-p462`
- Backstop provenance: `in_corpus_backstop`

## Verification

Verdict: support.

The committed local passage `S-DS60001527#p461-p462` contains the backstop's verbatim datasheet p461
quote and has `excerpt_sha256` `7b64ee0cd227e7f01e69175024b2a88848190fde80d9cde3d089168dbdaf4ebe`.
The passage is a register-summary table for channel 0. Its row labels identify bit groups `7:0`,
`15:8`, `23:16`, and `31:24`; the field names in those rows support the claim's field positions for
TYPE, MBSIZE, DSYNC, SWREQ, CSIZE, DWIDTH, SIF, DIF, SAM, DAM, and PERID.

## Limits

This record verifies only the candidate finding F-same70-039. The verification is self-checked by
the building agent, so an independent review can still upgrade the audit trail later. The position
values are taken from the backstop quote and hash-pinned source passage only, not from REPORT section
2.9, this prompt, model memory, or prior failure analysis.
