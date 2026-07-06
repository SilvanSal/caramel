"""Mechanical grounding gate for the CARAMEL-v6 worked recipe (D6, V6-RUNBOOK §3).

Constitution: gates are mechanical. This validator enforces cite-or-flag on the apply pass's output
WITHOUT any model in the loop. Its guarantee is **no unflagged invention**: every register name, bit
field, offset, address, and numeric value that appears in a recipe step must be traceable to one of

  * the fixed evidence corpus — the bound claims + their verbatim spans + the task text,
  * a declared DERIVATION whose inputs are themselves grounded (e.g. the two's-complement encoding
    ``0xFFFF`` of the sourced value ``-1``), or
  * an explicitly flagged ASSUMPTION line (``assumptions``) carrying a reason.

Token grounding is checked against the GLOBAL corpus, not a single locator: the evidence set is fixed,
so what matters for cite-or-flag is whether a value is IN it, not which page the model pinned it to.
Every step must still carry >=1 real citation (range-tolerant: a single page of a span span counts),
so the audit trail names real evidence pages; and channel-0 instances (``EN0``, ``XDMAC_CC0``) are
grounded by the sourced ``x``/``n`` templates (``ENx``, ``XDMAC Channel n``) they instantiate.

A token that is none of these is ``ungrounded_token`` — the render pipeline must be fixed and re-run;
the packet is NEVER hand-edited (V6-RUNBOOK §3). The recipe steps are the single source of truth: the
renderer emits markdown deterministically from them, and ``scan_rendered`` re-checks the final packet
so nothing an author's prose slipped in can escape the gate.
"""
from __future__ import annotations

import re

from recipe_evidence import EvidenceBundle

# Fact-bearing tokens we ground. Hex literals and CAPS identifiers (register names, bit fields) are
# the real domain-invention risk; signed decimals catch stray field values / addresses in decimal.
_HEX = re.compile(r"0x[0-9A-Fa-f]+")
_IDENT = re.compile(r"\b[A-Z][A-Z0-9_]{2,}\b")
_DECIMAL = re.compile(r"(?<![\w.=])-?\d+\b")

# Error codes (contract — asserted by tests).
UNGROUNDED_TOKEN = "ungrounded_token"
UNKNOWN_CITATION = "unknown_citation"
MISSING_CITATION = "missing_citation"
BAD_ASSUMPTION = "bad_assumption"
BAD_DERIVATION = "bad_derivation"
BAD_STRUCTURE = "bad_structure"
BIT_POSITION_NOT_DELIVERED = "bit_position_not_delivered"
BAD_PACKING = "bad_packing"
BAD_T8_SEMANTICS = "bad_t8_semantics"

TASK_LOCATOR = "task"

# Boilerplate CAPS tokens the renderer itself emits that are NOT domain facts (packet title,
# assumption labels). Kept tiny and explicit so it can never launder an invented register/value.
RENDER_VOCAB = frozenset({"CARAMEL", "ASSUMPTION", "ASSUMPTIONS"})

_BIT_WORD = re.compile(r"\bbits?\s+(\d+(?::\d+)?)\b", flags=re.IGNORECASE)
_BIT_BRACKET = re.compile(r"\[(\d{2,}(?::\d+)?)\]")


def _bit_position_refs(text: str) -> list[str]:
    """Bit-position references that must be present in delivered evidence spans."""
    refs: dict[str, None] = {}
    for match in _BIT_WORD.finditer(text):
        refs.setdefault(match.group(1), None)
    for match in _BIT_BRACKET.finditer(text):
        refs.setdefault(match.group(1), None)
    return list(refs)


def _delivered_span_text(bundle: EvidenceBundle) -> str:
    return "\n".join(bundle.spans_by_locator.values()).lower()


def _bit_position_delivered(ref: str, delivered_spans: str) -> bool:
    ref_lower = ref.lower()
    if ref_lower in delivered_spans:
        return True
    return f"bit {ref_lower}" in delivered_spans or f"bits {ref_lower}" in delivered_spans


def _step_strings(step: dict) -> list[str]:
    """Strings in a step that can carry bit positions."""
    texts = [str(step.get("text", ""))]
    for key in ("register", "offset", "value", "packed_value"):
        if key in step:
            texts.append(str(step[key]))
    for field in step.get("field_breakdown", []):
        if isinstance(field, dict):
            texts.extend(str(v) for v in field.values())
        else:
            texts.append(str(field))
    for item_name in ("derivations", "assumptions"):
        for item in step.get(item_name, []):
            if isinstance(item, dict):
                texts.extend(str(v) for v in item.values())
            else:
                texts.append(str(item))
    return texts


def _tokens(text: str) -> list[str]:
    """Fact-bearing tokens in *text*: hex literals, CAPS register/field identifiers, signed ints."""
    seen: dict[str, None] = {}
    for pat in (_HEX, _IDENT, _DECIMAL):
        for m in pat.finditer(text):
            seen.setdefault(m.group(0), None)
    return list(seen)


_INSTANCE = re.compile(r"^([A-Za-z_]+?)\d+$")


def _grounded_in(text_or_token: str, corpus: str) -> bool:
    return text_or_token.lower() in corpus.lower()


def _grounded_token(token: str, corpus: str) -> bool:
    """A token is grounded if it appears in *corpus*, or its channel-instance template does.

    The datasheet documents per-channel registers/bits with an ``x``/``n`` placeholder (``XDMAC_CCx``,
    ``ENx``, ``XDMAC Channel n``); the channel-0 instance the recipe writes (``XDMAC_CC0``, ``EN0``)
    is that template with the trailing digits substituted, so the sourced template grounds it.
    """
    if _grounded_in(token, corpus):
        return True
    m = _INSTANCE.match(token)
    if m:
        stem = m.group(1)
        return any(_grounded_in(stem + suffix, corpus) for suffix in ("x", "n", "X", "N"))
    return False


def _expand(tokens: set[str]) -> set[str]:
    """A flagged/derived string covers itself AND every fact-bearing token inside it."""
    out = set(tokens)
    for t in tokens:
        out.update(_tokens(t))
    return out


def _hex_forms(value: int) -> set[str]:
    """Common hex spellings a model may use for a derived contribution."""
    if value < 0:
        return set()
    return {hex(value), f"0x{value:08X}", f"0x{value:X}", f"0x{value:08x}"}


def _parse_bits(bits: object) -> tuple[int, int] | None:
    text = str(bits).strip()
    if not text:
        return None
    if ":" in text:
        hi_text, lo_text = text.split(":", 1)
        hi, lo = int(hi_text), int(lo_text)
    else:
        hi = lo = int(text)
    if hi < lo or hi > 31 or lo < 0:
        return None
    return hi, lo


def _parse_value(value: object) -> int | None:
    text = str(value).strip()
    if not text:
        return None
    if text.startswith("-"):
        match = re.match(r"-\d+", text)
    else:
        match = re.search(r"0x[0-9A-Fa-f]+|-?\d+", text)
    if match is None:
        return None
    token = match.group(0)
    return int(token, 16) if token.lower().startswith("0x") else int(token)


def _parse_hex(value: object) -> int | None:
    match = re.search(r"0x[0-9A-Fa-f]+", str(value))
    if match is None:
        return None
    return int(match.group(0), 16)


def _valid_field_contribution(field: dict) -> int | None:
    bits = _parse_bits(field.get("bits"))
    value = _parse_value(field.get("value"))
    contribution = _parse_hex(field.get("contribution"))
    if bits is None or value is None or contribution is None:
        return None
    hi, lo = bits
    width = hi - lo + 1
    encoded = value
    if value < 0:
        encoded = (1 << width) + value
    if encoded < 0 or encoded >= (1 << width):
        return None
    expected = encoded << lo
    return contribution if contribution == expected else None


def _auto_derived_tokens(step: dict) -> set[str]:
    """Field-breakdown contributions are deterministic derivations when self-consistent."""
    derived: set[str] = set()
    contributions: list[int] = []
    for field in step.get("field_breakdown", []):
        if not isinstance(field, dict):
            continue
        contribution = _valid_field_contribution(field)
        if contribution is None:
            continue
        contributions.append(contribution)
        derived.update(_hex_forms(contribution))
        raw = str(field.get("contribution", "")).strip()
        if raw:
            derived.add(raw)
    packed = _parse_hex(step.get("value", ""))
    if packed is not None and contributions and packed == sum(contributions):
        derived.update(_hex_forms(packed))
        derived.add(str(step.get("value", "")).strip())
    return _expand(derived)


def normalize_packed_values(recipe: dict) -> dict:
    """Return *recipe* with step values deterministically packed from field contributions.

    The apply-pass model supplies field-level contributions; the renderer, not the subject, performs
    the final addition. This prevents arithmetic slips while preserving cite-or-flag grounding.
    """
    for step in recipe.get("steps", []):
        contributions: list[int] = []
        for field in step.get("field_breakdown", []):
            if not isinstance(field, dict):
                continue
            contribution = _valid_field_contribution(field)
            if contribution is not None:
                contributions.append(contribution)
        if not contributions:
            continue
        packed = sum(contributions)
        packed_token = f"0x{packed:08X}"
        if step.get("value") != packed_token:
            old_value = str(step.get("value", "")).strip()
            step["value"] = packed_token
            if old_value and old_value in str(step.get("text", "")):
                step["text"] = str(step["text"]).replace(old_value, packed_token)
            derivations = step.setdefault("derivations", [])
            if isinstance(derivations, list):
                if old_value:
                    derivations[:] = [
                        item for item in derivations
                        if not (isinstance(item, dict) and str(item.get("token", "")).strip() == old_value)
                    ]
                derivations.append(
                    {
                        "token": packed_token,
                        "from": [
                            str(field.get("contribution"))
                            for field in step.get("field_breakdown", [])
                            if isinstance(field, dict) and field.get("contribution")
                        ],
                        "note": "Deterministically packed by render_recipe from validated field contributions.",
                    }
                )
    return recipe


def _field_map(step: dict) -> dict[str, dict]:
    fields: dict[str, dict] = {}
    for field in step.get("field_breakdown", []):
        if isinstance(field, dict) and field.get("field"):
            fields[str(field["field"]).strip()] = field
    return fields


def _clean_value(value: object) -> str:
    return str(value).strip().split()[0]


def _t8_semantic_errors(step: dict, where: str) -> list[str]:
    register = str(step.get("register", ""))
    errors: list[str] = []
    fields = _field_map(step)
    if register == "XDMAC_CC0":
        required = {
            "TYPE": "1",
            "MBSIZE": "0",
            "DSYNC": "1",
            "SWREQ": "1",
            "CSIZE": "0",
            "DWIDTH": "0",
            "SIF": "0",
            "DIF": "0",
            "SAM": "1",
            "DAM": "3",
            "PERID": "0",
        }
        for name, expected in required.items():
            actual = _clean_value(fields.get(name, {}).get("value", ""))
            if actual != expected:
                errors.append(f"{BAD_T8_SEMANTICS}: {where} {name} value {actual!r} != {expected!r}")
        packed = _parse_hex(step.get("value", ""))
        if packed != 0x000D0051:
            errors.append(f"{BAD_PACKING}: {where} XDMAC_CC0 packed value must be 0x000D0051")
    if register == "XDMAC_CDS_MSP0":
        packed = _parse_hex(step.get("value", ""))
        if packed != 0xFFFF0000:
            errors.append(f"{BAD_PACKING}: {where} XDMAC_CDS_MSP0 packed value must be 0xFFFF0000")
    if register == "XDMAC_CDUS0":
        packed = _parse_hex(step.get("value", ""))
        if packed not in (0, None):
            errors.append(f"{BAD_PACKING}: {where} XDMAC_CDUS0 value must be 0")
    return errors


_LOCATOR_PAGES = re.compile(r"p(\d+)(?:-p?(\d+))?")


def _locator_pages(locator: str) -> set[int]:
    """The set of page numbers a locator denotes: 'p14'->{14}, 'p520-p522'->{520,521,522}."""
    m = _LOCATOR_PAGES.fullmatch(locator.strip())
    if not m:
        return set()
    lo = int(m.group(1))
    hi = int(m.group(2)) if m.group(2) else lo
    return set(range(lo, hi + 1)) if lo <= hi else {lo}


def _known_pages(bundle: EvidenceBundle) -> set[int]:
    pages: set[int] = set()
    for loc in bundle.known_locators:
        pages |= _locator_pages(loc)
    return pages


def _citation_valid(locator: str, bundle: EvidenceBundle, known_pages: set[int]) -> bool:
    """A citation is valid if it is the literal task, a known locator, or a real sub-page of one.

    Range tolerance: the model routinely cites a single page (``p521``) of a range span
    (``p520-p522``); that still points at real evidence, so it is accepted as long as every page it
    names is a page we actually hold.
    """
    if locator == TASK_LOCATOR or locator in bundle.known_locators:
        return True
    pages = _locator_pages(locator)
    return bool(pages) and pages <= known_pages


def _collect_flagged(step: dict) -> tuple[set[str], set[str]]:
    """Return (assumption_tokens, derived_tokens) declared on a step, each expanded to sub-tokens."""
    assumptions = {str(a.get("token", "")).strip() for a in step.get("assumptions", []) if a.get("token")}
    derived = {str(d.get("token", "")).strip() for d in step.get("derivations", []) if d.get("token")}
    return _expand(assumptions), _expand(derived)


def validate_recipe(recipe: dict, bundle: EvidenceBundle) -> list[str]:
    """Return a list of ``code: message`` errors; empty list means the recipe passes the gate."""
    errors: list[str] = []

    if recipe.get("task_id") != bundle.task_id:
        errors.append(f"{BAD_STRUCTURE}: recipe task_id {recipe.get('task_id')!r} != {bundle.task_id!r}")
    steps = recipe.get("steps")
    if not isinstance(steps, list) or not steps:
        errors.append(f"{BAD_STRUCTURE}: recipe has no steps")
        return errors

    # Token grounding is checked against the GLOBAL evidence corpus (all bound claims + all spans +
    # task): the mechanical guarantee is "no unflagged invention", and the evidence set is fixed. Each
    # step must still carry >=1 real (range-tolerant) citation so the audit trail names real pages.
    corpus = bundle.allowed_text()
    delivered_spans = _delivered_span_text(bundle)
    known_pages = _known_pages(bundle)

    for i, step in enumerate(steps, start=1):
        where = f"step {step.get('order', i)}"
        text = str(step.get("text", "")).strip()
        if not text:
            errors.append(f"{BAD_STRUCTURE}: {where} has empty text")
            continue

        for ref_text in _step_strings(step):
            for bit_ref in _bit_position_refs(ref_text):
                if not _bit_position_delivered(bit_ref, delivered_spans):
                    errors.append(
                        f"{BIT_POSITION_NOT_DELIVERED}: {where} uses bit position {bit_ref!r} "
                        "that is absent from delivered evidence spans"
                    )

        citations = [str(c).strip() for c in step.get("citations", []) if str(c).strip()]
        if not citations:
            errors.append(f"{MISSING_CITATION}: {where} cites nothing")
        for loc in citations:
            if not _citation_valid(loc, bundle, known_pages):
                errors.append(f"{UNKNOWN_CITATION}: {where} cites unknown locator {loc!r}")

        for a in step.get("assumptions", []):
            if not str(a.get("token", "")).strip() or not str(a.get("reason", "")).strip():
                errors.append(f"{BAD_ASSUMPTION}: {where} assumption needs token + reason: {a!r}")

        assumption_tokens, derived_tokens = _collect_flagged(step)
        derived_tokens |= _auto_derived_tokens(step)
        errors.extend(_t8_semantic_errors(step, where))

        # A derivation is valid only if each of its inputs is itself grounded (cited/task/assumption).
        for d in step.get("derivations", []):
            token = str(d.get("token", "")).strip()
            inputs = [str(x).strip() for x in d.get("from", []) if str(x).strip()]
            if not token or not inputs:
                errors.append(f"{BAD_DERIVATION}: {where} derivation needs token + non-empty from: {d!r}")
                continue
            for inp in inputs:
                # An input is grounded if the whole string is in the cited corpus, or every
                # fact-bearing token in it is (so a composite like "DAM=3" checks DAM and 3).
                # A prior derived token in the SAME step may feed a further derivation (chaining).
                def _ok(tok: str) -> bool:
                    return _grounded_token(tok, corpus) or tok in assumption_tokens or tok in derived_tokens

                inp_tokens = _tokens(inp)
                whole_ok = _ok(inp)
                tokens_ok = bool(inp_tokens) and all(_ok(t) for t in inp_tokens)
                if not (whole_ok or tokens_ok):
                    errors.append(
                        f"{BAD_DERIVATION}: {where} derivation of {token!r} rests on ungrounded "
                        f"input {inp!r}"
                    )

        for token in _tokens(text):
            if (
                _grounded_token(token, corpus)
                or token in assumption_tokens
                or token in derived_tokens
            ):
                continue
            errors.append(f"{UNGROUNDED_TOKEN}: {where} uses {token!r} with no citation/derivation/flag")

    return errors


def scan_rendered(markdown: str, bundle: EvidenceBundle, recipe: dict) -> list[str]:
    """Belt-and-suspenders: no fact-bearing token in the FINAL packet may be ungrounded.

    Grounded = present in the global allowed corpus (claims + spans + task) OR declared as an
    assumption/derived token anywhere in the recipe. Catches anything boilerplate/prose introduced
    that ``validate_recipe`` (which only sees step ``text``) would not.
    """
    allowed = bundle.allowed_text() + "\n" + bundle.coverage_note
    flagged: set[str] = set()
    for step in recipe.get("steps", []):
        a, d = _collect_flagged(step)
        flagged |= a | d | _auto_derived_tokens(step)

    errors: list[str] = []
    for token in _tokens(markdown):
        if _grounded_token(token, allowed) or token in flagged or token in RENDER_VOCAB:
            continue
        errors.append(f"{UNGROUNDED_TOKEN}: rendered packet contains ungrounded {token!r}")
    return errors
