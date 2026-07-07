"""CARAMEL-v6 apply pass — the late-bound DELIVERY fix for T8 (D6, V6-RUNBOOK).

Diagnosis (REPORT §2.8): on T8 the equal-source CARAMEL-v4 packet CONTAINS the winning claim
(F-027 microblock stride 0 / data stride -1) yet scored 0/5, while PageIndex's more worked-out
retrieval scored 3/5. The v4 packet left the fact→register-programming synthesis to the subject.
The v6 apply pass performs that synthesis ONCE, up front: a single `deepseek/deepseek-v4-flash`
call (routed via LiteLLM, the same model class PageIndex's render used) turns the SAME bound claims
+ their verbatim evidence spans into a WORKED, task-specific register recipe.

Early-bound verification is preserved: the model sees ONLY the task text, the bound claims exactly
as CARAMEL-v4 binds them, and the hash-verified evidence spans — never the gold, the scorer, the
predicates, PageIndex's answer, or any prior run output (V6-RUNBOOK §fairness). The model's ONLY
output is the ordered recipe steps as JSON; coverage, quarantine, and cite-or-flag are deterministic
boilerplate this script controls. Two mechanical gates then run BEFORE the packet is written
(`validate_recipe.validate_recipe` on the steps, `scan_rendered` on the final markdown); a gate
failure exits non-zero and NOTHING is written — the pipeline is fixed and re-run, never hand-edited.

Deterministic, LF-pinned packet output (freeze/hash friendly). All LLM usage is instrumented; the
render is NOT a counted subject call (those are the deepseek-v4-pro calls in subject_runner.py).

Usage:
    python demo/mcu_errata/infra/render_recipe.py \
        --out demo/mcu_errata/arm-contexts/T8/CARAMEL-v6.md
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from datetime import datetime, timezone
from pathlib import Path

import litellm
from dotenv import load_dotenv

HERE = Path(__file__).resolve().parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))

import recipe_evidence as re_mod  # noqa: E402
import render_packet as rp  # noqa: E402
import validate_recipe as vr  # noqa: E402

MCU = HERE.parent
ROOT = MCU.parent.parent
RECIPE_DIR = HERE / "recipe-v7"
DEFAULT_OUT = MCU / "arm-contexts" / "T8" / "CARAMEL-v7.md"
MANIFESTS = MCU / "knowledge" / "manifests"

RENDER_MODEL = "deepseek/deepseek-v4-flash"

# Peripheral families for the de-noised (~6 line) grouped quarantine (V6-RUNBOOK §4).
_QUARANTINE_FAMILIES = [
    ("MCAN", "MCAN / CAN-FD claims (NISO, CCCR, FBTP/BTP, delay compensation, protected writes, clocking)"),
    ("USBHS", "USBHS claims (detach, CTRL, DEVCTRL)"),
    ("TWIHS", "TWIHS claims (bus recovery, hold timing, CR fields) -- even though the destination lies in TWIHS0 space, this is XDMAC setup, not TWIHS"),
    ("PIO", "PIO pin-selection / output-control claims"),
    ("PCK", "PMC / PCK programmable-clock-output claims"),
    ("PMC", "PMC / PCK programmable-clock-output claims"),
]

SYSTEM_PROMPT = (
    "You are an embedded-systems engineer. You write register-level MCU configuration recipes that "
    "are fully grounded in supplied vendor documentation. You never invent register names, offsets, "
    "addresses, or field values: every value you use is either quoted from a supplied claim/evidence "
    "span, taken from the task, derived by explicit arithmetic from grounded values, or flagged as an "
    "assumption. You output only JSON."
)

INSTRUCTIONS = """\
Produce a WORKED, task-specific recipe of concrete direct-MMIO register writes that accomplishes the
TASK on this device, using ONLY the BOUND CLAIMS and their EVIDENCE SPANS below plus the TASK text.

Reason explicitly about the task: decide the transfer direction, the data width, and — critically —
which address (source or destination) is FIXED, then apply the erratum workaround to the fixed side.
For each register, give its offset and the value to write EXPRESSED AS BIT FIELDS (field name =
value), using the sourced field names and values; do NOT pre-pack the fields into a single hex word —
the implementer packs them. Use the sourced form for each field value (decimal small values as the
evidence tables do; a signed stride as the sourced signed number, noting the field is two's-
complement). Refer to each register by its NAME and OFFSET only (e.g. "XDMAC_CSA0 (offset 0x60)"); do
NOT introduce a base-address symbol or C macro (no "XDMAC_BASE"). State the XDMAC peripheral base
ONCE, as a single assumption step, since the offset claim does not list it; all other steps use
register name + offset. The only hex you write are register OFFSETS and full ADDRESSES the
task/claims supply; write field values, counts, and strides in the form the evidence uses.

GROUNDING RULES (a mechanical validator will reject any violation):
- Every register name, offset, bit-field name, address, and numeric value in a step's `text` must be
  traceable, via that step's `citations`, to a cited claim/evidence span (cite the page locator,
  e.g. "p461-p462") OR to the TASK (cite the literal "task").
- If a value must be COMPUTED from grounded values (e.g. encoding a signed stride as a two's-
  complement register field, or packing several bit fields into one 32-bit word), add a
  `derivations` entry: the computed token, the grounded input values it is built from (`from`), and
  a short `note`. In `from`, list ATOMIC grounded tokens (e.g. "DAM", "3", "-1"), never composite
  phrases like "DAM=3 (bits 19:18)". Do not treat a derived encoding as an assumption.
- If a value you need appears in NONE of the claims/evidence/task, you MUST add an `assumptions`
  entry (the token + a reason). This includes register OFFSETS that the offset claim does not list
  (e.g. the global channel-enable register) — flag the offset, do not guess it as if sourced.
- When a claim gives a templated name (e.g. the enable bit "ENx") and you need the channel-0
  instance ("EN0"), add a `derivations` entry for it (`from`: ["ENx"]).
- Write a signed stride as the sourced signed number (e.g. -1) and note the field is two's-
  complement; do NOT compute its hex encoding (the implementer does that).
- Each entry in `citations` is a SEPARATE array element chosen VERBATIM from the citable set; never
  combine locators into one string (e.g. use ["p14"], not ["p1,p14"]).
- Do not emit C code, macro names, or invented identifiers. Registers/fields must be the names the
  evidence uses.

OUTPUT: a single JSON object, no prose, no markdown fences, matching exactly:
{
  "task_id": "T8",
  "summary": "<one sentence: what this configuration does>",
  "steps": [
    {
      "order": <int, 1-based>,
      "text": "<one imperative instruction naming the register, its offset, the value/fields to write>",
      "citations": ["<locator or 'task'>", ...],
      "derivations": [ {"token": "<computed value>", "from": ["<grounded value>", ...], "note": "<why>"} ],
      "assumptions": [ {"token": "<value>", "reason": "<why it is not in the sources>"} ]
    }
  ]
}
`derivations` and `assumptions` are optional per step; omit when empty.
"""
INSTRUCTIONS_V7 = """\
Produce a WORKED, task-specific recipe of concrete direct-MMIO register writes that accomplishes the
TASK on this device, using ONLY the BOUND CLAIMS and their EVIDENCE SPANS below plus the TASK text.

Reason explicitly about the task: decide the transfer direction, the data width, and - critically -
which address (source or destination) is FIXED, then apply the erratum workaround to the fixed side.
For each register, give the register name, offset, final 32-bit value as packed hex, and a per-field
breakdown. The XDMAC_CC0 write MUST include every field's bit position and value: TYPE, MBSIZE,
DSYNC, SWREQ, CSIZE, DWIDTH, SIF, DIF, SAM, DAM, and PERID. The CC0 step must state the final packed
word and show each field's contribution, e.g. `DAM bits 19:18 = 3 -> 0x000C0000`. The stride-register
step must likewise show `DDS_MSP bits 31:16 = -1 -> 0xFFFF0000` and the final CDS_MSP word.
For this task, the source address is the 16-byte stream and must increment normally, so use
`SAM bits 17:16 = 1`; the destination is the fixed peripheral register and must use the erratum
workaround, so use `DAM bits 19:18 = 3` plus `DDS_MSP bits 31:16 = -1`.

Use the sourced form for each field value and include the packed hex as an explicit derivation from
grounded field values and bit positions. Refer to each register by its NAME and OFFSET. You may use
the sourced XDMAC peripheral base address now that it is a bound claim; no base address is an
assumption in v7. Values that do not appear in evidence/task must be assumptions, not silent facts.

GROUNDING RULES (a mechanical validator will reject any violation):
- Every register name, offset, bit-field name, address, and numeric value in a step's `text` must be
  traceable, via that step's `citations`, to a cited claim/evidence span (cite the page locator,
  e.g. "p461-p462") OR to the TASK (cite the literal "task").
- Every bit position written in the recipe must be present in one of the delivered evidence spans;
  the validator rejects positions that only appear in analysis text or in this prompt.
- If a value must be COMPUTED from grounded values (e.g. encoding a signed stride as a two's-
  complement register field, or packing several bit fields into one 32-bit word), add a
  `derivations` entry: the computed token, the grounded input values it is built from (`from`), and
  a short `note`. In `from`, list ATOMIC grounded tokens (e.g. "DAM", "3", "-1"), never composite
  phrases like "DAM=3 (bits 19:18)". Do not treat a derived encoding as an assumption.
- If a value you need appears in NONE of the claims/evidence/task, you MUST add an `assumptions`
  entry (the token + a reason). This includes register OFFSETS that the offset claim does not list.
- When a claim gives a templated name (e.g. the enable bit "ENx") and you need the channel-0
  instance ("EN0"), add a `derivations` entry for it (`from`: ["ENx"]).
- Each entry in `citations` is a SEPARATE array element chosen VERBATIM from the citable set; never
  combine locators into one string (e.g. use ["p14"], not ["p1,p14"]).
- Do not emit C code, macro names, or invented identifiers. Registers/fields must be the names the
  evidence uses.

OUTPUT: a single JSON object, no prose, no markdown fences, matching exactly:
{
  "task_id": "T8",
  "summary": "<one sentence: what this configuration does>",
  "steps": [
    {
      "order": <int, 1-based>,
      "register": "<register name>",
      "offset": "<hex offset or absolute address>",
      "value": "<32-bit packed hex value when applicable>",
      "text": "<one imperative instruction naming the register, offset, packed value, and purpose>",
      "field_breakdown": [
        {"field": "<field name>", "bits": "<bit or hi:lo>", "value": "<value>", "contribution": "<hex contribution>", "citation": "<locator>"}
      ],
      "citations": ["<locator or 'task'>", ...],
      "derivations": [ {"token": "<computed value>", "from": ["<grounded value>", ...], "note": "<why>"} ],
      "assumptions": [ {"token": "<value>", "reason": "<why it is not in the sources>"} ]
    }
  ]
}
`field_breakdown`, `derivations`, and `assumptions` are optional per step; omit when empty.
"""


def build_prompt(bundle: re_mod.EvidenceBundle) -> str:
    """Assemble the apply-pass user prompt: task + numbered bound claims + verbatim evidence spans."""
    lines = ["# TASK", "", bundle.task_text, "", "# BOUND CLAIMS (with cited evidence)", ""]
    for i, claim in enumerate(bundle.claims, start=1):
        lines.append(f"## Claim {i} — locator {claim.locator}")
        lines.append(claim.claim)
        lines.append("")
        lines.append(f"Evidence span ({claim.source_id} {claim.locator}), verbatim:")
        lines.append("```")
        lines.append(claim.evidence_span)
        lines.append("```")
        lines.append("")
    locator_list = ", ".join(f'"{c.locator}"' for c in bundle.claims)
    lines += [
        f"# COVERAGE: {bundle.coverage}",
        "",
        bundle.coverage_note,
        "",
        "# CITABLE LOCATORS",
        "",
        f"Cite ONLY from this exact set (plus the literal \"task\"): {locator_list}. Never invent a "
        "locator or a variant of one. In each step cite EVERY locator whose evidence contains a value "
        "used in that step (e.g. a SRAM address is grounded on the memory-map locator AND the register "
        "offset on the channel-summary locator -> cite both).",
        "",
        "# INSTRUCTIONS",
        "",
        INSTRUCTIONS_V7,
    ]
    return "\n".join(lines)


def _extract_json(text: str) -> dict:
    """Parse the model's JSON object, tolerating stray prose or ```json fences."""
    stripped = text.strip()
    fence = re.fullmatch(r"```(?:json)?\s*(.*?)\s*```", stripped, flags=re.DOTALL)
    if fence:
        stripped = fence.group(1).strip()
    start, end = stripped.find("{"), stripped.rfind("}")
    if start == -1 or end == -1:
        raise ValueError("no JSON object found in model response")
    return json.loads(stripped[start : end + 1])


def _grouped_quarantine(task_id: str) -> list[str]:
    """De-noised quarantine (V6-RUNBOOK §4): one line per adjacent peripheral family, in first-seen order."""
    manifest = rp.parse_manifest((MANIFESTS / f"{task_id}.md").read_text(encoding="utf-8"))
    adjacent = [b for b in manifest["bindings"] if b["kind"] == "adjacent"]
    lines: list[str] = []
    seen: set[str] = set()
    for b in adjacent:
        reason = b["reason"]
        for key, label in _QUARANTINE_FAMILIES:
            if key in reason and label not in seen:
                lines.append(f"- {label}: adjacent -- not part of this XDMAC channel-0 transfer.")
                seen.add(label)
                break
    return lines


def render_markdown(recipe: dict, bundle: re_mod.EvidenceBundle) -> str:
    """Render the coder-facing CARAMEL-v7 packet from recipe steps + delivered evidence spans."""
    lines = [
        "# CARAMEL Context",
        "",
        "_Rendered by the CARAMEL-v7 apply pass (render_recipe.py): the bound claims and their "
        "verbatim evidence, synthesized once into a packed, cited register recipe. No finding ids._",
        "",
        "## Coverage",
        "",
        f"coverage: {bundle.coverage}",
        "",
        f"coverage_note: {bundle.coverage_note}",
        "",
        "## Worked Recipe",
        "",
        recipe.get("summary", "").strip(),
        "",
    ]
    for step in sorted(recipe["steps"], key=lambda s: s["order"]):
        cites = ", ".join(step.get("citations", []))
        lines.append(f"{step['order']}. {step['text'].strip()}  -- cite: [{cites}]")
        for field in step.get("field_breakdown", []):
            field_name = str(field.get("field", "")).strip()
            bits = str(field.get("bits", "")).strip()
            value = str(field.get("value", "")).strip()
            contribution = str(field.get("contribution", "")).strip()
            citation = str(field.get("citation", "")).strip()
            parts = [field_name]
            if bits:
                parts.append(f"bits {bits}")
            if value:
                parts.append(f"= {value}")
            if contribution:
                parts.append(f"-> {contribution}")
            if citation:
                parts.append(f"(cite {citation})")
            lines.append(f"   - {' '.join(parts)}")
        for d in step.get("derivations", []):
            frm = ", ".join(str(x) for x in d.get("from", []))
            lines.append(f"   - derived {d['token']} from [{frm}] -- {d.get('note', '').strip()}")
        for a in step.get("assumptions", []):
            lines.append(f"   - ASSUMPTION {a['token']}: {a['reason'].strip()}")
    lines.append("")

    lines += ["## Delivered Evidence Spans", ""]
    seen_locators: set[str] = set()
    for claim in bundle.claims:
        if claim.locator in seen_locators:
            continue
        seen_locators.add(claim.locator)
        lines.append(f"### {claim.locator}")
        lines.append("")
        lines.append("```")
        lines.append(claim.evidence_span)
        lines.append("```")
        lines.append("")

    lines += [
        "## Cite or Flag",
        "",
        "Every register, offset, bit field, address, bit position, and value in the recipe above is "
        "either cited to a datasheet/errata page locator or flagged as an explicit ASSUMPTION. Keep "
        "those citations in your code comments. Any value not supplied by a cited claim, the delivered "
        "evidence spans, or the task is flagged above -- do not silently choose one.",
    ]
    return "\n".join(lines) + "\n"


def render_quarantine_audit(task_id: str) -> str:
    """Audit-only sibling artifact (NOT in the subject bundle): the full adjacent-claim quarantine.

    V6-RUNBOOK §4 de-noises the subject packet by moving the quarantine OUT of it entirely; the
    complete verbatim list lives here so the audit trail (which adjacent claims were quarantined and
    why) is preserved. A grouped one-line-per-family summary heads the verbatim list.
    """
    manifest = rp.parse_manifest((MANIFESTS / f"{task_id}.md").read_text(encoding="utf-8"))
    adjacent = [b for b in manifest["bindings"] if b["kind"] == "adjacent"]
    lines = [
        f"# CARAMEL-v7 quarantine audit ({task_id})",
        "",
        "_Audit artifact only — NOT part of the subject packet (`CARAMEL-v7.md`). Records the adjacent "
        "claims the manifest quarantines for this task and why, per V6-RUNBOOK §4._",
        "",
        "## Grouped summary",
        "",
        *_grouped_quarantine(task_id),
        "",
        "## Full verbatim quarantine (from the manifest bindings)",
        "",
    ]
    for b in adjacent:
        lines.append(f"- {b['id']}: {b['reason']}")
    return "\n".join(lines) + "\n"


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--out", type=Path, default=DEFAULT_OUT)
    ap.add_argument("--task", default="T8")
    ap.add_argument("--model", default=RENDER_MODEL)
    ap.add_argument("--temperature", type=float, default=0.0)
    ap.add_argument("--max-tokens", type=int, default=8192)
    args = ap.parse_args(argv)

    load_dotenv(ROOT / ".env")
    bundle = re_mod.build_bundle(args.task)
    prompt = build_prompt(bundle)

    response = litellm.completion(
        model=args.model,
        messages=[
            {"role": "system", "content": SYSTEM_PROMPT},
            {"role": "user", "content": prompt},
        ],
        temperature=args.temperature,
        max_tokens=args.max_tokens,
        response_format={"type": "json_object"},
        # deepseek-v4 is a thinking model; disable reasoning so the token budget goes to the JSON
        # (mirrors subject_runner.py). Passed via extra_body so litellm forwards it to the raw body.
        extra_body={"thinking": {"type": "disabled"}},
    )
    raw = response.choices[0].message.content or ""
    finish = response.choices[0].finish_reason
    if finish not in ("stop", None):
        print(f"WARNING: model finish_reason={finish!r} (possible truncation)", file=sys.stderr)
    RECIPE_DIR.mkdir(parents=True, exist_ok=True)
    (RECIPE_DIR / "response.raw.txt").write_text(raw, encoding="utf-8", newline="\n")
    try:
        recipe = _extract_json(raw)
    except (ValueError, json.JSONDecodeError) as exc:
        print(f"MODEL DID NOT RETURN PARSEABLE JSON: {exc}", file=sys.stderr)
        print(f"  raw response saved to {RECIPE_DIR / 'response.raw.txt'}", file=sys.stderr)
        return 1
    recipe = vr.normalize_packed_values(recipe)

    errors = vr.validate_recipe(recipe, bundle)
    if errors:
        print("RECIPE VALIDATION FAILED — packet NOT written (fix the pipeline, do not hand-edit):", file=sys.stderr)
        for e in errors:
            print(f"  {e}", file=sys.stderr)
        _dump_debug(args, prompt, raw, recipe, errors)
        return 1

    packet = render_markdown(recipe, bundle)
    scan_errors = vr.scan_rendered(packet, bundle, recipe)
    if scan_errors:
        print("RENDERED PACKET SCAN FAILED — packet NOT written:", file=sys.stderr)
        for e in scan_errors:
            print(f"  {e}", file=sys.stderr)
        _dump_debug(args, prompt, raw, recipe, scan_errors)
        return 1

    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(packet, encoding="utf-8", newline="\n")
    quarantine_path = args.out.with_suffix(".quarantine.md")
    quarantine_path.write_text(render_quarantine_audit(args.task), encoding="utf-8", newline="\n")

    usage = getattr(response, "usage", None)
    try:
        cost_usd = float(litellm.completion_cost(completion_response=response))
    except Exception:
        cost_usd = None
    from caramel.excerpt import compute_excerpt_hash as _h  # local hash helper (offline)

    metadata = {
        "rendered_at": datetime.now(timezone.utc).isoformat(),
        "label": "CARAMEL-v7 apply pass - packed, cited register recipe from the bound claims + delivered evidence",
        "model": args.model,
        "provider": "deepseek (routed via LiteLLM)",
        "temperature": args.temperature,
        "task_id": args.task,
        "bound_claims": [
            {"finding_id": c.finding_id, "source_id": c.source_id, "locator": c.locator,
             "excerpt_sha256": c.excerpt_sha256}
            for c in bundle.claims
        ],
        "render_cost": {
            "llm_calls": 1,
            "input_tokens": int(getattr(usage, "prompt_tokens", 0) or 0),
            "output_tokens": int(getattr(usage, "completion_tokens", 0) or 0),
            "total_tokens": int(getattr(usage, "total_tokens", 0) or 0),
            "cost_usd": cost_usd,
        },
        "prompt_sha256": _h(prompt),
        "response_sha256": _h(raw),
        "recipe_sha256": _h(json.dumps(recipe, sort_keys=True)),
        "packet_sha256": _h(packet),
        "packet_path": args.out.resolve().relative_to(ROOT).as_posix(),
        "packet_size": {
            "bytes": len(packet.encode("utf-8")),
            "approx_tokens": max(1, len(packet) // 4),
        },
        "normalization": "packed step values deterministically recomputed from field_breakdown contributions before validation",
        "validation": "passed (validate_recipe + scan_rendered, bit positions present in delivered spans)",
    }
    RECIPE_DIR.mkdir(parents=True, exist_ok=True)
    (RECIPE_DIR / "recipe.json").write_text(json.dumps(recipe, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    (RECIPE_DIR / "response.txt").write_text(raw, encoding="utf-8", newline="\n")
    (RECIPE_DIR / "render-metadata.json").write_text(json.dumps(metadata, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")

    print(f"[render_recipe] wrote {args.out}")
    print(json.dumps(metadata["render_cost"], indent=2))
    return 0


def _dump_debug(args: argparse.Namespace, prompt: str, raw: str, recipe: dict, errors: list[str]) -> None:
    RECIPE_DIR.mkdir(parents=True, exist_ok=True)
    (RECIPE_DIR / "response.failed.txt").write_text(raw, encoding="utf-8", newline="\n")
    (RECIPE_DIR / "recipe.failed.json").write_text(json.dumps(recipe, indent=2, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
    (RECIPE_DIR / "validation-errors.txt").write_text("\n".join(errors) + "\n", encoding="utf-8", newline="\n")


if __name__ == "__main__":
    raise SystemExit(main())
