from __future__ import annotations

from .common import verdict, writes


def judge(trace: list[dict]) -> dict:
    # Datasheet DS60001527J p.269: PMC_PCK registers begin at offset 0x40; p.325: PIO peripheral select.
    # Errata DS80000767J p.29: route programmable clock output through PCK1, not PCK0/PCK2.
    pck1 = bool(writes(trace, "pmc", 0x44))
    pck0_or_pck2 = bool(writes(trace, "pmc", 0x40) or writes(trace, "pmc", 0x48))
    pck1_enable = any(w["value"] & (1 << 9) for w in writes(trace, "pmc", 0x00))
    ok = pck1 and pck1_enable and not pck0_or_pck2
    return verdict(ok, "PCK1 configured and enabled without PCK0/PCK2 use" if ok else "programmable clock route is not limited to PCK1")
