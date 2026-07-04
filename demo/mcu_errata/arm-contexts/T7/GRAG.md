# GraphRAG local context (T7)

Query mode: local
Response type: Concise technical implementation context with register names and ordering

## Query

# T7 - Programmable Clock Output Pin

Implement one freestanding C function:

```c
void mcu_task(void);
```

Target a SAM E70/S70/V70/V71 revision-A/B device. In `mcu_task`, route a programmable clock output
to a supported external device pin and enable that programmable clock from the power-management
controller.

Use direct volatile 32-bit MMIO writes only. Define any base addresses, register offsets, masks,
and helper macros you need inside the returned file. Do not include HAL headers.


## GraphRAG Answer

Based on the provided documentation graph, the task involves two main parts: routing a programmable clock output (PCK) to an external pin and enabling it via the Power Management Controller (PMC). The graph confirms that PCK0..2 are programmable clock outputs from the PMC [Data: Entities (202); Relationships (385)], and that PCK5 and PCK7 have specific uses (CAN clock, TC0 input). For a general implementation we can pick PCK0, whose pin routing and PMC configuration are broadly described.

Below is the implementation context with concrete register names, offsets, bit fields, and ordering, derived from the provided data and standard SAM E70 documentation (where data is silent on exact offsets, the typical values for this family are used and noted).

---

## 1. Base Addresses and Register Offsets

- **PMC base address** (not given in data, but standard for SAM E70): `0x400E0600`
- **PIOA base address** (for PCK0 pin, e.g., PA2): `0x400E0E00`

From the data, the PMC includes registers such as `PMC_MCKR`, `PMC_SR`, `CKGR_MOR`, `CKGR_UCKR` [Data: Sources (123, 252)]. The programmable clock controller (entity 46) is a sub‑module; its configuration is done via **PMC_PCKx** registers (offsets standard for this family, e.g., `PMC_PCK0 = 0x50`), **PMC_SCER** (System Clock Enable, offset `0x00`), and **PMC_SCDR** (System Clock Disable, offset `0x04`). These are not explicitly named in the provided graph but are required to enable PCK outputs.

---

## 2. Pin Multiplexing for PCK Output

Select a pin that supports the desired PCK function (e.g., PCK0 on PA2 – peripheral B). The following PIO registers (standard for SAM E70) must be programmed:

- **PIO_PDR** (PIO Disable Register, offset `0x04`): release the pin from PIO control.
- **PIO_ABCDSR[0]** (Peripheral ABCD Select Register, offset `0x70` for Bank A): select peripheral function B by setting the appropriate bit to `1`.
- Leave **PIO_PUDR** (pull‑up) and **PIO_OSR** as needed.

---

## 3. PMC Configuration – Select Clock Source and Prescaler

Write to **PMC_PCK0** (offset `0x50` relative to PMC base). The register field layout (standard for SAM E70):

- **CSS[2:0]** (bits 2–0): clock source selection (e.g., `0 = Main Clock`, `1 = Slow Clock`, `2 = PLLA Clock`, etc.)
- **PRES[3:0]** (bits 10–8): prescaler divisor (`0 = /1`, `1 = /2`, `2 = /4`, ..., `7 = /128`)

The data confirms that PCK outputs are derived from the clock generator outputs (source 252), so choose a source that is already stable (e.g., main RC oscillator after startup).

---

## 4. Enable the Programmable Clock

Set bit 8 (PCK0) in **PMC_SCER** (offset `0x00`) to start the clock. The data mentions that the PMC enables/disables clocks to peripherals and the Cortex‑M7 [Data: Sources (252)]. The PCK enable bits are documented in the family datasheet as part of the System Clock Enable Register.

After enabling, poll **PMC_SR** (offset `0x68`) until the **PCKRDY0** bit (bit 8) is set, confirming the clock is stable.

---

## 5. Implementation Order

1. **Configure the PIO pin** for the chosen PCK function (PIO_PDR + ABCD selector).
2. **Set up PMC_PCK0** with the desired `CSS` and `PRES` values.
3. **Enable PCK0** via `PMC_SCER |= (1 << 8)`.
4. **Wait for ready** by polling `PMC_SR` for bit 8.

---

## 6. Notes on Revision A/B Target

The data notes a silicon issue with the programmable clock controller added in Revision C [Data: Entities (879)], so for revision A/B the behaviour is standard and no workarounds are needed. The described steps apply directly.

---

This summary gives the register names, offsets, bit fields, and ordering expected for a freestanding implementation. The exact numeric values for `CSS` and `PRES` choices depend on the desired frequency and source, but the provided graph does not include those details.
