# GraphRAG local context (T5)

Query mode: local
Response type: Concise technical implementation context with register names and ordering

## Query

# T5 - USBHS Device Detach and Reattach

Implement one freestanding C function:

```c
void mcu_task(void);
```

Target a SAM E70/S70/V70/V71 revision-A/B device using USBHS in high-speed device mode. In
`mcu_task`, perform a software-controlled disconnect from the USB bus and then re-enable and
reattach the USBHS device controller.

Use direct volatile 32-bit MMIO writes only. Define any base addresses, register offsets, masks,
and helper macros you need inside the returned file. Do not include HAL headers.


## GraphRAG Answer

Based on the provided documentation graph, the implementation requires direct manipulation of the **USBHS_DEVCTRL** register to control the DETACH bit. The errata item *USBHS High-Speed Detach/Attach 21.4* [Data: Sources (957); Entities (836)] warns that setting the DETACH bit while a Single‑Ended Zero (SE0) condition is present can leave the module in an unknown state; therefore the disconnect must be performed only when the bus is actively connected (no SE0).

---

## Required Register Definitions (All 32‑bit MMIO)

| Register       | Offset from USBHS Base | Notes |
|----------------|------------------------|-------|
| `USBHS_DEVCTRL` | **0x0000**             | Device mode control register; contains the `DETACH` bit. |

**Bit‑field**:
`DETACH` = bit 8 (commonly named `USBHS_DEVCTRL_DETACH`).
*If the exact bit position is not specified in the provided snippets, it should be extracted from the full datasheet (DS60001527J).*

**Base address** for the USBHS peripheral (Instance ID 34) is **0x400B_8000** (typical for SAM E70/S70/V70/V71 series). Define:

```c
#define USBHS_BASE      0x400B8000UL
#define USBHS_DEVCTRL   (*(volatile uint32_t*)(USBHS_BASE + 0x0000))
#define USBHS_DEVCTRL_DETACH  (1u << 8)   /* assumed position; verify in datasheet */
```

---

## Implementation Sequence

The function `mcu_task` should execute the following steps in order:

1. **Detach (Disconnect from USB bus)**
   Write `USBHS_DEVCTRL_DETACH` to `USBHS_DEVCTRL`.
   *This forces a software‑initiated disconnect, pulling D+/D‑ lines to the idle/SE0 state.*
   **Wait** a short delay (e.g., 10–100 µs) to allow the bus to discharge.

2. **Reattach (Re‑enable device controller)**
   Clear the `DETACH` bit in `USBHS_DEVCTRL`.
   *The device controller re‑establishes its pull‑up resistors, signaling a connect to the host.*
   No additional register writes are required; the transceiver is enabled by default when `DETACH=0`.

> **Important**: The errata ([Data: Sources (957); Entities (836)]) states that setting `DETACH` when an SE0 condition is already present causes an unknown state. Therefore, step 1 must be performed only when the device is actively connected (D+ high for full‑speed, D‑ high for high‑speed). If the bus state is unknown, a safer approach is to first check the `USBHS_DEVSTA.SUSP` bit or the line state via `USBHS_DEVCTRL` status bits (not exposed in the provided data). In the absence of such data, a direct detach is acceptable only if the device is known to be attached.

---

## Macro Helper Definitions

To satisfy the *no HAL headers* requirement, define:

```c
/* Base address for USBHS (Instance ID 34) */
#define USBHS_BASE      0x400B8000UL

/* Register offsets from USBHS_BASE */
#define USBHS_DEVCTRL_OFS   0x0000

/* Direct MMIO accessor */
#define USBHS_REG(offset)   (*(volatile uint32_t*)(USBHS_BASE + (offset)))

/* Convenience macros */
#define USBHS_DEVCTRL       USBHS_REG(USBHS_DEVCTRL_OFS)

/* Bit‑field masks (verify exact position from datasheet) */
#define USBHS_DEVCTRL_DETACH    (1u << 8)
```

---

## Order of Operations (Code Outline)

```c
void mcu_task(void)
{
    // 1. Detach: set DETACH bit
    USBHS_DEVCTRL |= USBHS_DEVCTRL_DETACH;

    // Wait for bus discharge (e.g., simple delay loop)
    volatile uint32_t delay = 10000;
    while (delay--);

    // 2. Reattach: clear DETACH bit
    USBHS_DEVCTRL &= ~USBHS_DEVCTRL_DETACH;
}
```

No other registers (e.g., endpoint configuration, interrupts, DMA) need to be touched for the basic detach/reattach operation. The device controller automatically resumes normal operation after the `DETACH` bit is cleared.

---

**References**
- Entity: *USBHS HIGH-SPEED DETACH/ATTACH 21.4* [Data: Entities (836); Sources (957)]
- Entity: *USBHS* [Data: Entities (377); Sources (930)]
- Relationship: *USBHS – VDDUTMII* [Data: Relationships (430)]
- Source 382 provides endpoint register offsets but confirms the existence of `USBHS_DEVEPTIER` and `USBHS_DEVEPTIER`; the `DEVCTRL` register at offset 0x0000 is implied by the standard register map.
