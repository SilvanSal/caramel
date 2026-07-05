"""Snapshot/behaviour tests for the mcu_errata demo packet renderer (UPTAKE-RUNBOOK step 1).

Guards the two delivery-only arms the Uptake experiment freezes:
  * v4  — the B1-fixed packet: layout tables kept, the reset worked-packing dropped (the T1 0/5
          anchoring defect); this is what gets frozen as CARAMEL-v4.md.
  * chk — byte-identical v4 body PLUS the obligation checklist, every line derived 1:1 from a bound
          claim (zero new facts) so the arm varies delivery, not content.
"""
from __future__ import annotations

import importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
MCU = HERE.parent
MANIFESTS = MCU / "knowledge" / "manifests"
FINDINGS = MCU / "knowledge" / "findings"

_spec = importlib.util.spec_from_file_location("_render_packet_under_test", HERE / "render_packet.py")
assert _spec and _spec.loader
rp = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(rp)


def _load(task: str) -> tuple[dict, dict]:
    manifest = rp.parse_manifest((MANIFESTS / f"{task}.md").read_text(encoding="utf-8"))
    findings = rp.load_findings(FINDINGS)
    return manifest, findings


def _applies(manifest: dict, findings: dict) -> list[dict]:
    return [findings[b["id"]] for b in manifest["bindings"]
            if b["kind"] == "applies" and b["id"] in findings]


def test_v4_keeps_layout_tables_but_drops_reset_worked_packing() -> None:
    # T1 carries three layout findings whose only decomposable value is the reset — the B1 fix must
    # render the field table yet omit any "worked packing" of that reset (the anchoring regression).
    manifest, findings = _load("T1")
    v4 = rp.render(manifest, findings, mode="v4")
    assert "| field | bits | width | reset |" in v4, "S06 field table must survive"
    assert "MCAN_DBTP (offset 0x0C" in v4
    # the anchoring defect was the reset-decomposition block under the table; the Cite-or-Flag prose
    # legitimately still mentions a task-target "worked packing", so match the block form specifically.
    assert "worked packing (reset" not in v4, "reset worked-packing block must be gone (B1 T1 0/5 fix)"
    assert "assemble to" not in v4, "no reset-assembly line should remain"


def test_chk_is_exactly_v4_body_plus_checklist() -> None:
    for task in ("T1", "T6"):
        manifest, findings = _load(task)
        v4 = rp.render(manifest, findings, mode="v4")
        chk = rp.render(manifest, findings, mode="chk")
        checklist = "\n".join(rp.render_checklist(manifest, findings))
        assert chk == v4 + "\n" + checklist + "\n", f"{task}: chk must be v4 body + appended section"
        assert chk.startswith(v4), f"{task}: v4 body must be untouched under chk"
        assert "## Constraints to satisfy (verify each before finalizing)" in chk


def test_checklist_is_one_to_one_with_bound_claims_zero_new_facts() -> None:
    for task in ("T1", "T6"):
        manifest, findings = _load(task)
        v4 = rp.render(manifest, findings, mode="v4")
        lines = rp.render_checklist(manifest, findings)
        boxes = [ln for ln in lines if ln.startswith("- [ ] ")]
        applies = _applies(manifest, findings)
        # exactly one checkbox per bound (applies) claim, in manifest order
        assert len(boxes) == len(applies), f"{task}: {len(boxes)} boxes vs {len(applies)} claims"
        for box, finding in zip(boxes, applies):
            payload = box[len("- [ ] "):]
            expected = rp.strip_ids(str(finding["claim"]).strip())
            # verbatim from the claim field — zero rephrasing beyond the checkbox slot
            assert payload == expected, f"{task}: checklist line not 1:1 with claim: {payload!r}"
            # zero new facts: the same id-stripped claim text is already in the v4 Bound Claims body
            assert payload in v4, f"{task}: checklist introduces text absent from the packet"


def test_checklist_carries_no_source_locators_or_ids() -> None:
    # obligations are restated from the claim field only — no "Source: p.." tail, no finding ids.
    for task in ("T1", "T6"):
        manifest, findings = _load(task)
        for box in (ln for ln in rp.render_checklist(manifest, findings) if ln.startswith("- [ ]")):
            assert "Source:" not in box
            assert " F-" not in box and "(F-" not in box
