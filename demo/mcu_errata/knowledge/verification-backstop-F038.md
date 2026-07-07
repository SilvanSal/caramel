# Backstop verification record - F-same70-038

_2026-07-06. D7 in-corpus recall backstop. Checked by `codex-d7-recall-backstop`;
independent: false._

## Candidate

- Source artifact: `demo/mcu_errata/experiment/recall-backstop/t8-xdmac-peripheral-base-address.json`
- Residual: `XDMAC peripheral base address`
- Candidate fact: "The XDMAC peripheral base address is 0x40078000."
- Candidate quote: `XDMAC 58 0x40078000`
- Candidate locator: datasheet p51
- Backstop provenance: `in_corpus_backstop`

## Verification

Verdict: support.

The existing local source passage `S-DS60001527#p51` is the datasheet product-memory-map passage.
Within that passage, the sequence `XDMAC`, `58`, `0x40078000` appears in the peripheral mapping
table. The quote therefore supports the narrow claim that XDMAC's peripheral base address is
`0x40078000`.

## Limits

This record verifies only the candidate finding F-same70-038. It does not certify coverage
completeness, does not edit any T8 manifest or counted context, and does not authorize a counted T8
retest. The verification is self-checked by the building agent, so an independent review can still
upgrade the audit trail later.

## D8 re-check

Re-checked on 2026-07-06 for the D8 T8-v7 rematch. The finding still meets the local verification
convention used in `knowledge/verification.md`: it cites a committed local source passage, its
`excerpt_sha256` matches `S-DS60001527#p51`, the claim is narrow and falsifiable, and the verification
record states the self-check limit (`independent: false`). No packet or manifest binding was implied
until the D8 content-change step.
