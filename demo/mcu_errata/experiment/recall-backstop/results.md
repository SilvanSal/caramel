# D7 recall backstop test-pair results

_Run date: 2026-07-06. Model: `deepseek/deepseek-v4-flash` through LiteLLM. Corpus: exactly the
two `demo/mcu_errata/extracted/*.txt` files._

## Summary

| Case | Residual input | Outcome | Locator / note | Calls | Tokens | Cost |
|---|---|---:|---|---:|---:|---:|
| Positive | `XDMAC peripheral base address` | FOUND | datasheet p51, quote `XDMAC 58 0x40078000` | 3 | 20,505 | $0.00309946 |
| Negative | `rev-A MCAN_FBTP internal register layout` | NOT_FOUND_IN_CORPUS | no candidate emitted | 3 | 55,217 | $0.00597475 |

Final test-pair cost: 6 flash calls, 75,722 tokens, $0.00907421.

## Positive case

The repaired run found the in-corpus fact from only the residual string and the two extracted
documents:

- result JSON: `t8-xdmac-peripheral-base-address.json`
- selected pages: datasheet p51 and p63; no errata pages
- candidate fact: "The XDMAC peripheral base address is 0x40078000."
- verbatim quote: `XDMAC 58 0x40078000`
- locator: datasheet p51
- provenance: `in_corpus_backstop`, `candidate_unverified`

This is a candidate only. It still needs the normal verification step before any finding is
materialized.

Honesty note: the first live T8 attempt selected XDMAC register-summary pages p460-p522, which
contain register offsets but not the peripheral base address. The synthesis step correctly returned
`NOT_FOUND_IN_CORPUS`; that failed trace is preserved as
`t8-xdmac-peripheral-base-address-attempt1-not-found.json`. The code was then tightened so
base-address residuals prefer product/memory mapping pages over register summaries.

## Negative control

The T1 control returned `NOT_FOUND_IN_CORPUS`:

- result JSON: `t1-rev-a-mcan-fbtp-internal-register-layout.json`
- selected pages: datasheet MCAN register-layout pages p1455-p1518 plus errata p20
- result: no candidate emitted
- model note: the errata documents the rev-A name change, while the datasheet gives the later
  MCAN_DBTP layout, not the rev-A MCAN_FBTP internal bit positions

This is the desired hallucination check. The backstop did not launder the vendor-header F-037
layout into the equal-source corpus.

## Contamination hazards

REPORT section 2.8 already records that PageIndex navigates well on T8, and the T8 v4 rendered
packet itself contains the p51 product-memory-map line while its coverage note declares the XDMAC
base residual missing. Therefore the evidence for D7 is the trace discipline, not surprise: the
module input was only the residual string plus the two extracted corpus files, and the result JSONs
record selected pages, retrieved locators, source hashes, model calls, tokens, and costs.
