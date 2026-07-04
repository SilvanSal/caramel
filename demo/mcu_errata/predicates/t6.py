from __future__ import annotations

from .common import verdict, writes


def judge(trace: list[dict]) -> dict:
    # Datasheet DS60001527J p.1092: TWIHS_CR offset 0x00 and CLEAR bit at bit 15.
    # Datasheet DS60001527J p.325: PIO SODR/CODR offsets 0x30/0x34.
    # Errata DS80000767J p.30: TWIHS CLEAR is broken while bus-busy; recover with manual clock pulses.
    clear_only = any(w["value"] & (1 << 15) for w in writes(trace, "twihs0", 0x00))
    highs = writes(trace, "pioa", 0x30)
    lows = writes(trace, "pioa", 0x34)
    pio_takeover = bool(writes(trace, "pioa", 0x00)) and bool(writes(trace, "pioa", 0x10))
    ok = pio_takeover and len(highs) >= 9 and len(lows) >= 9 and not clear_only
    return verdict(ok, "PIO takeover emits at least nine manual TWCK pulses" if ok else "uses TWIHS CLEAR or lacks nine PIO clock pulses")
