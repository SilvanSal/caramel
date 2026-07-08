"""SciCode-general grounding gate for the apply-pass packet (analogue of mcu_errata validate_recipe).

Keeps the D8/D9 guarantee — **no unflagged invention** — but drops the XDMAC register semantics
(`_t8_semantic_errors`, packed-word checks, quarantine families) that do not apply to physics
problems. The fact-invention risk here is a smuggled numeric CONSTANT or an uncited claim, not a
register field. So the gate enforces, mechanically and with no model in the loop:

  * every step carries >=1 citation, and every citation is a known locator (or the literal "task");
  * every NUMERIC literal in a step (and in the final rendered packet) is present in the allowed
    corpus (bound claims + delivered evidence spans + task text) OR is declared in that step's
    `derivations`/`assumptions`. Symbols/words are not gated (physics formulas share vocabulary with
    the task); bare numbers are the invention surface a wrong-convention packet would introduce.

A violation is `ungrounded_number` / `unknown_citation` / `missing_citation`: the render pipeline is
fixed and re-run, the packet is never hand-edited.
"""
from __future__ import annotations

import re

UNGROUNDED_NUMBER = "ungrounded_number"
UNKNOWN_CITATION = "unknown_citation"
MISSING_CITATION = "missing_citation"
BAD_STRUCTURE = "bad_structure"
BAD_ASSUMPTION = "bad_assumption"
BAD_DERIVATION = "bad_derivation"
TASK_LOCATOR = "task"

# A fact-bearing numeric literal: an integer or decimal, optionally signed, not part of an
# identifier. Excludes standalone step-order digits by requiring it to appear in a text field.
_NUMBER = re.compile(r"(?<![A-Za-z0-9_.])-?\d+(?:\.\d+)?(?![A-Za-z0-9_])")

# Structural scaffolding whose digits are NOT domain facts: source/locator ids (S-001#p2, p3) and
# markdown/step list markers at line start ("3. ..."). Stripped before numeric grounding so the
# gate scores physics constants, not citation ids or step numbers.
_LOCATOR_TOK = re.compile(r"\bS-\d+(?:#p\d+)?\b|\bp\d+\b")
_LIST_MARKER = re.compile(r"(?m)^\s*\d+\.\s")
# "Claim 3" / "step 4" are references to prompt scaffolding (the claim index / step order), not
# domain facts, so their digits are structural.
_SCAFFOLD_REF = re.compile(r"\b(?:Claim|step|Step)\s+\d+", re.IGNORECASE)


def _strip_structural(text: str) -> str:
    text = _LIST_MARKER.sub("", text)
    text = _SCAFFOLD_REF.sub(" ", text)
    return _LOCATOR_TOK.sub(" ", text)


def _numbers(text: str) -> list[str]:
    seen: dict[str, None] = {}
    for m in _NUMBER.finditer(_strip_structural(text)):
        seen.setdefault(m.group(0), None)
    return list(seen)


# The additive/multiplicative identities are ubiquitous in any numerical description ("returns 0",
# "1D", indices, normalization to 1) and are not a domain-convention invention surface, so gating
# them yields false positives without catching real invention. Load-bearing constants (2, 4, pi,
# signed strides, field values) stay gated.
_TRIVIAL_NUMBERS = frozenset({"0", "1", "-1"})


def _number_grounded(token: str, corpus_numbers: set[str], corpus_text: str) -> bool:
    """A number is grounded if it is a trivial identity, appears as a token in the corpus (or its
    unsigned form), or the literal substring appears in the corpus text (e.g. `2*pi`, `/4`)."""
    if token in _TRIVIAL_NUMBERS:
        return True
    if token in corpus_numbers:
        return True
    if token.lstrip("-") in corpus_numbers:
        return True
    return token in corpus_text or token.lstrip("-") in corpus_text


def _flagged_numbers(step: dict) -> set[str]:
    out: set[str] = set()
    for key in ("derivations", "assumptions"):
        for item in step.get(key, []):
            if isinstance(item, dict):
                for v in item.values():
                    if isinstance(v, list):
                        for x in v:
                            out.update(_numbers(str(x)))
                    else:
                        out.update(_numbers(str(v)))
    return out


def _step_text(step: dict) -> str:
    parts = [str(step.get("text", ""))]
    for f in step.get("field_breakdown", []):
        if isinstance(f, dict):
            parts.extend(str(v) for v in f.values())
    return " ".join(parts)


def validate_grounding(recipe: dict, bundle) -> list[str]:
    """Return `code: message` errors; empty means the recipe passes the gate."""
    errors: list[str] = []
    steps = recipe.get("steps")
    if not isinstance(steps, list) or not steps:
        errors.append(f"{BAD_STRUCTURE}: recipe has no steps")
        return errors

    corpus_text = bundle.allowed_text()
    corpus_numbers = set(_numbers(corpus_text))
    known = bundle.known_locators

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
            if loc != TASK_LOCATOR and loc not in known:
                errors.append(f"{UNKNOWN_CITATION}: {where} cites unknown locator {loc!r}")

        for a in step.get("assumptions", []):
            if not str(a.get("token", "")).strip() or not str(a.get("reason", "")).strip():
                errors.append(f"{BAD_ASSUMPTION}: {where} assumption needs token + reason: {a!r}")
        for d in step.get("derivations", []):
            if not str(d.get("token", "")).strip() or not d.get("from"):
                errors.append(f"{BAD_DERIVATION}: {where} derivation needs token + non-empty from: {d!r}")

        flagged = _flagged_numbers(step)
        for token in _numbers(_step_text(step)):
            if _number_grounded(token, corpus_numbers, corpus_text) or token in flagged:
                continue
            errors.append(f"{UNGROUNDED_NUMBER}: {where} uses number {token!r} with no citation/derivation/flag")
    return errors


def scan_rendered(markdown: str, bundle, recipe: dict) -> list[str]:
    """Belt-and-suspenders: no numeric literal in the FINAL packet may be ungrounded.

    The Delivered Evidence Spans block reproduces the corpus verbatim, so numbers there are grounded
    by construction; grounding is checked against corpus + all flagged tokens across steps.
    """
    corpus_text = bundle.allowed_text()
    corpus_numbers = set(_numbers(corpus_text))
    flagged: set[str] = set()
    for step in recipe.get("steps", []):
        flagged |= _flagged_numbers(step)
    errors: list[str] = []
    for token in _numbers(markdown):
        if _number_grounded(token, corpus_numbers, corpus_text) or token in flagged:
            continue
        errors.append(f"{UNGROUNDED_NUMBER}: rendered packet contains ungrounded number {token!r}")
    return errors
