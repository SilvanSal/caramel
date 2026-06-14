"""Build the Arm-C context packet from caramel's router.

Run inside the environment where the `caramel` package is installed:

    python demo/scicode_psd/experiment/build_packet.py

Then `_protocol/verify_arm_c.py scicode_psd` must assert byte-equality with the committed
`arm-C-context.md` before any Arm C run is counted (EXPERIMENT-PROTOCOL.md §3).
"""
from __future__ import annotations

from pathlib import Path

from caramel.propagate import compute_dirty, load_sources
from caramel.route import build_corpus_graph, load_corpus, load_manifest, route

DEMO = Path(__file__).resolve().parents[1]
FINDINGS = DEMO / "findings"
SOURCES = DEMO / "sources"
MANIFEST = DEMO / "manifests" / "psd-periodogram-slice.md"


def _cite(finding) -> str:
    cites = ", ".join(f"{sb.id}#{sb.locator}" for sb in finding.supported_by) or "(no source)"
    return f"- [{finding.claim_role.value}] {finding.claim}  (cite: {cites})"


def build() -> str:
    corpus = load_corpus(FINDINGS)
    sources = load_sources(SOURCES)
    dirty = compute_dirty(corpus, sources, SOURCES)
    result = route(build_corpus_graph(corpus), load_manifest(MANIFEST), dirty=dirty)

    lines = [
        "# Arm C - routed atomic findings (cite-or-flag packet)",
        "",
        "(Give the agent task.md + the verified claims below. Each is source-cited.)",
        "",
        "## Verified domain claims for this slice",
        "",
    ]
    for fid in result.invariant + result.generative:
        lines.append(_cite(corpus[fid]))
    if result.flagged:
        lines += ["", "## Flagged (NOT trustworthy - do not rely on):", *[f"- {fid}" for fid in result.flagged]]
    return "\n".join(lines) + "\n"


if __name__ == "__main__":
    out = DEMO / "experiment" / "arm-C-context.md"
    out.write_text(build(), encoding="utf-8")
    print(f"wrote {out}")
    print(build())
