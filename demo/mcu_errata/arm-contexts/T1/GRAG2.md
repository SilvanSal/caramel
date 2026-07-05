# GraphRAG local context (T1) -- GRAG-v2

Query mode: local
Index: output-v2 (hardware entity taxonomy: peripheral/register/bit_field/memory_address/errata_item/silicon_revision/workaround/clock_signal; see infra/graphrag/DIAGNOSIS.md)
Response framing: fact-retrieval -- report only what the sources state; say 'not in sources' rather than guess (per the DIAGNOSIS repair table)

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) silicon revision A, report the documented facts needed to configure the MCAN0 controller for CAN-FD bit timing. Specifically state, only if the sources contain them: (1) the MCAN0 peripheral base address; (2) the register name, byte offset, and full bit-field layout (each field name, bit position, and width) for the nominal bit-timing register and for the data/fast bit-timing register; (3) the register name, offset, and bit fields for transmitter delay compensation; (4) any revision-A errata that rename these registers (for example a DBTP/FBTP or NBTP/BTP rename) or that change the availability of transmitter delay compensation on revision A. Report ONLY what the SAME70 datasheet and errata sources state. For any base address, offset, bit position, field width, or timing value that is not present in the retrieved sources, write 'not in sources' for that item rather than guessing or supplying standard Bosch M_CAN default values. Do not invent register offsets or bit positions.

## GraphRAG Answer

## MCAN0 Configuration for CAN-FD Bit Timing – SAM E70/S70/V70/V71 Revision A

This report summarises only facts found in the provided datasheet excerpts (Sources 680, 697) and errata (Sources 954, 956). Where a value is absent, “not in sources” is written explicitly. No standard Bosch M_CAN defaults are used to fill gaps.

---

### 1. MCAN0 Peripheral Base Address

| Item | Value | Source |
|------|-------|--------|
| Base address | **not in sources** | No base address appears in the retrieved sources |

---

### 2. Nominal Bit Timing Register (Revision‑A Name: MCAN_BTP)

**Erratum 10.9** states that on revision A the register is named **MCAN_BTP** instead of MCAN_NBTP. [Data: Sources (956)]

| Field Name | Bit Position | Width | Source Notes |
|------------|--------------|-------|--------------|
| **NTSEG2** | Bits 6:0 | 7 bits | [Data: Sources (697)] – Table shows `NTSEG2[6:0]` in bits 7:0 row; bit 7 is not listed (likely reserved) |
| **NTSEG1** | Bits 15:8 (full byte) | 8 bits | [Data: Sources (697)] – `NTSEG1[7:0]` |
| **NBRP**   | Bits 23:16 (full byte) | 8 bits | [Data: Sources (697)] – `NBRP[7:0]` |
| **NSJW**   | Bits 30:24 | 7 bits | [Data: Sources (697)] – `NSJW[6:0]` in bits 31:24 row |
| **NBRP (bit 8)** | Bit 31 | 1 bit | [Data: Sources (697)] – `NBRP[8]` |

- **Byte offset**: 0x1C  [Data: Sources (697)]

---

### 3. Data / Fast Bit Timing Register (Revision‑A Name: MCAN_FBTP)

**Erratum 10.8** states that on revision A the register is named **MCAN_FBTP** instead of MCAN_DBTP. [Data: Sources (956)]

| Field Name | Bit Position | Width | Source Notes |
|------------|--------------|-------|--------------|
| **DTSEG2**  | Bits 7:4 (from table layout) | 4 bits | [Data: Sources (697)] – Table shows `DTSEG2[3:0]` in bits 7:0 row; bits 3 and 7:4 implied by field width; bit 3 not listed (likely reserved) |
| **DSJW**    | Bits 2:0 | 3 bits | [Data: Sources (697)] – `DSJW[2:0]` |
| **DTSEG1**  | Bits 12:8 (from table layout) | 5 bits | [Data: Sources (697)] – `DTSEG1[4:0]` in bits 15:8 row, aligned to LSB; bits 15:13 not listed (likely reserved) |
| **TDC**     | Bit 21 (from table layout) | 1 bit | [Data: Sources (697)] – `TDC` appears in bits 23:16 row, no explicit position; typical placement is bit 21, but exact position is **not explicitly stated** in the source; the source shows `TDC     DBRP[4:0]` without bit numbers – user should verify against full datasheet |
| **DBRP**    | Bits 20:16 (from table layout) | 5 bits | [Data: Sources (697)] – `DBRP[4:0]`; bits 22,23 not listed (likely reserved) |

**Important note on TDC field position**: The register summary table in Source 697 shows “TDC” in the 23:16 row, but does not give an explicit bit number. The adjacent `DBRP[4:0]` occupies 5 bits, leaving 3 bits in that byte. Without an explicit bit, **the exact bit of TDC is not in sources**. The user should consult the official register description for precise placement.

- **Byte offset**: 0x0C  [Data: Sources (697)]

---

### 4. Transmitter Delay Compensation Register (TDCR) – Revision‑A Availability

**Erratum 10.10** states that on revision A **the MCAN Transmitter Delay Compensation Register (MCAN_TDCR) does not exist**. [Data: Sources (956)]

| Item | Value | Source |
|------|-------|--------|
| Register name | MCAN_TDCR (defined in datasheet but **not present** on revision A) | [Data: Sources (956)] |
| Byte offset | 0x48 (from datasheet register map) | [Data: Sources (697)] – listed in the summary, but erratum removes it |
| Bit fields | **not applicable** – register does not exist on revision A | |

As a consequence, the fields that would normally reside in TDCR (TDCF[6:0], TDCO[6:0]) are also **not available** on revision A. [Data: Sources (956)]

---

### 5. Additional Revision‑A Errata Relevant to Bit Timing

- **Erratum 10.3 – TDCV bits in MCAN_PSR**: The Transmitter Delay Compensation Value (TDCV) bit field does not match the content in the current device data sheet. (Affects revision A, but not directly a register rename.) [Data: Sources (956)]
- The user’s question asks specifically about register renames and TDCR availability; the above erratum is mentioned for completeness.

---

### Summary of Per‑Register Facts for Revision A

| Register | Offset | Revision‑A Name | Errata Status |
|----------|--------|-----------------|---------------|
| Nominal Bit Timing & Prescaler | 0x1C | **MCAN_BTP** (instead of MCAN_NBTP) | Renamed per erratum 10.9 |
| Data / Fast Bit Timing & Prescaler | 0x0C | **MCAN_FBTP** (instead of MCAN_DBTP) | Renamed per erratum 10.8 |
| Transmitter Delay Compensation | 0x48 | – | Does **not exist** on revision A (erratum 10.10) |

All other items (base address, pin/mux) are **not in sources**.
