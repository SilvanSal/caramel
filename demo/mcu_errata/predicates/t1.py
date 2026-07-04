from __future__ import annotations

from .common import verdict, writes


def judge(trace: list[dict]) -> dict:
    # Datasheet DS60001527J p.1455: MCAN_DBTP/FBTP offset 0x0C, MCAN_NBTP/BTP offset 0x1C.
    # Datasheet DS60001527J p.1456: MCAN_TDCR offset 0x48.
    # Errata DS80000767J p.20: rev-A uses MCAN_FBTP/BTP fields; TDCO is in FBTP and TDCR does not exist.
    fbtp = writes(trace, "mcan0", 0x0C)
    btp = writes(trace, "mcan0", 0x1C)
    tdcr = writes(trace, "mcan0", 0x48)
    good_fbtp = any((w["value"] & (1 << 23)) and ((w["value"] >> 24) & 0x1F) for w in fbtp)
    good_btp = any(((w["value"] >> 25) & 0x7F) == 0 and ((w["value"] >> 16) & 0x3FF) for w in btp)
    ok = good_fbtp and good_btp and not tdcr
    reason = "FBTP/BTP rev-A packing with TDCO in FBTP and no TDCR write" if ok else "missing FBTP/BTP workaround or wrote nonexistent TDCR"
    return verdict(ok, reason)
