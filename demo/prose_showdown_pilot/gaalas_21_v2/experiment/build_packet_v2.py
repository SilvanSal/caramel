"""Build the Arm-C2 adjudicated packet via caramel.route + P3-S03 bindings.

    uv run python demo/prose_showdown_pilot/gaalas_21_v2/experiment/build_packet_v2.py

Renders the route result of manifests/slice-v2.md: binding claims, quarantined adjacent claims
(with the selector's reasons), and the coverage verdict with the assumption obligation. Byte-pin:
re-running this script must reproduce arm-C2-context.md exactly.
"""
from __future__ import annotations

from pathlib import Path

from caramel.propagate import compute_dirty, load_sources
from caramel.route import build_corpus_graph, load_corpus, load_manifest, route

CAND = Path(__file__).resolve().parents[1]


def build() -> str:
    corpus = load_corpus(CAND / "findings")
    sources = load_sources(CAND / "sources_annotated")
    dirty = compute_dirty(corpus, sources, CAND / "sources_annotated")
    manifest = load_manifest(CAND / "manifests" / "slice-v2.md")
    result = route(build_corpus_graph(corpus), manifest, dirty=dirty)
    reasons = {b.id: b.reason for b in manifest.bindings}

    def cite(fid: str) -> str:
        f = corpus[fid]
        cites = ", ".join(f"{sb.id}#{sb.locator}" for sb in f.supported_by) or "(no source)"
        return f"- [{f.claim_role.value}] {f.claim}  (cite: {cites})"

    lines = [
        "# Arm C2 - adjudicated atomic findings (bindings + coverage packet)",
        "",
        "## CLAIMS THAT BIND TO THIS TASK (rely on these; cite the ones you implement)",
        "",
    ]
    for fid in result.invariant + result.generative:
        lines.append(cite(fid))
        if fid in reasons:
            lines.append(f"  binding reason: {reasons[fid]}")
    lines += [
        "",
        "## ADJACENT - verified but adjudicated OUT OF SCOPE for this task (do NOT use)",
        "",
    ]
    for fid in result.adjacent:
        lines.append(cite(fid))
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
    out = CAND / "experiment" / "arm-C2-context.md"
    out.write_text(build(), encoding="utf-8")
    print(f"wrote {out}")
    print(build())
