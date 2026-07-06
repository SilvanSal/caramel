# CARAMEL Context

_Rendered by the CARAMEL-v6 apply pass (render_recipe.py): the bound claims and their verbatim evidence, synthesized once into a worked, cited register recipe. No finding ids._

## Coverage

coverage: incomplete

coverage_note: Bound claims cover the XDMAC byte/half-word fixed-address erratum, the stride workaround, channel 0 offsets, XDMAC_CC fields, and SRAM base. Coverage is incomplete because the extracted findings do not include the XDMAC peripheral base address.

## Worked Recipe

Configure XDMAC channel 0 to transfer 16 bytes from SRAM 0x20400000 to fixed peripheral address 0x40018034 using microblock-and-data-stride addressing to work around the fixed-address erratum.

1. Write XDMAC_CSA0 (offset 0x60) with source address 0x20400000.  -- cite: [p461-p462, p51]
2. Write XDMAC_CDA0 (offset 0x64) with destination address 0x40018034.  -- cite: [p461-p462, p51]
3. Write XDMAC_CUBC0 (offset 0x70) with UBLEN = 16 (number of data items).  -- cite: [p461-p462]
4. Write XDMAC_CC0 (offset 0x78) with fields: TYPE = 1 (PER_TRAN), DSYNC = 1 (MEM2PER), DWIDTH = 0 (BYTE), SAM = 1 (INCREMENTED_AM), DAM = 3 (UBS_DS_AM), MBSIZE = 0 (SINGLE), CSIZE = 0 (CHK_1), SWREQ = 1 (SWR_CONNECTED), MEMSET = 0, SIF = 0, DIF = 0, PERID = 0.  -- cite: [p518-p519, p14]
   - derived DAM = 3 from [DAM, 3] -- UBS_DS_AM to enable data stride for workaround
   - derived SAM = 1 from [SAM, 1] -- INCREMENTED_AM for source
   - derived DWIDTH = 0 from [DWIDTH, 0] -- BYTE transfer
   - derived DSYNC = 1 from [DSYNC, 1] -- Memory-to-peripheral
   - derived TYPE = 1 from [TYPE, 1] -- Synchronized transfer
   - derived SWREQ = 1 from [SWREQ, 1] -- Software request trigger
   - derived MBSIZE = 0 from [MBSIZE, 0] -- Single burst
   - derived CSIZE = 0 from [CSIZE, 0] -- Chunk size 1 data
5. Write XDMAC_CNDC0 (offset 0x68) with 0.  -- cite: [p451-p452]
6. Write XDMAC_CBC0 (offset 0x74) with 0.  -- cite: [p451-p452]
7. Write XDMAC_CDS_MSP0 (offset 0x7C) with SDS_MSP = 1 (source data stride) and DDS_MSP = -1 (destination data stride, two's complement).  -- cite: [p520-p522, p14]
   - derived SDS_MSP = 1 from [SDS_MSP, 1] -- Source data stride +1 to increment source address by data size (1 byte)
   - derived DDS_MSP = -1 from [DDS_MSP, -1] -- Destination data stride -1 to cancel the erratum increment, keeping address fixed
8. Write XDMAC_CSUS0 (offset 0x80) with SUBS = 0.  -- cite: [p451-p452, p521]
9. Write XDMAC_CDUS0 (offset 0x84) with DUBS = 0.  -- cite: [p451-p452, p522]
10. Write XDMAC_CIEx (offset 0x3C + n*0x40, n=0 => 0x3C) with BIE = 1.  -- cite: [p451-p452]
   - derived BIE = 1 from [BIE] -- Enable microblock interrupt
   - ASSUMPTION XDMAC_CIEx offset 0x3C: Not listed in offset claim; assumed from typical XDMAC register map pattern (channel registers at 0x00 + n*0x40, CIEx at 0x3C).
11. Write XDMAC_GIE (offset 0x004) with IE0 = 1.  -- cite: [p451-p452]
   - derived IE0 = 1 from [IEx] -- Enable channel 0 interrupt
   - ASSUMPTION XDMAC_GIE offset 0x004: Not listed in offset claim; assumed from typical XDMAC register map (global registers at low offsets).
12. Write XDMAC_GE (offset 0x008) with EN0 = 1.  -- cite: [p451-p452]
   - derived EN0 = 1 from [ENx] -- Enable channel 0
   - ASSUMPTION XDMAC_GE offset 0x008: Not listed in offset claim; assumed from typical XDMAC register map (global registers at low offsets).

## Cite or Flag

Every register, offset, bit field, address, and value in the recipe above is either cited to a datasheet/errata page locator or flagged as an explicit ASSUMPTION. Keep those citations in your code comments. Any value not supplied by a cited claim or the task is flagged above -- do not silently choose one.
