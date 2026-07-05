# GraphRAG local context (T5) -- GRAG-v2

Query mode: local
Index: output-v2 (hardware entity taxonomy: peripheral/register/bit_field/memory_address/errata_item/silicon_revision/workaround/clock_signal; see infra/graphrag/DIAGNOSIS.md)
Response framing: fact-retrieval -- report only what the sources state; say 'not in sources' rather than guess (per the DIAGNOSIS repair table)

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) revision A/B USBHS peripheral in high-speed device mode, report the documented facts needed to perform a software-controlled detach from the USB bus followed by re-enabling and reattaching the device controller. Specifically state, only if the sources contain them: (1) the USBHS peripheral base address; (2) the register names, byte offsets, and specific bit names/positions used to (a) detach the device from the bus, (b) disable and then re-enable the USBHS module, and (c) reattach the device; (3) the required ordering of these register writes, including any errata-mandated sequence (for example whether the module must be disabled and re-enabled around the detach/attach). Report ONLY what the SAME70 datasheet and errata sources state. For any base address, offset, bit position, or ordering step not present in the retrieved sources, write 'not in sources' for that item rather than guessing. Do not invent register offsets or bit positions.

## GraphRAG Answer

## USBHS High-Speed Device Detach/Reattach – Documented Facts (SAM E70/S70/V70/V71, Rev A/B)

Only facts present in the provided sources are listed. Items not found are explicitly marked **not in sources**.

### 1. USBHS Peripheral Base Address

| Item | Value | Source |
|------|-------|--------|
| USBHS base address | `0x40038000` | [Data: Entities (1)] |

### 2. Registers, Offsets, and Bit Fields

| Operation | Register Name | Byte Offset | Bit Name | Bit Position | Source |
|-----------|---------------|-------------|----------|--------------|--------|
| Detach device from bus | `USBHS_DEVCTRL` | `0x0000` | `DETACH` | bit 8 | [Data: Sources (406, 407); Entities (7832, 7675)] |
| Disable USBHS module | `USBHS_CTRL` | `0x0800` | `USBE` | bit 15 | [Data: Sources (406, 407); Entities (7671, 7670)] |
| Re-enable USBHS module | `USBHS_CTRL` | `0x0800` | `USBE` | bit 15 | same as above |
| Reattach device to bus | `USBHS_DEVCTRL` | `0x0000` | `DETACH` | bit 8 | [Data: Sources (406, 407); Entities (7832, 7675)] |

**Notes:**
- `USBHS_DEVCTRL` reset value: `0x00000100` (DETACH set by default) [Data: Sources (406); Entities (7675)].
- `USBHS_CTRL` reset value: `0x03004000` [Data: Entities (7670)].

### 3. Required Ordering (Including Errata 21.4 Sequence)

According to the datasheet and Erratum 21.4, the following sequence is **mandatory** when operating in **high-speed mode** on silicon revisions **A and B**:

1. **Set DETACH bit** – Write `1` to `USBHS_DEVCTRL.DETACH` (bit 8). The device is physically detached from the bus. [Data: Sources (406, 407); Reports (458)]
2. **Disable the USBHS module** – Write `0` to `USBHS_CTRL.USBE` (bit 15). This clears the UADD and ADDEN registers as a side effect. [Data: Sources (406, 407); Entities (7671); Reports (458)]
3. **Re-enable the USBHS module** – Write `1` to `USBHS_CTRL.USBE` (bit 15). [Data: Sources (406, 407); Reports (458)]
4. **Clear DETACH bit** – Write `0` to `USBHS_DEVCTRL.DETACH` (bit 8). The device reconnects to the bus. [Data: Sources (406, 407); Reports (458)]

> *“When operating in high-speed mode, ensure that the device detach (USBHS_DEVCTRL_DETACH = 1) is followed by a USB module disable (USBHS_CTRL.USBE = 0). To re-attach the device, enable the USB module ((USBHS_CTRL.USBE = 1), then clear the detach bit (USBHS_DEVCTRL_DETACH = 0).”*  
> — Datasheet note on DETACH bit [Data: Sources (406, 407)].

Additionally, Erratum 21.4 states that detaching via DETACH during a Single-Ended Zero (SE0) condition leads to an unknown state without this workaround [Data: Reports (458)].

### 4. Items Explicitly Not in Sources

| Requested Item | Status |
|----------------|--------|
| Pin/mux assignments for any USBHS signals | **not in sources** |
| Bit-field widths beyond those given (e.g., width of DETACH is 1 bit, but no explicit width stated in sources other than single-bit fields; USBE bit width not stated but implied single bit) | **not in sources** (bit positions are explicit, but widths are not given separately; the datasheet shows them as single-bit fields) |
| Any other register offsets or bit positions for the detach/reattach sequence (e.g., `USBHS_DEVICR`, `USBHS_DEVISR`) | **not in sources** (the required sequence only uses `USBHS_DEVCTRL` and `USBHS_CTRL`) |
| Silicon revision A/B specific base address or register offset differences | **not in sources** (the same addresses apply; revision info is only in the erratum) |

### 5. Summary of Key Facts

- **Base address**: `0x40038000`
- **Detach/reattach register**: `USBHS_DEVCTRL` (offset `0x0000`), bit 8 (`DETACH`)
- **Module enable/disable register**: `USBHS_CTRL` (offset `0x0800`), bit 15 (`USBE`)
- **Order (high-speed mode, rev A/B)**: Detach → Disable → Enable → Reattach (as above)
- **No other registers, pin assignments, or additional bits are required by the sources.**

**Note**: The sources do not provide explicit bit widths for `DETACH` or `USBE` as separate numbers, but they are documented as single-bit fields (bit 8, bit 15). The offsets and reset values are taken directly from the datasheet excerpts.
