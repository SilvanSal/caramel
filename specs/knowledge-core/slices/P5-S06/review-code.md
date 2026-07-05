# Code Review — P5-S06

_Code-Reviewer · 2026-07-05 · standard_

**PASS.** Pure, additive rendering. `Layout`/`LayoutField` are optional on the finding (same
discipline as S01 `scope`), so a finding with no `layout` renders byte-identically to pre-S06
(`test_non_layout_packet_byte_identical_to_pre_s06`; full pre-S06 packet/route goldens still green
in the 181-test suite). `render_layout_lines` is gated on `finding.layout is not None` inside the
shared `_scoped_claim_lines`, covering both flat and bound formats (E-P5-06.4).

The worked packing example is honest: field values are extracted from the register reset word (so
the nominal zero fields — the T1 uptake miss — are spelled out, E-P5-06.2), the named fields are
re-assembled, and the line states whether they match the reset or only account for it (reserved
bits may differ). Widths are derived from `bits`, never stored, so the table cannot disagree with
itself. Malformed `bits` degrade to `?`/skip, never crash (E-P5-06.6). Deterministic.

`register` is aliased to attribute `register_name` to avoid the pydantic `BaseModel` shadow warning
while keeping the YAML key `register` — clean, and `populate_by_name` keeps both construction paths
working. No advisory. Live T1 re-render correctly deferred (fixtures used).
