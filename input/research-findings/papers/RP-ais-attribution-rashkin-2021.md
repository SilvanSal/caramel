# Research Paper Digest: Measuring Attribution in Natural Language Generation Models (AIS)

_ID: RP-ais-attribution-rashkin-2021 · Digested: 2026-06-13 · Stage 01 (knowledge-validation round)_
_Read level: **abstract + framework** (verified metadata; full-text section locators pending)._

## Citation (verified)
Rashkin, Nikolaev, Lamm, Aroyo, Collins, Das, Petrov, Singh Tomar, Turc, Reitter (2021). "Measuring Attribution in Natural Language Generation Models." arXiv:2112.12870. Later in Computational Linguistics (2023). https://arxiv.org/abs/2112.12870 · Accessed 2026-06-13.

## What it is
Introduces the **AIS — Attributable to Identified Sources** framework: a formal definition + two-stage human annotation protocol for deciding whether a model statement about the external world is *supported by* an identified source. A statement is AIS-attributable iff a generic listener would affirm "according to the source, <statement>."

## Key finding / definition (verified)
Attribution = the cited source **entails/supports** the statement, judged by an interpretable two-stage protocol (is the statement interpretable standalone? is it supported by the source?). This is the canonical definition the field's automatic metrics (AutoAIS/NLI) approximate.

## Relevance to caramel / FINDINGS-SPEC
- **Surface: passage→claim.** AIS is the formal target for `supported_by`: the gate to `verified` must encode "the cited passage supports the claim," not merely "the quote exists."
- **Delta row 1** (excerpt-hash → `entailment` verdict). The verdict vocabulary `support|partial|neutral|contradict` operationalizes AIS.
- Two-stage protocol (standalone-interpretable, then supported) maps onto caramel's **decontextualization** rule + **entailment** check.

## Tier / cost
Definition (n/a engine). The automatic approximation runs on a local NLI model — free/local-friendly. Human protocol = the adjudication fallback.

→ Feeds **RF-2026-06-13-016** (passage→claim entailment).
