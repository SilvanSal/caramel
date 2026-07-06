"""Mechanical grounding gate for the CARAMEL-v6 worked recipe (D6, V6-RUNBOOK §3).

Constitution: gates are mechanical. This validator enforces cite-or-flag on the apply pass's output
WITHOUT any model in the loop: every register name, bit field, offset, address, and numeric value
that appears in a recipe step must be traceable to one of

  * a CITED bound claim / its verbatim evidence span (``citations`` locator present in the bundle),
  * the TASK text (when the step cites the literal locator ``"task"``),
  * a declared DERIVATION whose inputs are themselves grounded (e.g. the two's-complement encoding
    ``0xFFFF`` of the sourced value ``-1``), or
  * an explicitly flagged ASSUMPTION line (``assumptions``) carrying a reason.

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

TASK_LOCATOR = "task"

# Boilerplate CAPS tokens the renderer itself emits that are NOT domain facts (packet title,
# assumption labels). Kept tiny and explicit so it can never launder an invented register/value.
RENDER_VOCAB = frozenset({"CARAMEL", "ASSUMPTION", "ASSUMPTIONS"})


def _tokens(text: str) -> list[str]:
    """Fact-bearing tokens in *text*: hex literals, CAPS register/field identifiers, signed ints."""
    seen: dict[str, None] = {}
    for pat in (_HEX, _IDENT, _DECIMAL):
        for m in pat.finditer(text):
            seen.setdefault(m.group(0), None)
    return list(seen)


def _grounded_in(token: str, corpus: str) -> bool:
    return token.lower() in corpus.lower()


def _step_corpus(bundle: EvidenceBundle, citations: list[str]) -> str:
    """Union of the claim text + evidence span for each real locator this step cites (+ task text)."""
    parts: list[str] = []
    for loc in citations:
        if loc == TASK_LOCATOR:
            parts.append(bundle.task_text)
        elif loc in bundle.known_locators:
            parts.append(bundle.cited_text(loc))
    return "\n".join(parts)


def _collect_flagged(step: dict) -> tuple[set[str], set[str]]:
    """Return (assumption_tokens, derived_tokens) declared on a step."""
    assumptions = {str(a.get("token", "")).strip() for a in step.get("assumptions", []) if a.get("token")}
    derived = {str(d.get("token", "")).strip() for d in step.get("derivations", []) if d.get("token")}
    return assumptions, derived


def validate_recipe(recipe: dict, bundle: EvidenceBundle) -> list[str]:
    """Return a list of ``code: message`` errors; empty list means the recipe passes the gate."""
    errors: list[str] = []

    if recipe.get("task_id") != bundle.task_id:
        errors.append(f"{BAD_STRUCTURE}: recipe task_id {recipe.get('task_id')!r} != {bundle.task_id!r}")
    steps = recipe.get("steps")
    if not isinstance(steps, list) or not steps:
        errors.append(f"{BAD_STRUCTURE}: recipe has no steps")
        return errors

    for i, step in enumerate(steps, start=1):
        where = f"step {step.get('order', i)}"
        text = str(step.get("text", "")).strip()
        if not text:
            errors.append(f"{BAD_STRUCTURE}: {where} has empty text")
            continue

        citations = [str(c).strip() for c in step.get("citations", []) if str(c).strip()]
        if not citations:
            errors.append(f"{MISSING_CITATION}: {where} cites nothing")
        for loc in citations:
            if loc != TASK_LOCATOR and loc not in bundle.known_locators:
                errors.append(f"{UNKNOWN_CITATION}: {where} cites unknown locator {loc!r}")

        for a in step.get("assumptions", []):
            if not str(a.get("token", "")).strip() or not str(a.get("reason", "")).strip():
                errors.append(f"{BAD_ASSUMPTION}: {where} assumption needs token + reason: {a!r}")

        corpus = _step_corpus(bundle, citations)
        assumption_tokens, derived_tokens = _collect_flagged(step)

        # A derivation is valid only if each of its inputs is itself grounded (cited/task/assumption).
        for d in step.get("derivations", []):
            token = str(d.get("token", "")).strip()
            inputs = [str(x).strip() for x in d.get("from", []) if str(x).strip()]
            if not token or not inputs:
                errors.append(f"{BAD_DERIVATION}: {where} derivation needs token + non-empty from: {d!r}")
                continue
            for inp in inputs:
                if not (_grounded_in(inp, corpus) or inp in assumption_tokens):
                    errors.append(
                        f"{BAD_DERIVATION}: {where} derivation of {token!r} rests on ungrounded "
                        f"input {inp!r}"
                    )

        for token in _tokens(text):
            if (
                _grounded_in(token, corpus)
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
        if _grounded_in(token, allowed) or token in flagged or token in RENDER_VOCAB:
            continue
        errors.append(f"{UNGROUNDED_TOKEN}: rendered packet contains ungrounded {token!r}")
    return errors
