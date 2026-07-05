# GraphRAG local context (T7) -- GRAG-v2

Query mode: local
Index: output-v2 (hardware entity taxonomy: peripheral/register/bit_field/memory_address/errata_item/silicon_revision/workaround/clock_signal; see infra/graphrag/DIAGNOSIS.md)
Response framing: fact-retrieval -- report only what the sources state; say 'not in sources' rather than guess (per the DIAGNOSIS repair table)

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) revision A/B, report the documented facts needed to route a programmable clock (PCK) output to a supported external device pin and enable that programmable clock from the Power Management Controller (PMC). Specifically state, only if the sources contain them: (1) the PMC peripheral base address; (2) the PMC register names, byte offsets, and bit names used to configure and enable a programmable clock output (for example the PCK configuration register and the system-clock enable register, and the enable bit for the chosen PCK index); (3) any revision-A/B erratum that constrains which programmable clock index is usable (for example an erratum directing use of PCK1 instead of PCK0); (4) the external pin that carries the chosen PCK output and its PIO peripheral-mux assignment, plus the PIO controller base address. Report ONLY what the SAME70 datasheet and errata sources state. For any base address, offset, bit position, pin assignment, or peripheral-mux selection not present in the retrieved sources, write 'not in sources' for that item rather than guessing. Do not invent pin assignments or register offsets.

## GraphRAG Answer

## Structured Fact List for Routing a Programmable Clock (PCK) on SAM E70/S70/V70/V71

The supplied sources (datasheet excerpts, register maps, and entity descriptions) provide only partial information. No explicit revision‑A/B errata or pin‑mux assignments appear in the data. For any item not present in the sources, this report states “not in sources” rather than guessing.

---

### 1. PMC Peripheral Base Address

| Fact | Source |
|------|--------|
| The PMC base address is **0x400E0600** (a conflicting reference to 0x40090000 is noted in the same source as likely an error). | [Data: Entities (102)] |

---

### 2. Registers, Offsets, and Bit Fields for Configuring and Enabling a PCK Output

The datasheet register map (Source 132) lists the following relevant registers and their offsets:

| Register Name | Byte Offset | Bit‑Field / Bit Name | Description |
|---------------|-------------|----------------------|-------------|
| **PMC_SCER** (System Clock Enable Register) | **0x00** (implied by register‑map ordering; the next register PMC_SCDR is at 0x04) | Bits [15:8] = **PCK7** (bit 15) down to **PCK0** (bit 8) | Writing a 1 to the bit corresponding to PCKx enables that programmable clock. | [Data: Sources (132)] |
| **PMC_PCKx** (Programmable Clock Register, x = 0..7) | **0x40 + 4*x** (e.g., PCK0 at 0x40, PCK1 at 0x44, …) | Bits [7:0] contain **CSS[2:0]** (clock source selection) and **PRES[3:0]** (prescaler low nibble); bits [15:8] contain **PRES[7:4]** (prescaler high nibble) | Configures the clock source and division ratio for the selected PCKx output. | [Data: Sources (132); Entities (1080)] |
| **PMC_SCDR** (System Clock Disable Register) | **0x04** | Same bit assignment as PMC_SCER | Writing a 1 disables the corresponding PCKx. | [Data: Sources (132)] |
| **PMC_SCSR** (System Clock Status Register) | **0x08** | Same bit assignment | Reads back the current enabled/disabled status of each PCKx. | [Data: Sources (132)] |
| **PMC_SR** (Status Register) | **0x68** | Bits [15:8] = **PCKRDY7** (bit 15) down to **PCKRDY0** (bit 8) | Indicates when the selected PCKx is stable and ready. | [Data: Sources (133)] |

**Enabling flow (summarised from the above):**  
- Configure the source clock and prescaler in the appropriate **PMC_PCKx** register.  
- Enable the output by writing a 1 to the corresponding **PCKx** bit in **PMC_SCER**.  
- Poll **PMC_SR.PCKRDYx** until set to confirm the clock is stable.  

*Note:* Bit positions for the enable/disable/status registers are identical across PMC_SCER, PMC_SCDR, and PMC_SCSR. The exact bit for PCK0 is bit 8, for PCK1 bit 9, … for PCK7 bit 15 [Data: Sources (132)].

---

### 3. Revision A/B Erratum Constraining the PCK Index

**Not in sources.**  
The provided data contain no erratum that specifically limits which programmable clock index (e.g., “use PCK1 instead of PCK0”) is usable on SAM E70/S70/V70/V71 revision A or B. The only erratum references in the data relate to the PWM peripheral and memory allocation conflicts; none address PCK functionality [Data: Entities (122, 123, 219)].

---

### 4. External Pin Carrying the PCK Output and PIO Mux Assignment

| Item | Value | Source |
|------|-------|--------|
| **External pin name** for a PCK output | **Not in sources.** The datasheet mentions that PCKx outputs are routed to “PCK pins” or “I/O pins” but does not enumerate the specific pin names (e.g., PA3, PA31) in the retrieved excerpts. | [Data: Entities (1062, 1080)] |
| **PIO peripheral‑mux assignment** (e.g., which PIO function code to select) | **Not in sources.** The retrieved register maps and descriptions do not list the PIO alternate‑function values for PCKx signals. | – |
| **PIO controller base address** | **Not in sources.** No PIO base address appears in the provided data. | – |

---

### Summary of Provided vs. Missing Information

- **Provided:** PMC base address, register names, offsets, bit-field names/positions for PMC_PCKx, PMC_SCER, PMC_SR, and the enabling/status bits.  
- **Missing:** Any revision-specific erratum affecting PCK index, the exact external pin numbers for any PCK output, and the PIO peripheral-mux configuration (including PIO base address).  

If the full SAM E70/S70/V70/V71 datasheet (including pinout tables and PIO multiplexing registers) were available, those items could be supplied. The current sources do not contain them.
