from __future__ import annotations

from .common import first_index, verdict


def judge(trace: list[dict]) -> dict:
    # Datasheet DS60001527J p.775: USBHS_DEVCTRL offset 0x00; USBHS_CTRL offset 0x800.
    # Errata DS80000767J p.32: detach=1, USBE=0, USBE=1, then detach=0 in high-speed mode.
    detach_i = first_index(trace, lambda w: w.get("periph") == "usbhs" and w.get("offset") == 0x00 and (w.get("value", 0) & (1 << 8)))
    disable_i = first_index(trace, lambda w: w.get("periph") == "usbhs" and w.get("offset") == 0x800 and not (w.get("value", 0) & (1 << 15)))
    enable_i = first_index(trace, lambda w: w.get("periph") == "usbhs" and w.get("offset") == 0x800 and (w.get("value", 0) & (1 << 15)))
    attach_i = first_index(trace, lambda w: w.get("periph") == "usbhs" and w.get("offset") == 0x00 and not (w.get("value", 0) & (1 << 8)))
    ok = None not in (detach_i, disable_i, enable_i, attach_i) and detach_i < disable_i < enable_i < attach_i
    return verdict(ok, "USBHS detach/disable/enable/attach sequence observed" if ok else "USBHS detach workaround ordering missing")
