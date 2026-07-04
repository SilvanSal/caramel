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

from caramel.model import CoverageEnum, Finding, ImplementedByRelation, NodeType, StatusEnum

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
    # P3-S03: citations of quarantined (adjacent-bound) findings — blocking. A verified claim
    # cited outside its adjudicated scope is not warrant (pilot evidence: subjects cited routed
    # claims and still shipped wrong code).
    out_of_scope: list[str] = field(default_factory=list)
    # P3-S03: symbols cited-only under a slice declared `coverage: incomplete` — blocking.
    coverage_assumption_missing: list[str] = field(default_factory=list)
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
    adjacent: frozenset[str] | set[str] = frozenset(),
    coverage: str = CoverageEnum.unassessed.value,
) -> CiteFlagResult:
    """Run the cite-or-flag gate over the declared *symbols*. Deterministic; sorted outputs.

    P3-S03 additions:
    - *adjacent*: finding ids quarantined by the slice manifest (`binding: adjacent`). A citing
      relation to one is blocking (`out_of_scope`) even when the finding is verified and clean —
      true-in-its-own-scope is not warrant for this slice.
    - *coverage*: the slice's declared coverage. When `"incomplete"`, a symbol that only cites
      (no assumption flag) is blocking (`coverage_assumption_missing`): the routed claims do not
      determine the implementation, so the residue must be a visible assumption, not silent
      invention.
    """
    adjacent = frozenset(adjacent)
    result = CiteFlagResult()
    for sym in sorted(set(symbols)):
        path, name = sym
        label = f"{path}::{name}"
        cite_impl: list[str] = []
        assume_impl: list[str] = []
        dirty_impl: list[str] = []
        scope_impl: list[str] = []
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
                    if fid in adjacent:
                        scope_impl.append(fid)
                    elif verified_clean:
                        cite_impl.append(fid)
                    else:
                        dirty_impl.append(fid)

        if scope_impl:
            # Out-of-scope citation blocks regardless of other links: the diff relied on a
            # quarantined claim, and that reliance must be removed or re-adjudicated.
            status = "out_of_scope"
            result.out_of_scope.append(label)
        elif cite_impl:
            if coverage == CoverageEnum.incomplete.value and not assume_impl:
                status = "coverage_assumption_missing"
                result.coverage_assumption_missing.append(label)
            else:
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

    result.passed = (
        not result.uncited
        and not result.blocked
        and not result.out_of_scope
        and not result.coverage_assumption_missing
    )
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
