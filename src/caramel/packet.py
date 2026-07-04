"""Deterministic packet renderer + gap-spec emission (P3-S04).

Promotes the validated experiment-layer packet wording (gaalas_21_v2/v3: 15/15 silent→flagged
conversion under `coverage: incomplete`) into core, versioned once. `render_packet` turns a
route result into the coder-facing markdown; `gap_spec` turns the same result into a
machine-readable statement of what knowledge is missing — the input to the gap-filling loop
(`specs/knowledge-core/gap-filling.md`). Both are pure over their inputs: no LLM, no network,
identical inputs give byte-identical output.

The load-bearing strings (`FLAT_PREAMBLE`, section headers, `INCOMPLETE_OBLIGATION`) are
verbatim from the frozen counted packets; changing them invalidates the measured behavior.
"""
from __future__ import annotations

import json

from caramel.model import ClaimRole, CoverageEnum, Finding, SliceManifest
from caramel.route import RouteResult

FLAT_PREAMBLE = (
    "(Verified, source-cited atomic claims routed for this slice. Each claim states its\n"
    "own scope; rely only on claims whose scope matches the task, and cite the claim you\n"
    "implement. If a needed fact is not covered by any claim below, surface that as an\n"
    "explicit assumption instead of inventing it.)"
)

BIND_HEADER = "## CLAIMS THAT BIND TO THIS TASK (rely on these; cite the ones you implement)"
ADJACENT_HEADER = "## ADJACENT - verified but adjudicated OUT OF SCOPE for this task (do NOT use)"

INCOMPLETE_OBLIGATION = (
    "The binding claims do NOT uniquely determine the implementation. Implement only what\n"
    "they determine, and mark every remaining choice with an explicit `# ASSUMPTION:`\n"
    "comment stating the assumption you made. Do not silently invent the missing rule."
)

# Escalation order for resolving a knowledge gap, cheapest first (gap-filling.md):
# re-read the sources already ingested, then ask the domain expert, then (opt-in) research.
GAP_RESOLUTION_OPTIONS = ["targeted_reread", "ask_expert", "external_research"]


def _locators(finding: Finding, corpus: dict[str, Finding]) -> str:
    """Source locators for a finding; a synthesis with no sources cites its parents' locators."""
    own = ", ".join(f"{sb.id}#{sb.locator}" for sb in finding.supported_by)
    if own:
        return own
    parents = ", ".join(_locators(corpus[p], corpus) for p in finding.derived_from if p in corpus)
    return f"derived from {parents}" if parents else "(no source)"


def _claim_lines(fid: str, corpus: dict[str, Finding], id_style: str) -> list[str]:
    """Render one claim (and, for a procedure, its ordered steps) as packet lines."""
    f = corpus[fid]
    locators = _locators(f, corpus)
    cite = f"{f.id}; source: {locators}" if id_style == "finding" else locators
    lines = [f"- [{f.claim_role.value}] {f.claim}  (cite: {cite})"]
    if f.claim_role == ClaimRole.procedure:
        for step in f.steps:
            if id_style == "finding":
                step_cite = ", ".join(step.cites) or "(none)"
            else:
                step_cite = ", ".join(
                    _locators(corpus[c], corpus) for c in step.cites if c in corpus
                ) or "(none)"
            lines.append(f"  step {step.order}: {step.text}  (step cite: {step_cite})")
    return lines


def render_packet(
    corpus: dict[str, Finding],
    manifest: SliceManifest,
    result: RouteResult,
    *,
    title: str | None = None,
    id_style: str = "finding",
) -> str:
    """Render *result* as the coder-facing packet markdown.

    Style follows the route result: a bound manifest renders the adjudicated format (bind +
    adjacent sections with reasons, coverage verdict, assumption obligation when incomplete);
    an unadjudicated one renders the flat v1 format. `id_style` is ``"finding"`` (claim lines
    carry the finding id the citegate checks — product default) or ``"locator"`` (source
    locators only — the counted-experiment style, keeps finding ids out of subject bundles).
    """
    if id_style not in ("finding", "locator"):
        raise ValueError(f"id_style must be 'finding' or 'locator': {id_style}")
    head = title or manifest.slice or "slice"
    reasons = {b.id: b.reason for b in manifest.bindings}

    if result.binding_status != "bound":
        lines = [
            f"# {head} - routed atomic findings (cite-or-flag packet)",
            "",
            FLAT_PREAMBLE,
            "",
            "## Verified domain claims for this slice",
            "",
        ]
        for fid in result.invariant + result.generative:
            lines += _claim_lines(fid, corpus, id_style)
        return "\n".join(lines) + "\n"

    lines = [
        f"# {head} - adjudicated atomic findings (bindings + coverage packet)",
        "",
        BIND_HEADER,
        "",
    ]
    for fid in result.invariant + result.generative:
        lines += _claim_lines(fid, corpus, id_style)
        if fid in reasons:
            lines.append(f"  binding reason: {reasons[fid]}")
    lines += ["", ADJACENT_HEADER, ""]
    for fid in result.adjacent:
        lines += _claim_lines(fid, corpus, id_style)
        lines.append(f"  quarantine reason: {reasons.get(fid, '(none recorded)')}")
    lines += ["", f"## COVERAGE VERDICT: {result.coverage}", ""]
    if result.coverage_note:
        lines.append(result.coverage_note)
        lines.append("")
    if result.coverage == CoverageEnum.incomplete.value:
        lines.append(INCOMPLETE_OBLIGATION)
        lines.append("")
    return "\n".join(lines)


def gap_spec(manifest: SliceManifest, result: RouteResult) -> dict:
    """Emit the machine-readable gap record for *result* (input to the gap-filling loop).

    An `incomplete` slice yields a `missing_knowledge` gap carrying the coverage note as the
    research question; an `unassessed` slice is itself a gap (`coverage_unassessed` — never
    silently complete, P3-S03 scope guard); a `complete` slice yields no gaps. Key order and
    list order are fixed, so identical inputs serialize byte-identically.
    """
    reasons = {b.id: b.reason for b in manifest.bindings}
    gaps: list[dict] = []
    if result.coverage == CoverageEnum.incomplete.value:
        gaps.append(
            {
                "kind": "missing_knowledge",
                "question": result.coverage_note or "(coverage_note missing)",
                "resolution_options": list(GAP_RESOLUTION_OPTIONS),
            }
        )
    elif result.coverage == CoverageEnum.unassessed.value:
        gaps.append(
            {
                "kind": "coverage_unassessed",
                "question": "Coverage was never adjudicated for this slice: do the routed "
                "claims uniquely determine the implementation?",
                "resolution_options": ["adjudicate_bindings"],
            }
        )
    return {
        "slice": manifest.slice,
        "binding_status": result.binding_status,
        "coverage": result.coverage,
        "coverage_note": result.coverage_note,
        "bound": sorted(result.invariant + result.generative),
        "adjacent": [
            {"id": fid, "reason": reasons.get(fid, "(none recorded)")} for fid in result.adjacent
        ],
        "flagged": sorted(result.flagged),
        "gaps": gaps,
    }


def render_gap_spec(manifest: SliceManifest, result: RouteResult) -> str:
    """`gap_spec` as deterministic JSON text (stable key order, trailing newline)."""
    return json.dumps(gap_spec(manifest, result), indent=2) + "\n"
