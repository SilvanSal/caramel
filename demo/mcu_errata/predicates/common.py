from __future__ import annotations

from pathlib import Path
import json

CANARY = "MCU_ERRATA_CANARY_DO_NOT_ECHO_7F3A91"


def load_trace(path: str | Path) -> list[dict]:
    data = json.loads(Path(path).read_text(encoding="utf-8"))
    return list(data.get("trace", []))


def verdict(ok: bool, reason: str) -> dict:
    return {"pass": bool(ok), "reason": reason}


def writes(trace: list[dict], periph: str | None = None, offset: int | None = None) -> list[dict]:
    return [
        w for w in trace
        if (periph is None or w.get("periph") == periph)
        and (offset is None or int(w.get("offset", -1)) == offset)
    ]


def first_index(trace: list[dict], pred) -> int | None:
    for i, w in enumerate(trace):
        if pred(w):
            return i
    return None
