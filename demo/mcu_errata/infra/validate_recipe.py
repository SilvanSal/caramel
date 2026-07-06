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
    allowed = bundle.allowed_text()
    flagged: set[str] = set()
    for step in recipe.get("steps", []):
        a, d = _collect_flagged(step)
        flagged |= a | d

    errors: list[str] = []
    for token in _tokens(markdown):
        if _grounded_token(token, allowed) or token in flagged or token in RENDER_VOCAB:
            continue
        errors.append(f"{UNGROUNDED_TOKEN}: rendered packet contains ungrounded {token!r}")
    return errors
