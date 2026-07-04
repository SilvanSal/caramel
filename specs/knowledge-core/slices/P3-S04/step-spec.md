# Step-spec P3-S04 — packet renderer promotion + gap-spec emission

_2026-07-04 · follows P3-S03 (bindings/coverage/procedure) · origin: plan.md §Open problems P5,
operator instruction 2026-07-04 ("promote the packet renderer; implement the gap-filling loop")._

## Why

1. The packet wording that produced the counted silent→flagged conversion (10/10 in v2, 5/5 in
   v3-D) lives in per-experiment scripts (`build_packet_v2.py`, `build_packet_v3.py`). Every new
   benchmark or product surface re-copies it; drift would silently invalidate the measured
   behavior. Validated product behavior belongs in core, versioned once.
2. A slice with `coverage: incomplete` now carries a precise statement of what knowledge is
   missing (the coverage note) — but nothing emits it as an actionable artifact. The gap-filling
   loop (targeted re-read → ask expert → optional external research; see
   `specs/knowledge-core/gap-filling.md`) needs a deterministic, machine-readable **gap spec** as
   its input. Core owns emitting it; LLM consumers stay in the demo/product layer.

## Outcome

- `src/caramel/packet.py`: deterministic rendering of a route result into the coder-facing
  packet, and emission of a structured gap spec. No LLM, no network (Tier-1 discipline).
- `caramel packet` CLI command: slice manifest → packet markdown (+ optional gap-spec JSON).

## Design

`render_packet(corpus, manifest, result, *, title, id_style) -> str`
- Style follows the route result: `binding_status == "bound"` ⇒ adjudicated format (sections
  `## CLAIMS THAT BIND TO THIS TASK…`, `## ADJACENT - verified but adjudicated OUT OF SCOPE…`
  with per-claim binding/quarantine reasons, `## COVERAGE VERDICT: …`); `unadjudicated` ⇒ flat
  v1 format (preamble + `## Verified domain claims for this slice`).
- The validated strings are module constants, verbatim from the frozen v2/v3 packets — the
  assumption-obligation paragraph is rendered iff coverage is `incomplete`.
- A `claim_role: procedure` finding renders its ordered steps under its claim line.
- `id_style`: `"finding"` (product default — claim line carries the finding id so coders can
  record citations the citegate checks) or `"locator"` (experiment style — source locators only;
  a synthesis with no sources cites its parents' locators, recursively).

`gap_spec(manifest, result) -> dict`
- Deterministic, sorted, JSON-serializable record: `slice`, `binding_status`, `coverage`,
  `coverage_note`, `bound` (routed ids), `adjacent` (`[{id, reason}]`), `flagged`, and `gaps`:
  - coverage `incomplete` ⇒ one gap `{kind: "missing_knowledge", question: <coverage_note>,
    resolution_options: ["targeted_reread", "ask_expert", "external_research"]}` (ordered by
    escalation cost; see gap-filling.md).
  - coverage `unassessed` ⇒ one gap `{kind: "coverage_unassessed", …}` (an unadjudicated slice
    is itself a gap — never silently complete, P3-S03 scope guard).
  - coverage `complete` ⇒ `gaps: []`.

CLI `caramel packet --slice … --findings-dir … --sources-dir … [--title …] [--ids finding|locator]
[--out packet.md] [--gaps-out gaps.json]` — prints the packet to stdout when `--out` is absent;
exit 0 on success (rendering an incomplete slice is not an error; *acting* on it is the gate's
job).

## Evals

- E-09.1 adjudicated manifest ⇒ bind + adjacent + coverage sections, reasons attached; the
  routed/quarantined split matches `route()` exactly.
- E-09.2 no-bindings manifest ⇒ flat format; no adjudication sections; preamble verbatim.
- E-09.3 obligation paragraph present iff coverage `incomplete` (byte-exact constant).
- E-09.4 procedure steps rendered in order; `id_style="locator"` body contains no finding id;
  `id_style="finding"` carries ids.
- E-09.5 gap spec: incomplete ⇒ `missing_knowledge` gap carrying the coverage note verbatim;
  unassessed ⇒ `coverage_unassessed`; complete ⇒ empty. Output key-order and list-order stable.
- E-09.6 determinism: identical inputs ⇒ byte-identical packet and gap-spec JSON.
- E-09.7 CLI round-trip: `caramel packet` writes both files, exit 0.

## Scope guards

- Core stays deterministic/offline; the *consumers* of a gap spec (re-read pass, user question,
  research) are demo/product-layer LLM stages, not this slice.
- Frozen experiment scripts (`build_packet_v2.py`, `build_packet_v3.py`) are byte-pinned in
  freeze.locks and are NOT retrofitted; new work imports `caramel.packet`.
- No new node types, no manifest schema change.
