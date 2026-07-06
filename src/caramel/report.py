"""Knowledge report renderer — `caramel report` (P5-S08).

Renders a deterministic, user-readable per-slice audit report from EXISTING artifacts only: the
route result, findings, sources, gate verdicts, and (optionally) the gap-loop state. There is no
LLM and no synthesis — every line is transcribed or mechanically derived from a verified artifact.
This is the audit-trail pillar as a shipped deliverable: which claim, evidence, source, reliability
tier, scope, override, and outstanding warning each decision rests on, in plain language.

Pure over its loaded inputs and deterministic (sorted, no wall-clock): identical artifacts render
byte-identically.
"""
from __future__ import annotations

from pathlib import Path

from caramel.gate import verify_eligibility
from caramel.graph import build_graph
from caramel.layout import render_layout_lines
from caramel.model import Finding, Source
from caramel.route import RouteResult
from caramel.scope import TaskScope
from caramel.validate import validate


def _source_line(finding: Finding, sources: dict[str, Source]) -> list[str]:
    lines: list[str] = []
    for sb in finding.supported_by:
        src = sources.get(sb.id)
        if src is not None and src.reliability is not None:
            tier = src.reliability.tier.value
        else:
            tier = "unrecorded"
        citation = src.citation if src is not None else "(source file not loaded)"
        hashed = "hash present" if sb.excerpt_sha256 else "no hash"
        lines.append(
            f"  - evidence: {sb.id} @ {sb.locator} — tier {tier} — {hashed} — {citation}"
        )
    if not finding.supported_by:
        if finding.derived_from:
            lines.append(f"  - derived from: {', '.join(finding.derived_from)}")
        else:
            lines.append("  - evidence: (none cited)")
    return lines


def _scope_lines(finding: Finding) -> list[str]:
    lines: list[str] = []
    if finding.scope is not None:
        s = finding.scope
        parts = []
        if s.device_family:
            parts.append(f"device_family={s.device_family}")
        if s.silicon_revisions:
            parts.append(f"silicon_revisions={s.silicon_revisions}")
        if s.condition:
            parts.append(f"condition={s.condition}")
        if parts:
            lines.append(f"  - scope: {'; '.join(parts)}")
    if finding.valid_from or finding.valid_to:
        lines.append(f"  - valid: {finding.valid_from or '(open)'} .. {finding.valid_to or '(open)'}")
    return lines


def _supersedes_source_lines(finding: Finding) -> list[str]:
    lines: list[str] = []
    if finding.supersedes_source:
        lines.append("  - Overrides source:")
        for edge in finding.supersedes_source:
            lines.append(f"    - {edge.id} @ {edge.locator} — {edge.note}")
    return lines


def _verification_lines(finding: Finding) -> list[str]:
    if finding.verification is None:
        return []
    checked_by = finding.verification.checked_by or "(not recorded)"
    independent = "true" if finding.verification.independent else "false"
    return [f"  - Verification: checked_by={checked_by}; independent={independent}"]


def _warning_lines(finding: Finding, sources_dir: Path) -> list[str]:
    """Every outstanding warning for a finding, in plain language, deduped and sorted."""
    warnings: set[str] = set()
    warnings.update(validate(build_graph(finding), sources_dir).warnings)
    warnings.update(verify_eligibility(finding, sources_dir).review_notes)
    return [f"  - ! {w}" for w in sorted(warnings)]


def _claim_block(finding: Finding, sources: dict[str, Source], sources_dir: Path) -> list[str]:
    confidence = finding.confidence.value if finding.confidence else "unset"
    lines = [f"### {finding.id} — [{finding.claim_role.value}] {finding.claim}  (confidence: {confidence})"]
    lines += _source_line(finding, sources)
    lines += _scope_lines(finding)
    lines += _supersedes_source_lines(finding)
    lines += _verification_lines(finding)
    if finding.layout is not None:
        lines += render_layout_lines(finding.layout, indent="  ")
    warnings = _warning_lines(finding, sources_dir)
    lines += warnings if warnings else ["  - warnings: none"]
    return lines


def render_report(
    corpus: dict[str, Finding],
    sources: dict[str, Source],
    manifest,
    result: RouteResult,
    sources_dir: Path | str,
    *,
    gap_state: dict | None = None,
    title: str | None = None,
) -> str:
    """Render the per-slice knowledge report as markdown. Deterministic, no LLM, no synthesis."""
    sources_dir = Path(sources_dir)
    head = title or manifest.slice or "slice"
    reasons = manifest.binding_reasons()
    lines = [
        f"# Knowledge report — {head}",
        "",
        "_Rendered by `caramel report` from verified artifacts. No model synthesis: every line is "
        "transcribed or mechanically derived from a finding, source, gate verdict, or loop-state file._",
        "",
    ]

    if result.task_scope is not None:
        ts: TaskScope = result.task_scope
        axes = []
        if ts.device_family:
            axes.append(f"device={ts.device_family}")
        if ts.silicon_revision:
            axes.append(f"revision={ts.silicon_revision}")
        if ts.as_of:
            axes.append(f"as-of={ts.as_of}")
        lines += [f"## Task scope: {', '.join(axes) or '(empty)'}", ""]

    lines += [
        "## Manifest coverage",
        "",
        f"Coverage: **{manifest.coverage.value}**",
    ]
    if manifest.coverage_note:
        lines.append(f"Coverage note: {manifest.coverage_note}")
    lines.append("")

    lines += ["## Claims this slice's code rests on", ""]
    routed = sorted(result.invariant + result.generative)
    if not routed:
        lines.append("(no routable claims)")
    for fid in routed:
        lines += _claim_block(corpus[fid], sources, sources_dir)
        lines.append("")

    if result.adjacent:
        lines += ["## Adjacent — verified but adjudicated out of scope for this slice (not used)", ""]
        for fid in result.adjacent:
            lines.append(f"- {fid}: {reasons.get(fid, '(none recorded)')}")
        lines.append("")

    if result.scope_excluded:
        lines += ["## Excluded by the task scope (do not use for this task)", ""]
        for fid in result.scope_excluded:
            lines.append(f"- {fid}: {result.scope_reasons.get(fid, '(none recorded)')}")
        lines.append("")

    if result.flagged:
        lines += ["## Withheld — not routable (dirty / unverified)", ""]
        for fid in result.flagged:
            lines.append(f"- {fid}")
        lines.append("")

    overrides = sorted(
        (fid, corpus[fid].supersedes) for fid in corpus if corpus[fid].supersedes
    )
    if overrides:
        lines += ["## Overrides applied", ""]
        for fid, superseded in overrides:
            lines.append(f"- {fid} supersedes {superseded}")
        lines.append("")

    lines += ["## Gaps & resolution", ""]
    if gap_state is None:
        lines.append("(no gap-loop state supplied; run `caramel gaps run --out <dir>` to record one)")
    else:
        term = gap_state.get("termination", {})
        lines.append(
            f"Loop terminated: **{term.get('reason', '?')}** after "
            f"{term.get('iterations_run', '?')} iteration(s)."
        )
        unresolved = gap_state.get("unresolved_gaps", [])
        if unresolved:
            lines.append("")
            lines.append("Unresolved gaps (queued for ask_expert):")
            for gap in unresolved:
                lines.append(f"- {gap.get('kind', '?')}: {gap.get('question', '')}")
        else:
            lines.append("")
            lines.append(
                "No gaps remained at termination. (Fixpoint proves no new findings emerged — "
                "not that coverage is complete.)"
            )
        lines.append("")
        lines.append(
            "Resolved facts appear as routed claims above; each carries its own provenance "
            "(source, reliability tier, and any self-check warning), so the rung that resolved it "
            "is visible in that claim's evidence line."
        )
    lines.append("")

    return "\n".join(lines) + "\n"
