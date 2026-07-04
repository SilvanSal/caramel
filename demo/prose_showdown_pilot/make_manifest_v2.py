"""Deterministic writer: selection-raw.yaml -> manifests/slice-v2.md (P3-S03 bindings schema).

    uv run python demo/prose_showdown_pilot/make_manifest_v2.py gaalas_21_v2

Mechanics (fixed pre-freeze): parse the selector's YAML verbatim output; keep only bindings whose
id exists in the v1 manifest's routed claim set; write slice-v2.md with the ORIGINAL seeds plus
bindings + coverage. Unparseable output or unknown ids are DROPPED and logged - never hand-fixed.
A selector adjudication that is wrong stays wrong (counted result).
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

import yaml

HERE = Path(__file__).resolve().parent


def main() -> int:
    cdir = HERE / sys.argv[1]
    raw = (cdir / "manifests" / "selection-raw.yaml").read_text(encoding="utf-8")
    raw = re.sub(r"^```(?:yaml)?\s*|```\s*$", "", raw.strip(), flags=re.MULTILINE)
    data = yaml.safe_load(raw)

    v1 = (cdir / "manifests" / "slice.md").read_text(encoding="utf-8")
    seeds = re.findall(r"^\s+-\s+(F-\S+)", v1, flags=re.MULTILINE)

    # Deterministic locator->finding-id map: the flat packet labels claims by their citation
    # (e.g. "S-001#p5"), so the selector may reference claims that way. Each finding's
    # (source id, locator) pair is unique in this corpus; mapping it back is derivation,
    # not adjudication.
    import frontmatter
    locator_to_fid = {}
    for fpath in sorted((cdir / "findings").glob("F-*.md")):
        meta = dict(frontmatter.load(str(fpath)).metadata)
        for sb in meta.get("supported_by", []):
            locator_to_fid[f"{sb['id']}#{sb['locator']}"] = meta["id"]

    log = {"kept": [], "dropped": []}
    lines = ["---", "slice: " + sys.argv[1], "seeds:"]
    lines += [f"  - {s}" for s in seeds]
    lines.append("bindings:")
    for b in data.get("bindings", []):
        fid, kind = str(b.get("id", "")).strip(), str(b.get("binding", "")).strip()
        reason = str(b.get("reason", "")).strip()
        fid = locator_to_fid.get(fid, fid)
        if fid not in seeds or kind not in ("applies", "adjacent") or not reason:
            log["dropped"].append({"id": fid, "binding": kind, "why": "unknown id or malformed"})
            continue
        lines += [
            f"  - id: {fid}",
            f"    binding: {kind}",
            f"    reason: {json.dumps(reason)}",
            "    proposed_by: deepseek-v4-pro/SELECT-PROMPT",
        ]
        log["kept"].append({"id": fid, "binding": kind})
    coverage = str(data.get("coverage", "unassessed")).strip()
    if coverage not in ("complete", "incomplete", "unassessed"):
        coverage = "unassessed"
    lines.append(f"coverage: {coverage}")
    note = str(data.get("coverage_note", "")).strip()
    if note:
        lines.append(f"coverage_note: {json.dumps(note)}")
    lines += [
        "affected_node_types:",
        "  - finding",
        "---",
        "Bindings + coverage proposed one-shot by the frozen SELECT-PROMPT pass over the BARE task",
        "and the flat routed claim list; converted deterministically (unknown ids dropped, never",
        "hand-fixed). Seeds identical to slice.md.",
        "",
    ]
    (cdir / "manifests" / "slice-v2.md").write_text("\n".join(lines), encoding="utf-8")
    (cdir / "manifests" / "selection-log.json").write_text(json.dumps(log, indent=2) + "\n", encoding="utf-8")
    print(f"slice-v2.md written: {len(log['kept'])} bindings kept, {len(log['dropped'])} dropped, coverage={coverage}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
