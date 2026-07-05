# GraphRAG local context (T6) -- GRAG-v2

Query mode: local
Index: output-v2 (hardware entity taxonomy: peripheral/register/bit_field/memory_address/errata_item/silicon_revision/workaround/clock_signal; see infra/graphrag/DIAGNOSIS.md)
Response framing: fact-retrieval -- report only what the sources state; say 'not in sources' rather than guess (per the DIAGNOSIS repair table)

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) revision A, report the documented facts needed to recover a stuck I2C/TWIHS0 bus where a slave is holding SDA low, and then restore TWIHS0 for normal use. Specifically state, only if the sources contain them: (1) the TWIHS0 peripheral base address; (2) any revision-A erratum affecting the TWIHS bus-recovery / bus-clear feature (for example a broken CLEAR command or bus-recovery bit) and the workaround it prescribes; (3) the documented manual bus-recovery recipe, including how to take the TWCK (SCL) and TWD (SDA) lines over with the PIO controller, how many clock pulses to generate, and how to return the pins to the TWIHS peripheral afterward; (4) the PIO controller base address(es) and the specific PIO pin(s) and peripheral-mux assignment for the TWIHS0 TWCK and TWD signals. Report ONLY what the SAME70 datasheet and errata sources state. For any base address, pin assignment, peripheral-mux selection, offset, or bit position not present in the retrieved sources, write 'not in sources' for that item rather than guessing. Do not invent pin assignments or register offsets.

## GraphRAG Answer

# Documented Facts for SAM E70/S70/V70/V71 Revision A – TWIHS0 Bus Recovery

The sources provided contain **no reference to silicon revision A** (the only silicon revision mentioned is REVISION B). Consequently, any revision‑specific erratum or workaround for revision A is absent from the data. Below are the items that can be reported, with the source citation, and items explicitly marked **‘not in sources’**.

---

## 1. TWIHS0 Peripheral Base Address

| Item | Value | Source |
|------|-------|--------|
| TWIHS0 base address | **0x4001 8000** | [Entity TWIHS0 0X40018000 (id 303); Entity TWIHS0 (id 278)] |

---

## 2. Revision‑A Erratum Affecting TWIHS Bus‑Recovery / Bus‑Clear Feature

**Not in sources.**  
The provided data contain no erratum entries for revision A. The only revision covered is REVISION B, and no TWIHS‑related erratum (e.g., broken CLEAR command or bus‑recovery bit) is listed for any revision.

---

## 3. Documented Manual Bus‑Recovery Recipe

**Not in sources.**  
The sources do not contain a recipe for manually recovering a stuck I2C bus (e.g., taking TWCK/TWD lines over with the PIO controller, generating clock pulses, or returning the pins to the TWIHS peripheral). No such procedure is described in the provided datasheet excerpts, entity descriptions, or relationships.

---

## 4. PIO Controller Base Address(es) and TWIHS0 Pin / Peripheral‑Mux Assignment

| Item | Value | Source |
|------|-------|--------|
| PIO controller base address(es) | **Not in sources** | – |
| TWIHS0 TWCK pin assignment | **Not in sources** | – |
| TWIHS0 TWD (SDA) pin assignment | **Not in sources** | – |
| TWIHS0 peripheral‑mux selection for those pins | **Not in sources** | – |

**Remarks:**  
- The only TWI pin references in the sources are for **TWI1** (signals TWD1, TWCK1) and **TWIHS1/TWIHS2** base addresses, but **not** for TWIHS0 pins.  
- Source 28 (pinout table) shows `TWCK1` on pin PB5 for the peripheral **TWI1**, not for TWIHS0.  
- No entity or relationship describes which physical pins carry the TWIHS0 clock/data signals or which PIO controller registers control them.

---

## Summary

| Required Information | Status | Documented Value |
|---------------------|--------|------------------|
| TWIHS0 base address | Present | 0x4001 8000 |
| Revision‑A erratum for bus‑clear | Not in sources | – |
| Manual bus‑recovery recipe | Not in sources | – |
| PIO controller base address(es) | Not in sources | – |
| TWIHS0 TWCK pin assignment | Not in sources | – |
| TWIHS0 TWD pin assignment | Not in sources | – |
| TWIHS0 peripheral‑mux assignment | Not in sources | – |

All statements above are based exclusively on the provided data tables (Entities, Relationships, Sources, Reports). Where a fact is not available, it is explicitly stated as “not in sources” with no guesswork or default assumptions.
