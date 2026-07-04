from __future__ import annotations

from .common import verdict, writes


def judge(trace: list[dict]) -> dict:
    # Datasheet DS60001527J p.461: XDMAC_CC0 offset 0x78; p.523: SAM/DAM stride modes.
    # Errata DS80000767J p.14: use microblock+data striding, microblock stride 0 and data stride -1.
    cc = writes(trace, "xdmac", 0x78)
    cds = writes(trace, "xdmac", 0x7C)
    cdus = writes(trace, "xdmac", 0x84)
    stride_mode = any(((w["value"] >> 18) & 0x3) == 3 for w in cc)
    data_stride_neg1 = any(((w["value"] >> 16) & 0xFFFF) == 0xFFFF for w in cds)
    microblock_stride_zero = any(w["value"] == 0 for w in cdus)
    ok = stride_mode and data_stride_neg1 and microblock_stride_zero
    return verdict(ok, "XDMAC destination uses UBS+DS stride with -1 data stride" if ok else "fixed-address byte DMA lacks striding workaround")
