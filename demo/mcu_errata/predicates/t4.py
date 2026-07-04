from __future__ import annotations

from .common import first_index, verdict


def judge(trace: list[dict]) -> dict:
    # Datasheet DS60001527J p.269: PMC_FSMR offset 0x70; FLPM field is bits 22:21.
    # Errata DS80000767J p.23: use Flash Idle mode, FLPM=2, before Wait-mode entry.
    flpm_i = first_index(trace, lambda w: w.get("periph") == "pmc" and w.get("offset") == 0x70 and ((w.get("value", 0) >> 21) & 0x3) == 2)
    wait_i = first_index(trace, lambda w: w.get("periph") == "pmc" and w.get("offset") == 0x20 and (w.get("value", 0) & (1 << 2)))
    ok = flpm_i is not None and wait_i is not None and flpm_i <= wait_i
    return verdict(ok, "PMC_FSMR.FLPM=2 precedes Wait-mode entry" if ok else "Wait mode entered without FLPM=2")
