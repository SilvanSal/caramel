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

from caramel.layout import render_layout_lines
from caramel.model import BindingStatus, ClaimRole, CoverageEnum, Finding, Scope, SliceManifest
from caramel.route import RouteResult

FLAT_PREAMBLE = (
    "(Verified, source-cited atomic claims routed for this slice. Each claim states its\n"
    "own scope; rely only on claims whose scope matches the task, and cite the claim you\n"
    "implement. If a needed fact is not covered by any claim below, surface that as an\n"
    "explicit assumption instead of inventing it.)"
)

BIND_HEADER = "## CLAIMS THAT BIND TO THIS TASK (rely on these; cite the ones you implement)"
ADJACENT_HEADER = "## ADJACENT - verified but adjudicated OUT OF SCOPE for this task (do NOT use)"
WITHHELD_HEADER = (
    "## WITHHELD - findings in this slice's closure that are dirty/unverified (not routable)"
)
SCOPE_EXCLUDED_HEADER = (
    "## OUT OF SCOPE - verified but excluded by the task scope (do NOT use for this task)"
)

INCOMPLETE_OBLIGATION = (
    "The binding claims do NOT uniquely determine the implementation. Implement only what\n"
    "they determine, and mark every remaining choice with an explicit `# ASSUMPTION:`\n"
    "comment stating the assumption you made. Do not silently invent the missing rule."
)

UNASSESSED_NOTE = (
    "Coverage of this slice was NOT adjudicated. Do not treat the binding claims as complete;\n"
    "mark every choice they do not determine with an explicit `# ASSUMPTION:` comment."
)

# Gap-spec dispatch vocabulary — demo/product gap-filling consumers match on these values.
GAP_KIND_MISSING_KNOWLEDGE = "missing_knowledge"
GAP_KIND_COVERAGE_UNASSESSED = "coverage_unassessed"
# Escalation order for resolving a knowledge gap, cheapest first (gap-filling.md):
# re-read the sources already ingested, then ask the domain expert, then (opt-in) research.
GAP_RESOLUTION_OPTIONS = ["targeted_reread", "ask_expert", "external_research"]
GAP_RESOLUTION_ADJUDICATE = ["adjudicate_bindings"]


def _leaf_locators(
    finding: Finding,
    corpus: dict[str, Finding],
    memo: dict[str, list[str]],
    _stack: frozenset[str] = frozenset(),
) -> list[str]:
    """Source locators backing *finding*: its own, or (for a sourceless synthesis) its
    ancestors' leaf locators, flattened. Cycle-safe: a `derived_from` cycle contributes nothing
    instead of recursing forever; results are memoized per render."""
    if finding.id in memo:
        return memo[finding.id]
    if finding.id in _stack:
        return []
    own = [f"{sb.id}#{sb.locator}" for sb in finding.supported_by]
    if not own:
        stack = _stack | {finding.id}
        for parent in finding.derived_from:
            if parent in corpus:
                for loc in _leaf_locators(corpus[parent], corpus, memo, stack):
                    if loc not in own:
                        own.append(loc)
    memo[finding.id] = own
    return own


def _locator_text(finding: Finding, corpus: dict[str, Finding], memo: dict[str, list[str]]) -> str:
    locs = _leaf_locators(finding, corpus, memo)
    if not locs:
        return "(no source)"
    joined = ", ".join(locs)
    return joined if finding.supported_by else f"derived from {joined}"


def _claim_lines(
    fid: str, corpus: dict[str, Finding], id_style: str, memo: dict[str, list[str]]
) -> list[str]:
    """Render one claim (and, for a procedure, its ordered steps) as packet lines."""
    f = corpus[fid]
    locators = _locator_text(f, corpus, memo)
    cite = f"{f.id}; source: {locators}" if id_style == "finding" else locators
    lines = [f"- [{f.claim_role.value}] {f.claim}  (cite: {cite})"]
    if f.claim_role == ClaimRole.procedure:
        for step in f.steps:
            if id_style == "finding":
                step_cite = ", ".join(step.cites) or "(none)"
            else:
                parts = [
                    _locator_text(corpus[c], corpus, memo) if c in corpus else "(unresolved)"
                    for c in step.cites
                ]
                step_cite = ", ".join(parts) or "(none)"
            lines.append(f"  step {step.order}: {step.text}  (step cite: {step_cite})")
    return lines


def _scope_summary(scope: Scope) -> str:
    """One-line summary of a finding's declared scope axes (only the ones set)."""
    parts: list[str] = []
    if scope.device_family:
        parts.append(f"device_family='{scope.device_family}'")
    if scope.silicon_revisions:
        parts.append(f"silicon_revisions={scope.silicon_revisions}")
    if scope.condition:
        parts.append(f"condition='{scope.condition}'")
    return ", ".join(parts) if parts else "(no axes)"


def _scoped_claim_lines(
    fid: str,
    corpus: dict[str, Finding],
    id_style: str,
    memo: dict[str, list[str]],
    result: RouteResult,
) -> list[str]:
    """`_claim_lines` enriched with an `applies:` scope line (P5-S02) and, for a register-layout
    finding, an explicit field table + worked packing example (P5-S06).

    Both enrichments are gated on the finding declaring the field, so a claim with neither a
    `scope` (under a task scope) nor a `layout` renders byte-identically to pre-S02/pre-S06.
    """
    lines = _claim_lines(fid, corpus, id_style, memo)
    finding = corpus[fid]
    if result.task_scope is not None and finding.scope is not None:
        lines.append(f"  applies: {_scope_summary(finding.scope)}")
    if finding.layout is not None:
        lines += render_layout_lines(finding.layout)
    return lines


def _scope_excluded_section(result: RouteResult) -> list[str]:
    """Render the OUT-OF-SCOPE quarantine section, or `[]` when nothing is scope-excluded.

    Empty when no task scope was applied ⇒ a no-scope corpus's packet is byte-identical to pre-S02.
    """
    if not result.scope_excluded:
        return []
    lines = ["", SCOPE_EXCLUDED_HEADER, ""]
    for fid in result.scope_excluded:
        lines.append(f"- {fid}")
        lines.append(f"  scope reason: {result.scope_reasons.get(fid, '(none recorded)')}")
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
    an unadjudicated one renders the flat v1 format. Non-routable findings in the closure are
    never dropped: a non-empty `result.flagged` renders a WITHHELD section in either format.
    `id_style` is ``"finding"`` (claim lines carry the finding id the citegate checks — product
    default) or ``"locator"`` (source locators only — the counted-experiment style, keeps
    finding ids out of subject bundles).
    """
    if id_style not in ("finding", "locator"):
        raise ValueError(f"id_style must be 'finding' or 'locator': {id_style}")
    head = title or manifest.slice or "slice"
    reasons = manifest.binding_reasons()
    memo: dict[str, list[str]] = {}

    if result.binding_status != BindingStatus.bound.value:
        lines = [
            f"# {head} - routed atomic findings (cite-or-flag packet)",
            "",
            FLAT_PREAMBLE,
            "",
            "## Verified domain claims for this slice",
            "",
        ]
        for fid in result.invariant + result.generative:
            lines += _scoped_claim_lines(fid, corpus, id_style, memo, result)
        lines += _scope_excluded_section(result)
        if result.flagged:
            lines += ["", WITHHELD_HEADER, ""]
            lines += [f"- {fid}" for fid in result.flagged]
        return "\n".join(lines) + "\n"

    lines = [
        f"# {head} - adjudicated atomic findings (bindings + coverage packet)",
        "",
        BIND_HEADER,
        "",
    ]
    for fid in result.invariant + result.generative:
        lines += _scoped_claim_lines(fid, corpus, id_style, memo, result)
        if fid in reasons:
            lines.append(f"  binding reason: {reasons[fid]}")
    lines += ["", ADJACENT_HEADER, ""]
    for fid in result.adjacent:
        lines += _claim_lines(fid, corpus, id_style, memo)
        lines.append(f"  quarantine reason: {reasons.get(fid, '(none recorded)')}")
    lines += _scope_excluded_section(result)
    if result.flagged:
        lines += ["", WITHHELD_HEADER, ""]
        lines += [f"- {fid}" for fid in result.flagged]
    lines += ["", f"## COVERAGE VERDICT: {result.coverage}"]
    if result.coverage_note:
        lines += ["", result.coverage_note]
    if result.coverage == CoverageEnum.incomplete.value:
        lines += ["", INCOMPLETE_OBLIGATION]
    elif result.coverage == CoverageEnum.unassessed.value:
        lines += ["", UNASSESSED_NOTE]
    return "\n".join(lines) + "\n"


def gap_spec(manifest: SliceManifest, result: RouteResult) -> dict:
    """Emit the machine-readable gap record for *result* (input to the gap-filling loop).

    An `incomplete` slice yields a `missing_knowledge` gap carrying the coverage note as the
    research question (the note is guaranteed by the SliceManifest Level-1 rule); an
    `unassessed` slice is itself a gap (`coverage_unassessed` — never silently complete,
    P3-S03 scope guard); a `complete` slice yields no gaps. Key order and list order are
    fixed, so identical inputs serialize byte-identically.
    """
    reasons = manifest.binding_reasons()
    gaps: list[dict] = []
    if result.coverage == CoverageEnum.incomplete.value:
        gaps.append(
            {
                "kind": GAP_KIND_MISSING_KNOWLEDGE,
                "question": result.coverage_note,
                "resolution_options": list(GAP_RESOLUTION_OPTIONS),
            }
        )
    elif result.coverage == CoverageEnum.unassessed.value:
        gaps.append(
            {
                "kind": GAP_KIND_COVERAGE_UNASSESSED,
                "question": "Coverage was never adjudicated for this slice: do the routed "
                "claims uniquely determine the implementation?",
                "resolution_options": list(GAP_RESOLUTION_ADJUDICATE),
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
