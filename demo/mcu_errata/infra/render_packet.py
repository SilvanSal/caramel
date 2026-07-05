"""Demo packet renderer for mcu_errata (D-phase W1c).

Reproduces the CARAMEL / CARAMEL-v2 packet format (`# CARAMEL Context` / `## Coverage` /
`## Bound Claims` / `## Quarantined Adjacent Claims` / `## Cite or Flag`) from this demo's bespoke
manifest + finding files, and PORTS the S06 structured register-layout field-table format by
calling the core `caramel.layout.render_layout_lines` for any bound claim that carries a `layout:`
block.

Why a demo renderer and not `caramel packet`: the live mcu_errata corpus predates and does not
conform to the core `caramel` Finding schema (claim_role: override, procedure-without-steps,
free-text contradiction_scan), so the core CLI cannot load it (see specs/EXECUTION-TRACKER.md
§B RESOLUTION). This script reads finding frontmatter leniently (dicts, not the strict Finding
model) but constructs the core `Layout` model — which validates independently — so the field
table is the *same code path* the core S06 renderer uses. Packets are labelled honestly:
"demo renderer, S06 table format".

Not a general tool: it parses only this demo's manifest markdown. No network, deterministic,
LF-pinned output (freeze/hash friendly).

P5-S09 (B-post B1): the worked-packing fix rides in through the core `render_layout_lines` this
script calls — the example is now composed only from `LayoutField.target` values and is omitted
when no field carries one (these corpus findings carry none), so a reset decomposition can no
longer anchor the subject on reset values (the T1 0/5 regression). The Cite-or-Flag prose below is
updated to match; frozen rendered packets under arm-contexts/ are NOT re-rendered.

Uptake experiment (tracker §D5, UPTAKE-RUNBOOK). Two delivery-only modes over the SAME bound
claims (no re-binding, no new knowledge):
  --mode v4   the B1-fixed rendering (default) → CARAMEL-v4.md. Identical claim content to v3;
              the only change is the worked-packing fix + the updated Cite-or-Flag prose.
  --mode chk  v4 rendering PLUS a final "## Constraints to satisfy (verify each before
              finalizing)" section → CARAMEL-v4chk.md. Every checklist line is ONE bound (applies)
              claim, id-stripped, restated verbatim as a checkbox obligation — derived 1:1 from
              the claim field, zero new facts, zero rephrasing beyond the `- [ ] ` template slot
              (else the arm would test content, not delivery). This is the axis-1 "obligation
              checklist" from specs/knowledge-core/packet-delivery.md.

Usage:
    python demo/mcu_errata/infra/render_packet.py --mode v4 \
        --manifest demo/mcu_errata/knowledge/manifests/T1.md \
        --findings demo/mcu_errata/knowledge/findings \
        --out demo/mcu_errata/arm-contexts/T1/CARAMEL-v4.md
"""
from __future__ import annotations

import argparse
import re
from pathlib import Path

import frontmatter

from caramel.layout import render_layout_lines
from caramel.model import Layout

_BINDING = re.compile(r"^-\s+(?P<id>F-[\w-]+):\s+(?P<kind>applies|adjacent)\.\s*(?P<reason>.*)$")
# Finding-id references (e.g. "(F-029)", "(F-same70-030)") must not leak into the packet the
# subject sees (CARAMEL-RUNBOOK: NO finding ids). Strip them from rendered prose only — the
# finding files are never edited, so W1a's no-claim-text-change invariant holds.
_ID_REF = re.compile(r"\s*\(?\bF-(?:same70-)?\d{3}\b\)?")


def strip_ids(text: str) -> str:
    """Remove finding-id references from packet prose and tidy the resulting whitespace."""
    cleaned = _ID_REF.sub("", text)
    cleaned = re.sub(r"\s{2,}", " ", cleaned)
    return cleaned.replace(" .", ".").replace(" ,", ",").replace(" )", ")").strip()


def parse_manifest(text: str) -> dict:
    """Parse the demo manifest markdown into coverage, coverage_note, and ordered bindings."""
    coverage = ""
    m = re.search(r"^coverage:\s*(\w+)\s*$", text, re.MULTILINE)
    if m:
        coverage = m.group(1)
    # coverage_note runs from the "coverage_note:" label to the next "## " heading.
    note = ""
    nm = re.search(r"^coverage_note:\s*(.*?)(?=^\s*##\s)", text, re.MULTILINE | re.DOTALL)
    if nm:
        note = " ".join(nm.group(1).split())
    bindings: list[dict] = []
    for line in text.splitlines():
        bm = _BINDING.match(line.strip())
        if bm:
            bindings.append(
                {"id": bm.group("id"), "kind": bm.group("kind"), "reason": bm.group("reason").strip()}
            )
    return {"coverage": coverage, "coverage_note": note, "bindings": bindings}


def load_findings(findings_dir: Path) -> dict[str, dict]:
    """Load every finding's frontmatter as a plain dict, keyed by id (lenient — no schema gate)."""
    out: dict[str, dict] = {}
    for f in sorted(findings_dir.glob("F-*.md")):
        md = frontmatter.load(f).metadata
        out[md["id"]] = md
    return out


def _locators(finding: dict) -> str:
    return ", ".join(str(s.get("locator", "")) for s in finding.get("supported_by", []))


def render_checklist(manifest: dict, findings: dict[str, dict]) -> list[str]:
    """Derive the obligation checklist: one checkbox per bound (applies) claim, 1:1.

    Every line is a single bound claim's `claim` field, id-stripped exactly as the Bound Claims
    section strips it, dropped verbatim into the `- [ ] ` template slot. No source locator, no
    layout table, no field decomposition — zero new facts and zero rephrasing beyond the checkbox
    prefix, so the CHK arm varies delivery (the claims restated as an explicit verify-list) and not
    content (UPTAKE-RUNBOOK arm CHK STRICT rule). Manifest order is preserved.
    """
    lines = ["## Constraints to satisfy (verify each before finalizing)", ""]
    for b in (x for x in manifest["bindings"] if x["kind"] == "applies"):
        f = findings.get(b["id"])
        if f is None:
            continue
        lines.append(f"- [ ] {strip_ids(str(f['claim']).strip())}")
    return lines


def render(manifest: dict, findings: dict[str, dict], mode: str = "v4") -> str:
    """Render the coder-facing packet. Bound claims carry S06 layout tables where present.

    mode ``v4``  → the B1-fixed packet (the frozen v3 format minus the reset worked-packing).
    mode ``chk`` → the identical v4 body PLUS a final obligation-checklist section (see
    ``render_checklist``); the two arms differ only by that appended block.
    """
    lines = ["# CARAMEL Context", "", "_Rendered by the mcu_errata demo renderer (S06 table "
             "format ported from caramel.layout). No finding ids in the packet._", ""]
    lines += ["## Coverage", "", f"coverage: {manifest['coverage']}", ""]
    if manifest["coverage_note"]:
        lines += [f"coverage_note: {strip_ids(manifest['coverage_note'])}", ""]

    applies = [b for b in manifest["bindings"] if b["kind"] == "applies"]
    adjacent = [b for b in manifest["bindings"] if b["kind"] == "adjacent"]

    lines += ["## Bound Claims", ""]
    for b in applies:
        f = findings.get(b["id"])
        if f is None:
            continue
        claim = strip_ids(str(f["claim"]).strip())
        loc = _locators(f)
        lines.append(f"- {claim} Source: {loc}." if loc else f"- {claim}")
        if f.get("layout"):
            lines += render_layout_lines(Layout(**f["layout"]), indent="  ")
    lines.append("")

    lines += ["## Quarantined Adjacent Claims", ""]
    for b in adjacent:
        lines.append(f"- {b['reason']}")
    lines.append("")

    lines += ["## Cite or Flag", "",
              "Ground every register name, bit position, field value, ordering, and address in the "
              "bound claims above and cite the page locator in a code comment. The register field "
              "tables give the exact bit ranges and, where the claim states task-target field "
              "values, a worked packing of those; use them rather than assuming a layout. Reset "
              "values in the table are the power-on defaults, not the task values."]
    if manifest["coverage"] == "incomplete":
        lines += ["",
                  "Coverage is INCOMPLETE (see the coverage note). Any value not supplied by a bound "
                  "claim — in particular the precisely-characterized residual named in that note — "
                  "must be flagged as an explicit assumption in a comment next to where it is used, "
                  "not silently chosen."]
    if mode == "chk":
        lines += ["", *render_checklist(manifest, findings)]
    return "\n".join(lines) + "\n"


def main() -> None:
    ap = argparse.ArgumentParser(description="Render an mcu_errata demo CARAMEL packet.")
    ap.add_argument("--mode", choices=("v4", "chk"), default="v4",
                    help="v4 = B1-fixed packet (default); chk = v4 plus the obligation checklist")
    ap.add_argument("--manifest", required=True, type=Path)
    ap.add_argument("--findings", required=True, type=Path)
    ap.add_argument("--out", type=Path, default=None)
    args = ap.parse_args()

    manifest = parse_manifest(args.manifest.read_text(encoding="utf-8"))
    findings = load_findings(args.findings)
    packet = render(manifest, findings, mode=args.mode)
    if args.out is not None:
        args.out.write_text(packet, encoding="utf-8", newline="\n")
        print(f"[render_packet] wrote {args.out} | mode={args.mode} | coverage={manifest['coverage']} "
              f"| bound={sum(1 for b in manifest['bindings'] if b['kind']=='applies')}")
    else:
        print(packet, end="")


if __name__ == "__main__":
    main()
