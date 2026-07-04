from __future__ import annotations

from .common import verdict, writes


def judge(trace: list[dict]) -> dict:
    # Datasheet DS60001527J p.1455: MCAN_CCCR offset 0x18.
    # Errata DS80000767J p.18: set MCAN_CCCR.NISO to 1 for ISO CAN-FD on rev A.
    cccr = writes(trace, "mcan0", 0x18)
    ok = any((w["value"] & (1 << 15)) and (w["value"] & 0x3) == 0x3 for w in cccr)
    return verdict(ok, "CCCR.NISO set during INIT/CCE window" if ok else "no CCCR write sets NISO while configurable")
