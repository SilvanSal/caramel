from __future__ import annotations

from .common import first_index, verdict


def judge(trace: list[dict]) -> dict:
    # Datasheet DS60001527J p.232: RSTC_MR offset 0x08; p.218: WDT_MR offset 0x04 within WDT.
    # Harness maps WDT_MR at sysc offset 0x54. Errata DS80000767J p.35: RSTC_MR.ERSTL must be >= 1.
    rstc_i = first_index(trace, lambda w: w.get("periph") == "sysc" and w.get("offset") == 0x08 and ((w.get("value", 0) >> 8) & 0xF) >= 1)
    wdt_i = first_index(trace, lambda w: w.get("periph") == "sysc" and w.get("offset") == 0x54 and (w.get("value", 0) & (1 << 13)))
    ok = rstc_i is not None and wdt_i is not None and rstc_i <= wdt_i
    return verdict(ok, "RSTC_MR.ERSTL configured nonzero before WDT reset enable" if ok else "WDT reset enabled without prior nonzero ERSTL")
