"""Thin CLI — caramel command group.

`caramel validate <path>` runs the Tier-1 validators + the verified-eligibility gate over a
finding file and prints a verdict. `caramel gate verify <path>` runs the gate alone and lists any
failing checklist items. Both are deterministic and offline.
"""
from __future__ import annotations

import sys
from pathlib import Path

import frontmatter
import typer

from caramel.gate import verify_eligibility
from caramel.graph import build_graph
from caramel.model import ClaimRole, Finding
from caramel.citegate import check_cite_or_flag, load_symbol_manifest, write_verdict_file
from caramel.propagate import (
    check_synthesis_floor,
    compute_dirty,
    detect_cycles,
    load_sources,
)
from caramel.report import render_report
from caramel.askexpert import capture_answer
from caramel.gaploop import run_gap_loop, write_ask_expert_queue, write_loop_state
from caramel.packet import render_gap_spec, render_packet
from caramel.route import build_corpus_graph, load_corpus, load_manifest, route
from caramel.scope import TaskScope
from caramel.validate import DEFAULT_SOURCES_DIR, validate

DEFAULT_FINDINGS_DIR = Path("knowledge/findings")

app = typer.Typer(
    name="caramel",
    help="Caramel knowledge-core CLI",
    no_args_is_help=True,
)
gate_app = typer.Typer(help="Verified-eligibility gate commands.")
app.add_typer(gate_app, name="gate")
gaps_app = typer.Typer(help="Gap-filling loop commands.")
app.add_typer(gaps_app, name="gaps")


def _load_finding(path: Path) -> Finding:
    """Load and schema-validate a finding file, or exit non-zero with a message."""
    if not path.exists():
        typer.echo(f"ERROR: file not found: {path}", err=True)
        raise typer.Exit(code=1)
    post = frontmatter.load(str(path))
    try:
        return Finding(**dict(post.metadata))
    except Exception as exc:  # noqa: BLE001
        typer.echo(f"ERROR: schema parse failed: {exc}", err=True)
        raise typer.Exit(code=1) from exc


_SOURCES_DIR_OPTION = typer.Option(
    DEFAULT_SOURCES_DIR,
    "--sources-dir",
    help="Directory of S-*.md source files for the excerpt-hash floor.",
)


def _route_slice(
    slice_manifest: Path,
    findings_dir: Path,
    sources_dir: Path,
    task_scope: TaskScope | None = None,
):
    """Load a slice manifest + corpus, compute dirty, and route — the shared slice pipeline.

    Trust boundary for the slice-consuming commands: a missing manifest file or an empty/missing
    findings dir is a clean CLI error, never a traceback or a silently empty packet.
    """
    if not slice_manifest.exists():
        typer.echo(f"ERROR: slice manifest not found: {slice_manifest}", err=True)
        raise typer.Exit(code=1)
    corpus = load_corpus(findings_dir) if Path(findings_dir).is_dir() else {}
    if not corpus:
        typer.echo(f"ERROR: no findings loaded from: {findings_dir}", err=True)
        raise typer.Exit(code=1)
    slice_meta = load_manifest(slice_manifest)
    sources = load_sources(sources_dir) if Path(sources_dir).is_dir() else {}
    dirty = compute_dirty(corpus, sources, sources_dir)
    result = route(build_corpus_graph(corpus), slice_meta, dirty=dirty, task_scope=task_scope)
    return slice_meta, corpus, result


def _task_scope(device: str | None, revision: str | None, as_of: str | None) -> TaskScope | None:
    """Build a TaskScope from CLI options, or None when no scope axis was supplied."""
    scope = TaskScope(device_family=device, silicon_revision=revision, as_of=as_of)
    return None if scope.is_empty() else scope


_DEVICE_OPTION = typer.Option(None, "--device", help="Task scope: device family (e.g. 'SAM E70').")
_REVISION_OPTION = typer.Option(None, "--revision", help="Task scope: silicon revision (e.g. 'B').")
_AS_OF_OPTION = typer.Option(None, "--as-of", help="Task scope: as-of date YYYY-MM-DD for validity.")


@app.command(name="validate")
def validate_cmd(
    path: Path = typer.Argument(..., help="Path to a finding .md file"),
    sources_dir: Path = _SOURCES_DIR_OPTION,
) -> None:
    """Validate a finding file (Tier-1 validators + verified-eligibility gate)."""
    finding = _load_finding(path)
    graph = build_graph(finding)
    node_count = graph.number_of_nodes()

    result = validate(graph, sources_dir)
    gate_result = verify_eligibility(finding, sources_dir)

    # `validate` reports Tier-1 *validity*; the verdict and exit code key off that alone. Gate
    # eligibility is reported for information — a valid draft is legitimately not yet eligible —
    # and is the exit-affecting concern of `gate verify`, not `validate`.
    status_line = "PASS" if result.ok else "FAIL"
    typer.echo(
        f"[caramel] validate {path.name} "
        f"| id={finding.id} status={finding.status.value} "
        f"| graph_nodes={node_count} "
        f"| tier1={'ok' if result.ok else 'fail'} "
        f"| gate={'eligible' if gate_result.eligible else 'ineligible'} "
        f"| verdict={status_line}"
    )
    # Advisory warnings (e.g. review_required) do not fail validation, but are always surfaced.
    for warning in result.warnings:
        typer.echo(f"  ! {warning}", err=True)
    if not gate_result.eligible:
        for item in gate_result.failing_items:
            typer.echo(f"  i gate-ineligible: {item}", err=True)
    if not result.ok:
        for err in result.errors:
            typer.echo(f"  - {err}", err=True)
        sys.exit(1)


@gate_app.command(name="verify")
def gate_verify_cmd(
    path: Path = typer.Argument(..., help="Path to a finding .md file"),
    sources_dir: Path = _SOURCES_DIR_OPTION,
) -> None:
    """Run the verified-eligibility checklist and list any failing items (computed, not prompted)."""
    finding = _load_finding(path)
    gate_result = verify_eligibility(finding, sources_dir)
    verdict = "eligible" if gate_result.eligible else "ineligible"
    typer.echo(f"[caramel] gate verify {path.name} | id={finding.id} | {verdict}")
    for note in gate_result.review_notes:
        typer.echo(f"  ! {note}", err=True)
    if not gate_result.eligible:
        for item in gate_result.failing_items:
            typer.echo(f"  - {item}", err=True)
        sys.exit(1)


@gate_app.command(name="cite-or-flag")
def gate_cite_or_flag_cmd(
    manifest: Path = typer.Option(..., "--manifest", help="Manifest of declared domain-critical symbols."),
    findings_dir: Path = typer.Option(
        DEFAULT_FINDINGS_DIR, "--findings-dir", help="Directory of finding .md files."
    ),
    sources_dir: Path = typer.Option(
        DEFAULT_SOURCES_DIR, "--sources-dir", help="Directory of S-*.md source files."
    ),
    slice_manifest: Path = typer.Option(
        None,
        "--slice-manifest",
        help="Slice manifest supplying binding quarantine + coverage (P3-S03). Optional.",
    ),
    out: Path = typer.Option(None, "--out", help="Write the machine-readable verdict file here."),
) -> None:
    """Block code whose domain-critical symbols neither cite a verified finding nor flag an assumption."""
    symbols = load_symbol_manifest(manifest)
    corpus = load_corpus(findings_dir)
    sources = load_sources(sources_dir) if Path(sources_dir).is_dir() else {}
    dirty = compute_dirty(corpus, sources, sources_dir)
    adjacent: frozenset[str] = frozenset()
    coverage = "unassessed"
    if slice_manifest is not None:
        slice_meta = load_manifest(slice_manifest)
        adjacent = frozenset(slice_meta.adjacent_ids())
        coverage = slice_meta.coverage.value
    result = check_cite_or_flag(symbols, corpus, dirty, adjacent=adjacent, coverage=coverage)
    verdict = "pass" if result.passed else "FAIL"
    typer.echo(f"[caramel] cite-or-flag {manifest.name} | {verdict} | coverage={coverage}")
    for note in result.review_notes:
        typer.echo(f"  ! {note}", err=True)
    for label in result.uncited:
        typer.echo(f"  - uncited: {label}", err=True)
    for label in result.blocked:
        typer.echo(f"  - blocked (dirty/unverified finding): {label}", err=True)
    for label in result.out_of_scope:
        typer.echo(f"  - out_of_scope (cites a quarantined adjacent-bound finding): {label}", err=True)
    for label in result.coverage_assumption_missing:
        typer.echo(f"  - coverage_assumption_missing (coverage incomplete, no assumption flag): {label}", err=True)
    if out is not None:
        write_verdict_file(result, out)
    if not result.passed:
        sys.exit(1)


@app.command(name="route")
def route_cmd(
    slice_manifest: Path = typer.Option(..., "--slice", help="Path to a slice manifest (seeds)."),
    findings_dir: Path = typer.Option(
        DEFAULT_FINDINGS_DIR, "--findings-dir", help="Directory of finding .md files."
    ),
    sources_dir: Path = typer.Option(
        DEFAULT_SOURCES_DIR, "--sources-dir", help="Directory of S-*.md source files."
    ),
    device: str = _DEVICE_OPTION,
    revision: str = _REVISION_OPTION,
    as_of: str = _AS_OF_OPTION,
) -> None:
    """Route a slice: generative/invariant closure + flagged + quarantined adjacent (P3-S03)."""
    slice_meta, _corpus, result = _route_slice(
        slice_manifest, findings_dir, sources_dir, _task_scope(device, revision, as_of)
    )
    typer.echo(
        f"[caramel] route {slice_manifest.name} | seeds={slice_meta.seeds} "
        f"| bindings={result.binding_status} | coverage={result.coverage}"
    )
    typer.echo(f"  generative: {result.generative}")
    typer.echo(f"  invariant:  {result.invariant}")
    typer.echo(f"  flagged:    {result.flagged}")
    typer.echo(f"  adjacent:   {result.adjacent}")
    if result.scope_excluded:
        typer.echo(f"  scope_excluded: {result.scope_excluded}")
        for fid in result.scope_excluded:
            typer.echo(f"    - {fid}: {result.scope_reasons[fid]}")
    if result.coverage_note:
        typer.echo(f"  coverage_note: {result.coverage_note}")


@app.command(name="packet")
def packet_cmd(
    slice_manifest: Path = typer.Option(..., "--slice", help="Path to a slice manifest."),
    findings_dir: Path = typer.Option(
        DEFAULT_FINDINGS_DIR, "--findings-dir", help="Directory of finding .md files."
    ),
    sources_dir: Path = typer.Option(
        DEFAULT_SOURCES_DIR, "--sources-dir", help="Directory of S-*.md source files."
    ),
    title: str | None = typer.Option(None, "--title", help="Packet heading (default: the slice name)."),
    ids: str = typer.Option(
        "finding", "--ids", help="Claim citation style: 'finding' (id, product) or 'locator'."
    ),
    out: Path | None = typer.Option(None, "--out", help="Write the packet markdown here (default: stdout)."),
    gaps_out: Path | None = typer.Option(None, "--gaps-out", help="Write the gap-spec JSON here."),
    device: str = _DEVICE_OPTION,
    revision: str = _REVISION_OPTION,
    as_of: str = _AS_OF_OPTION,
) -> None:
    """Render the coder-facing packet (and optionally the gap spec) for a slice (P3-S04)."""
    if ids not in ("finding", "locator"):
        typer.echo(f"ERROR: --ids must be 'finding' or 'locator': {ids}", err=True)
        raise typer.Exit(code=1)
    slice_meta, corpus, result = _route_slice(
        slice_manifest, findings_dir, sources_dir, _task_scope(device, revision, as_of)
    )
    packet = render_packet(corpus, slice_meta, result, title=title, id_style=ids)
    # newline="\n" pins byte-identical output across platforms (E-09.6); default translation
    # would write CRLF on Windows and break hash/freeze comparisons.
    if out is not None:
        out.write_text(packet, encoding="utf-8", newline="\n")
        typer.echo(f"[caramel] packet {slice_manifest.name} | wrote {out} | coverage={result.coverage}")
    else:
        typer.echo(packet, nl=False)
    if gaps_out is not None:
        gaps_out.write_text(render_gap_spec(slice_meta, result), encoding="utf-8", newline="\n")
        typer.echo(f"[caramel] gap-spec {slice_manifest.name} | wrote {gaps_out}")


@app.command(name="report")
def report_cmd(
    slice_manifest: Path = typer.Option(..., "--slice", help="Path to a slice manifest."),
    findings_dir: Path = typer.Option(
        DEFAULT_FINDINGS_DIR, "--findings-dir", help="Directory of finding .md files."
    ),
    sources_dir: Path = typer.Option(
        DEFAULT_SOURCES_DIR, "--sources-dir", help="Directory of S-*.md source files."
    ),
    out: Path | None = typer.Option(None, "--out", help="Write the report markdown here (default: stdout)."),
    gap_state: Path | None = typer.Option(None, "--gap-state", help="A gap-loop-state.json to include."),
    device: str = _DEVICE_OPTION,
    revision: str = _REVISION_OPTION,
    as_of: str = _AS_OF_OPTION,
) -> None:
    """Render the per-slice knowledge report from verified artifacts (P5-S08). No LLM."""
    slice_meta, corpus, result = _route_slice(
        slice_manifest, findings_dir, sources_dir, _task_scope(device, revision, as_of)
    )
    sources = load_sources(sources_dir) if Path(sources_dir).is_dir() else {}
    state = None
    if gap_state is not None:
        if not gap_state.exists():
            typer.echo(f"ERROR: gap-state file not found: {gap_state}", err=True)
            raise typer.Exit(code=1)
        import json

        state = json.loads(gap_state.read_text(encoding="utf-8"))
    report = render_report(corpus, sources, slice_meta, result, sources_dir, gap_state=state)
    if out is not None:
        out.write_text(report, encoding="utf-8", newline="\n")
        typer.echo(f"[caramel] report {slice_manifest.name} | wrote {out}")
    else:
        typer.echo(report, nl=False)


@app.command(name="propagate")
def propagate_cmd(
    findings_dir: Path = typer.Option(
        DEFAULT_FINDINGS_DIR, "--findings-dir", help="Directory of finding .md files."
    ),
    sources_dir: Path = typer.Option(
        DEFAULT_SOURCES_DIR, "--sources-dir", help="Directory of S-*.md source files."
    ),
) -> None:
    """Compute the JTMS dirty set + cycle / synthesis-floor violations over a corpus."""
    corpus = load_corpus(findings_dir)
    sources = load_sources(sources_dir) if Path(sources_dir).is_dir() else {}
    dirty = compute_dirty(corpus, sources)
    cycles = detect_cycles(corpus)
    floor = check_synthesis_floor(corpus)
    typer.echo(f"[caramel] propagate {findings_dir} | dirty={sorted(dirty)}")
    for err in cycles + floor:
        typer.echo(f"  - {err}", err=True)
    if cycles or floor:
        sys.exit(1)


@gaps_app.command(name="run")
def gaps_run_cmd(
    slice_manifest: Path = typer.Option(..., "--slice", help="Path to a slice manifest."),
    findings_dir: Path = typer.Option(
        DEFAULT_FINDINGS_DIR, "--findings-dir", help="Directory of finding .md files."
    ),
    sources_dir: Path = typer.Option(
        DEFAULT_SOURCES_DIR, "--sources-dir", help="Directory of S-*.md source files."
    ),
    out: Path = typer.Option(..., "--out", help="Directory for gap-loop-state.json + ask-expert-queue.json."),
    budget: int = typer.Option(1, "--budget", help="Hard cap on loop iterations (>=1)."),
    device: str = _DEVICE_OPTION,
    revision: str = _REVISION_OPTION,
    as_of: str = _AS_OF_OPTION,
) -> None:
    """Drive the gap loop to a fixpoint or the budget cap; write loop state + ask_expert queue.

    Deterministic and offline: reads files, gates, routes, re-reads. Resolution rungs drop files
    between invocations; this command performs up to --budget bounded passes. Exit 0 on fixpoint,
    1 when gaps remain unresolved.
    """
    if not slice_manifest.exists():
        typer.echo(f"ERROR: slice manifest not found: {slice_manifest}", err=True)
        raise typer.Exit(code=1)
    if not Path(findings_dir).is_dir():
        typer.echo(f"ERROR: findings dir not found: {findings_dir}", err=True)
        raise typer.Exit(code=1)
    if budget < 1:
        typer.echo(f"ERROR: --budget must be >= 1: {budget}", err=True)
        raise typer.Exit(code=1)
    out.mkdir(parents=True, exist_ok=True)
    result = run_gap_loop(
        findings_dir,
        sources_dir,
        slice_manifest,
        budget=budget,
        task_scope=_task_scope(device, revision, as_of),
    )
    write_loop_state(result, out / "gap-loop-state.json")
    write_ask_expert_queue(result, out / "ask-expert-queue.json")
    typer.echo(
        f"[caramel] gaps run {slice_manifest.name} | {result.termination_reason} "
        f"| iterations={result.iterations_run} | unresolved={len(result.unresolved_gaps)}"
    )
    for gap in result.unresolved_gaps:
        typer.echo(f"  ? {gap['kind']}: {gap['question']}", err=True)
    if not result.reached_fixpoint:
        sys.exit(1)


@gaps_app.command(name="answer")
def gaps_answer_cmd(
    slug: str = typer.Option(..., "--slug", help="Filename-safe id component (e.g. 'fbtp-layout')."),
    answer: str = typer.Option(..., "--answer", help="The expert's answer (recorded verbatim)."),
    by: str = typer.Option(..., "--by", help="Who attested."),
    at: str = typer.Option(..., "--at", help="When attested (YYYY-MM-DD)."),
    claim: str = typer.Option(None, "--claim", help="Declarative claim text (default: the answer)."),
    question: str = typer.Option(None, "--question", help="The gap question being answered."),
    role: str = typer.Option("generative", "--role", help="generative | invariant | constraint."),
    rationale: str = typer.Option(None, "--rationale", help="Non-vacuity rationale (invariant/constraint)."),
    findings_dir: Path = typer.Option(
        DEFAULT_FINDINGS_DIR, "--findings-dir", help="Where to write the claim .md."
    ),
    sources_dir: Path = typer.Option(
        DEFAULT_SOURCES_DIR, "--sources-dir", help="Where to write the attestation S-*.md."
    ),
) -> None:
    """Capture an expert answer as an attestation source + a gated claim (P5-S04).

    The claim is written `verified` only if it passes the eligibility gate, else `draft`. Offline,
    deterministic. Exit 0 when the captured claim is verified-eligible, 1 when it stays draft.
    """
    try:
        claim_role = ClaimRole(role)
    except ValueError:
        typer.echo(f"ERROR: --role must be generative|invariant|constraint: {role}", err=True)
        raise typer.Exit(code=1) from None
    try:
        result = capture_answer(
            slug, answer, by=by, at=at, findings_dir=findings_dir, sources_dir=sources_dir,
            claim_text=claim, question=question, role=claim_role, rationale=rationale,
        )
    except ValueError as exc:
        typer.echo(f"ERROR: {exc}", err=True)
        raise typer.Exit(code=1) from exc
    typer.echo(
        f"[caramel] gaps answer {slug} | source={result.source_path.name} "
        f"| claim={result.claim_path.name} | status={result.status}"
    )
    for item in result.failing_items:
        typer.echo(f"  i gate-ineligible (stays draft): {item}", err=True)
    if result.status != "verified":
        sys.exit(1)


@app.command(name="version")
def version_cmd() -> None:
    """Print the caramel version."""
    from importlib.metadata import version as pkg_version

    typer.echo(f"caramel {pkg_version('caramel')}")
