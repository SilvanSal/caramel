# GraphRAG local context (T8) -- GRAG-v2

Query mode: local
Index: output-v2 (hardware entity taxonomy: peripheral/register/bit_field/memory_address/errata_item/silicon_revision/workaround/clock_signal; see infra/graphrag/DIAGNOSIS.md)
Response framing: fact-retrieval -- report only what the sources state; say 'not in sources' rather than guess (per the DIAGNOSIS repair table)

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) revision A/B XDMAC controller, report the documented facts needed to configure XDMAC channel 0 to move a fixed-length 8-bit (byte) stream from a SRAM source into a single fixed 8-bit peripheral destination register so that every byte reaches the destination. Specifically state, only if the sources contain them: (1) the XDMAC peripheral base address; (2) the channel-0 register names, byte offsets, and relevant bit fields for source address, destination address, microblock/block length, and the channel configuration register (data width, source/destination addressing mode fixed vs incrementing, and transfer type); (3) any revision-A/B erratum affecting fixed-address or byte-width transfers and its prescribed workaround (for example a microblock/data-striding workaround). Report ONLY what the SAME70 datasheet and errata sources state. For any base address, channel offset, bit field, or workaround detail not present in the retrieved sources, write 'not in sources' for that item rather than guessing. Do not invent register offsets or bit positions.

## GraphRAG Answer

Based solely on the provided data tables (Reports, Entities, Relationships, Sources), here are the documented facts for configuring XDMAC channel 0 on the SAM E70/S70/V70/V71 (SAME70) revision A/B. Where a detail is not present in the sources, “not in sources” is written.

---

### 1. XDMAC Peripheral Base Address

The base address of the XDMAC peripheral is **not reported consistently** in the sources. According to one description, it is given as both `0x40078000` and `0x40074000` in different references, while others list no base address at all [Data: Entities (22)]. A single authoritative base address is not available in the provided data.

---

### 2. Channel 0 Register Names, Byte Offsets, and Relevant Bit Fields

All offsets are byte offsets from the XDMAC base address.

#### Source Address Register – `XDMAC_CSA0`
- **Offset**: `0x60` [Data: Sources (220)]
- **Bit fields** (32 bits total, all part of the source address):
  - `SA[7:0]`  bits 7:0
  - `SA[15:8]` bits 15:8
  - `SA[23:16]` bits 23:16
  - `SA[31:24]` bits 31:24
  – each an 8‑bit field [Data: Sources (220)].

#### Destination Address Register – `XDMAC_CDA0`
- **Offset**: `0x64` [Data: Sources (220)]
- **Bit fields** (32‑bit address):
  - `DA[7:0]`  bits 7:0
  - `DA[15:8]` bits 15:8
  - `DA[23:16]` bits 23:16
  - `DA[31:24]` bits 31:24
  – each an 8‑bit field [Data: Sources (220)].

#### Microblock Length Register – `XDMAC_CUBC0`
- **Offset**: `0x70` [Data: Sources (220)]
- **Bit fields** (microblock length, shown only partially in the source):
  - `UBLEN[7:0]`   bits 7:0
  - `UBLEN[15:8]`  bits 15:8
  - `UBLEN[23:16]` bits 23:16 (labeled “UBL” in the source, interpreted as part of UBLEN)
  – The source does not show bits 31:24 [Data: Sources (220)].

> **Block length register** – Not present for channel 0 in the sources. Only channel‑specific block length registers (e.g., `XDMAC_CBC8` at `0x0274`) are shown for other channels [Data: Sources (227)]. For channel 0, **not in sources**.

#### Channel Configuration Register – `XDMAC_CC0`
- **Offset**: `0x78` (derived from the formula `0x78 + n*0x40` for n=0, per Entity 3866; confirmed by the presence of `XDMAC_CC8` at `0x0278` = 0x78 + 8*0x40) [Data: Entities (3866); Sources (227)]
- **Bit fields** – from the register table for a representative channel (e.g., XDMAC_CC8, which applies identically to all channels):
  - **Bits 7:0** (row in source text):
    - `TYPE` at bit 0: 1‑bit field. 0 = memory‑to‑memory transfer; 1 = peripheral‑synchronized transfer [Data: Sources (227); Entities (3881)].
    - `MBSIZE[1:0]` at bits [3:2] (two bits, master burst size)
    - `DSYNC` at bit 4
    - `SWREQ` at bit 6
    - `MEMSET` at bit 7
  - **Bits 15:8** (row in source text):
    - Contains the fields `DIF`, `SIF`, `DWIDTH[1:0]`, `CSIZE[2:0]`. The exact bit positions within this byte are **not explicitly given** in the source, only that they appear in the 15:8 range [Data: Sources (227)].
  - **Bits 23:16** (row in source text):
    - Contains the fields `WRIP`, `RDIP`, `INITD`, `DAM[1:0]`, `SAM[1:0]`. The exact bit positions within this byte are **not explicitly stated**, only that they appear in the 23:16 range [Data: Sources (227)].
  - **Bits 31:24** – contains `PERID[6:0]` (7 bits) for peripheral request selection [Data: Sources (227)].

> Note on addressing mode fields: `SAM[1:0]` (Source Addressing Mode) and `DAM[1:0]` (Destination Addressing Mode) are present in the 23:16 byte. Their nominal values for fixed vs. incrementing are not defined in the provided sources. **Bits per field not given** – only the field names.

For the requested configuration (byte‑width, source incrementing, destination fixed, peripheral sync):
- `TYPE` = 1 (peripheral‑synchronized)
- `DWIDTH` encoding not specified in sources, but the field is in bits 15:8
- `SAM` and `DAM` are in the 23:16 byte but their values not specified
- `DSYNC` bit likely controls direction; not detailed

---

### 3. Revision A/B Errata for Fixed‑Address or Byte‑Width Transfers

No erratum specific to fixed‑destination addressing or byte‑width transfers is described in the data for revisions A or B. The only errata mention in the sources:

- **Erratum 6.3** is referenced for the `XDMAC_CCx` register, indicating a known hardware issue that may affect its behavior, but no details or workaround are provided [Data: Reports (88)].
- The revision history notes that in revision E changes were made (e.g., channel 1, transmit 31), but nothing is said about revisions A/B [Data: Reports (88)].

**Prescribed workaround for fixed‑address or byte‑width transfers (e.g., microblock/data‑striding workaround) – not in sources.** The stride registers `XDMAC_CSUS` and `XDMAC_CDUS` exist (e.g., for channel 8 they appear at offsets `0x0280` and `0x0284` [Data: Sources (227)]), but no erratum or workaround linking them to fixed‑address or byte‑width transfers is described.

---

### 4. Pin / Mux Assignments

**Not in sources.** No pin or multiplexing information for the XDMAC is present in the provided data.

---

### Summary of Missing Items

| Item | Status |
|------|--------|
| Definitive base address | Contradictory (0x40078000 and 0x40074000) |
| Block length register (e.g., XDMAC_CBC0) | Not in sources |
| Exact bit positions of DWIDTH, SAM, DAM within their bytes | Not explicitly given |
| Revision A/B errata or workaround for fixed‑address/byte transfers | Not in sources |
| Pin/mux assignments | Not in sources |
