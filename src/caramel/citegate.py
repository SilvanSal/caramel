"""Cite-or-flag gate over generated code (P3-S01, US-06).

Every declared domain-critical symbol must either cite a `verified` (non-dirty) finding via an
`implemented_by` link, or be covered by a flagged `assumption`. Otherwise the gate blocks the merge
(non-negotiable #2). An `implements` edge to a dirty/disputed finding is gate-blocking; an optional
`honor_verdict` is surfaced for review but never hard-gates (RF-021). Deterministic and offline;
domain-critical symbols come only from the manifest (no hidden semantic scanner).
"""
from __future__ import annotations

import json
from dataclasses import dataclass, field
from pathlib import Path

import frontmatter

from caramel.model import Finding, ImplementedByRelation, NodeType, StatusEnum

Symbol = tuple[str, str]  # (path, symbol)

# Relations that count as a *citation* (vs. an explicit assumption flag).
_CITING_RELATIONS = (
    ImplementedByRelation.implements,
    ImplementedByRelation.constrains,
    ImplementedByRelation.tests,
)


@dataclass
class CiteFlagResult:
    passed: bool = True
    cited: list[str] = field(default_factory=list)
    flagged: list[str] = field(default_factory=list)
    uncited: list[str] = field(default_factory=list)
    blocked: list[str] = field(default_factory=list)
    review_notes: list[str] = field(default_factory=list)
    # per-symbol status, for the verdict file
    symbols: list[dict] = field(default_factory=list)


def load_symbol_manifest(path: Path | str) -> list[Symbol]:
    """Return the declared domain-critical `(path, symbol)` pairs from a manifest's frontmatter."""
    meta = dict(frontmatter.load(str(path)).metadata)
    return [(s["path"], s["symbol"]) for s in meta.get("symbols", [])]


def _matches(finding: Finding, sym: Symbol) -> list:
    """implemented_by entries of *finding* matching the (path, symbol)."""
    path, symbol = sym
    return [ib for ib in finding.implemented_by if ib.path == path and ib.symbol == symbol]


def check_cite_or_flag(
    symbols: list[Symbol],
    findings: dict[str, Finding],
    dirty: set[str],
) -> CiteFlagResult:
    """Run the cite-or-flag gate over the declared *symbols*. Deterministic; sorted outputs."""
    result = CiteFlagResult()
    for sym in sorted(set(symbols)):
        path, name = sym
        label = f"{path}::{name}"
        cite_impl: list[str] = []
        assume_impl: list[str] = []
        dirty_impl: list[str] = []
        for fid in sorted(findings):
            finding = findings[fid]
            entries = _matches(finding, sym)
            if not entries:
                continue
            verified_clean = finding.status == StatusEnum.verified and fid not in dirty
            for ib in entries:
                if ib.honor_verdict is not None:
                    result.review_notes.append(
                        f"{label}: honor_verdict '{ib.honor_verdict.value}' on {fid} (review-assist)"
                    )
                if ib.relation == ImplementedByRelation.assumes or finding.type == NodeType.assumption:
                    if verified_clean or finding.type == NodeType.assumption:
                        assume_impl.append(fid)
                elif ib.relation in _CITING_RELATIONS:
                    (cite_impl if verified_clean else dirty_impl).append(fid)

        if cite_impl:
            status = "cited"
            result.cited.append(label)
        elif dirty_impl:
            status = "blocked"
            result.blocked.append(label)
        elif assume_impl:
            status = "flagged"
            result.flagged.append(label)
        else:
            status = "uncited"
            result.uncited.append(label)
        result.symbols.append({"path": path, "symbol": name, "status": status})

    result.passed = not result.uncited and not result.blocked
    return result


def write_verdict_file(result: CiteFlagResult, path: Path | str) -> None:
    """Write a deterministic, machine-readable verdict file (sorted) for the reviewer/orchestrator."""
    payload = {
        "passed": result.passed,
        "symbols": sorted(result.symbols, key=lambda s: (s["symbol"], s["path"])),
        "review_notes": sorted(result.review_notes),
    }
    Path(path).write_text(
        json.dumps(payload, indent=2, sort_keys=True, ensure_ascii=True) + "\n",
        encoding="utf-8",
    )
