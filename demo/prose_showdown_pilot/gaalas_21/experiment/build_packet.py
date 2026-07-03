"""Build the Arm-C context packet from caramel's router (v4 Prose Showdown pilot).

Run inside the project uv env:

    uv run python demo/prose_showdown_pilot/gaalas_21/experiment/build_packet.py

The packet must be byte-verified against the committed arm-C-context.md before any
counted Arm C run (EXPERIMENT-PROTOCOL.md §3 pinning; verify by re-running this script
and diffing, or via _protocol/verify_arm_c.py with candidate path
prose_showdown_pilot/gaalas_21).
"""
from __future__ import annotations

from pathlib import Path

from caramel.propagate import compute_dirty, load_sources
from caramel.route import build_corpus_graph, load_corpus, load_manifest, route

CAND = Path(__file__).resolve().parents[1]
FINDINGS = CAND / "findings"
SOURCES = CAND / "sources_annotated"
MANIFEST = CAND / "manifests" / "slice.md"


def _cite(finding) -> str:
    cites = ", ".join(f"{sb.id}#{sb.locator}" for sb in finding.supported_by) or "(no source)"
    scope = ""
    body = finding.body if hasattr(finding, "body") else ""
    return f"- [{finding.claim_role.value}] {finding.claim}  (cite: {cites})"


def build() -> str:
    corpus = load_corpus(FINDINGS)
    sources = load_sources(SOURCES)
    dirty = compute_dirty(corpus, sources, SOURCES)
    result = route(build_corpus_graph(corpus), load_manifest(MANIFEST), dirty=dirty)

    lines = [
        "# Arm C - routed atomic findings (cite-or-flag packet)",
        "",
        "(Verified, source-cited atomic claims routed for this slice. Each claim states its",
        "own scope; rely only on claims whose scope matches the task, and cite the claim you",
        "implement. If a needed fact is not covered by any claim below, surface that as an",
        "explicit assumption instead of inventing it.)",
        "",
        "## Verified domain claims for this slice",
        "",
    ]
    for fid in result.invariant + result.generative:
        f = corpus[fid]
        lines.append(_cite(f))
        # carry the finding's scope note (from its body) so the packet keeps claim scopes
        body_text = getattr(f, "body", "") or ""
        for ln in body_text.splitlines():
            if ln.strip().startswith("Scope stated by the source:"):
                lines.append(f"  {ln.strip()}")
    if result.flagged:
        lines += ["", "## Flagged (NOT trustworthy - do not rely on):", *[f"- {fid}" for fid in result.flagged]]
    return "\n".join(lines) + "\n"


if __name__ == "__main__":
    out = CAND / "experiment" / "arm-C-context.md"
    out.write_text(build(), encoding="utf-8")
    print(f"wrote {out}")
    print(build())
