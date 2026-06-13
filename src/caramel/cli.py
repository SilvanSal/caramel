"""Thin CLI — caramel command group.

Walking skeleton: `caramel validate <path>` exercises the full pipe once:
  frontmatter parse → pydantic model → NetworkX graph → stub validator
  → stub gate → print verdict.

Typer collapses a single sub-command into the root command unless
invoke_without_command=True **and** a sub-command group is present.
We add a dummy `version` command to keep the group shape so `validate`
stays a genuine sub-command reachable as `caramel validate <path>`.
"""
from __future__ import annotations

import sys
from pathlib import Path

import frontmatter
import typer

from caramel.gate import gate
from caramel.graph import build_graph
from caramel.model import Finding
from caramel.validate import validate

app = typer.Typer(
    name="caramel",
    help="Caramel knowledge-core CLI",
    no_args_is_help=True,
)


@app.command(name="validate")
def validate_cmd(
    path: Path = typer.Argument(..., help="Path to a finding .md file"),
) -> None:
    """Validate a finding file (skeleton: stub Tier-1 + stub gate)."""
    if not path.exists():
        typer.echo(f"ERROR: file not found: {path}", err=True)
        raise typer.Exit(code=1)

    # 1. Parse frontmatter
    post = frontmatter.load(str(path))
    metadata: dict = dict(post.metadata)

    # 2. Build pydantic model (proves frontmatter → pydantic round-trip)
    try:
        finding = Finding(**metadata)
    except Exception as exc:  # noqa: BLE001
        typer.echo(f"ERROR: schema parse failed: {exc}", err=True)
        raise typer.Exit(code=1) from exc

    # 3. Build 1-node NetworkX graph
    graph = build_graph(finding)
    node_count = graph.number_of_nodes()

    # 4. STUB Tier-1 validator
    result = validate(graph)

    # 5. STUB verified-gate
    gate_result = gate(graph, finding.id)

    # 6. Print verdict
    status_line = "PASS" if (result.ok and gate_result.eligible) else "FAIL"
    typer.echo(
        f"[caramel] validate {path.name} "
        f"| id={finding.id} status={finding.status} "
        f"| graph_nodes={node_count} "
        f"| tier1={'ok' if result.ok else 'fail'} "
        f"| gate={'eligible' if gate_result.eligible else 'ineligible'} "
        f"| verdict={status_line}"
    )
    # Advisory warnings (e.g. review_required) do not fail validation, but are always surfaced.
    for warning in result.warnings:
        typer.echo(f"  ! {warning}", err=True)
    if not result.ok or not gate_result.eligible:
        for err in result.errors:
            typer.echo(f"  - {err}", err=True)
        for item in gate_result.failing_items:
            typer.echo(f"  - gate: {item}", err=True)
        sys.exit(1)


@app.command(name="version")
def version_cmd() -> None:
    """Print the caramel version."""
    from importlib.metadata import version as pkg_version

    typer.echo(f"caramel {pkg_version('caramel')}")
