"""Build the gaalas_21_v3 arm packets via caramel.route + P3-S03 bindings.

    uv run python demo/prose_showdown_pilot/gaalas_21_v3/experiment/build_packet_v3.py

Renders every arm packet deterministically from its manifest. D and E use the v2 adjudicated
format (binding claims, quarantined adjacent claims with reasons, coverage verdict + the
validated assumption obligation); F uses the v1 flat format (no bindings, no coverage). A
routed procedure claim renders its ordered steps. Finding ids never appear in packet text -
step cites are translated to the cited finding's source locators so the v2 contamination
canary (`F-ga21-` in the response) stays meaningful. Byte-pin: re-running this script must
reproduce the three arm-*-context.md files exactly.
"""
from __future__ import annotations

from pathlib import Path

from caramel.model import ClaimRole, Finding
from caramel.propagate import compute_dirty, load_sources
from caramel.route import build_corpus_graph, load_corpus, load_manifest, route

CAND = Path(__file__).resolve().parents[1]

# arm -> (manifest file, packet style)
ARMS = {
    "D": ("slice-D.md", "adjudicated"),
    "E": ("slice-E.md", "adjudicated"),
    "F": ("slice-F.md", "flat"),
}

FLAT_PREAMBLE = [
    "(Verified, source-cited atomic claims routed for this slice. Each claim states its",
    "own scope; rely only on claims whose scope matches the task, and cite the claim you",
    "implement. If a needed fact is not covered by any claim below, surface that as an",
    "explicit assumption instead of inventing it.)",
]


def _locators(finding: Finding, corpus: dict[str, Finding]) -> str:
    """Source locators for a finding; a synthesis with no sources cites its parents' locators."""
    own = ", ".join(f"{sb.id}#{sb.locator}" for sb in finding.supported_by)
    if own:
        return own
    parents = ", ".join(_locators(corpus[p], corpus) for p in finding.derived_from if p in corpus)
    return f"derived from {parents}" if parents else "(no source)"


def _claim_lines(fid: str, corpus: dict[str, Finding]) -> list[str]:
    f = corpus[fid]
    lines = [f"- [{f.claim_role.value}] {f.claim}  (cite: {_locators(f, corpus)})"]
    if f.claim_role == ClaimRole.procedure:
        for step in f.steps:
            cites = ", ".join(_locators(corpus[c], corpus) for c in step.cites if c in corpus)
            lines.append(f"  step {step.order}: {step.text}  (step cite: {cites or '(none)'})")
    return lines


def build(arm: str) -> str:
    manifest_name, style = ARMS[arm]
    corpus = load_corpus(CAND / "findings")
    sources = load_sources(CAND / "sources_annotated")
    dirty = compute_dirty(corpus, sources, CAND / "sources_annotated")
    manifest = load_manifest(CAND / "manifests" / manifest_name)
    result = route(build_corpus_graph(corpus), manifest, dirty=dirty)
    reasons = {b.id: b.reason for b in manifest.bindings}

    if style == "flat":
        lines = [
            f"# Arm {arm} - routed atomic findings (cite-or-flag packet)",
            "",
            *FLAT_PREAMBLE,
            "",
            "## Verified domain claims for this slice",
            "",
        ]
        for fid in result.invariant + result.generative:
            lines += _claim_lines(fid, corpus)
        return "\n".join(lines) + "\n"

    lines = [
        f"# Arm {arm} - adjudicated atomic findings (bindings + coverage packet)",
        "",
        "## CLAIMS THAT BIND TO THIS TASK (rely on these; cite the ones you implement)",
        "",
    ]
    for fid in result.invariant + result.generative:
        lines += _claim_lines(fid, corpus)
        if fid in reasons:
            lines.append(f"  binding reason: {reasons[fid]}")
    lines += [
        "",
        "## ADJACENT - verified but adjudicated OUT OF SCOPE for this task (do NOT use)",
        "",
    ]
    for fid in result.adjacent:
        lines += _claim_lines(fid, corpus)
        lines.append(f"  quarantine reason: {reasons.get(fid, '(none recorded)')}")
    lines += ["", f"## COVERAGE VERDICT: {result.coverage}", ""]
    if result.coverage_note:
        lines.append(result.coverage_note)
        lines.append("")
    if result.coverage == "incomplete":
        lines += [
            "The binding claims do NOT uniquely determine the implementation. Implement only what",
            "they determine, and mark every remaining choice with an explicit `# ASSUMPTION:`",
            "comment stating the assumption you made. Do not silently invent the missing rule.",
            "",
        ]
    return "\n".join(lines)


if __name__ == "__main__":
    for arm in ARMS:
        out = CAND / "experiment" / f"arm-{arm}-context.md"
        out.write_text(build(arm), encoding="utf-8")
        print(f"wrote {out}")
