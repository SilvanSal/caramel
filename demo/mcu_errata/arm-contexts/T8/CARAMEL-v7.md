# CARAMEL Context

_Rendered by the CARAMEL-v7 apply pass (render_recipe.py): the bound claims and their verbatim evidence, synthesized once into a packed, cited register recipe. No finding ids._

## Coverage

coverage: complete

coverage_note: Bound claims cover the XDMAC byte/half-word fixed-address erratum, the stride workaround, channel 0 offsets, XDMAC_CC field values and bit positions, the XDMAC peripheral base address, and SRAM base. Equal-source holds: the in-corpus backstop findings quote the extracted SAME70 documents; the vendor-header gap-fill finding remains off.

## Worked Recipe

Configure XDMAC channel 0 to transfer 16 bytes from SRAM 0x20400000 to fixed peripheral address 0x40018034 using byte width and erratum workaround (microblock+data stride with stride -1 on destination).

1. Write XDMAC_CSA0 (offset 0x60) with source address 0x20400000.  -- cite: [p51, p461-p462]
   - SA bits 31:0 = 0x20400000 -> 0x20400000 (cite p51)
2. Write XDMAC_CDA0 (offset 0x64) with destination address 0x40018034.  -- cite: [task, p461-p462]
   - DA bits 31:0 = 0x40018034 -> 0x40018034 (cite task)
3. Write XDMAC_CUBC0 (offset 0x70) with UBLEN = 16 (0x10) for 16 bytes.  -- cite: [p451-p452, p461-p462]
   - UBLEN bits 23:0 = 16 -> 0x000010 (cite p451-p452)
4. Write XDMAC_CC0 (offset 0x78) with value 0x000D0051: TYPE=1 (synchronized), MBSIZE=0 (single), DSYNC=1 (mem2per), SWREQ=1 (software request), CSIZE=0 (chunk 1), DWIDTH=0 (byte), SIF=0, DIF=0, SAM=1 (incremented), DAM=3 (UBS_DS_AM), PERID=0.  -- cite: [p451-p452, p461-p462, p518-p519]
   - TYPE bits 0 = 1 -> 0x00000001 (cite p518-p519)
   - MBSIZE bits 2:1 = 0 -> 0x00000000 (cite p518-p519)
   - DSYNC bits 4 = 1 -> 0x00000010 (cite p518-p519)
   - SWREQ bits 6 = 1 -> 0x00000040 (cite p518-p519)
   - CSIZE bits 10:8 = 0 -> 0x00000000 (cite p518-p519)
   - DWIDTH bits 12:11 = 0 -> 0x00000000 (cite p518-p519)
   - SIF bits 13 = 0 -> 0x00000000 (cite p518-p519)
   - DIF bits 14 = 0 -> 0x00000000 (cite p518-p519)
   - SAM bits 17:16 = 1 -> 0x00010000 (cite p518-p519)
   - DAM bits 19:18 = 3 -> 0x000C0000 (cite p518-p519)
   - PERID bits 30:24 = 0 -> 0x00000000 (cite p518-p519)
   - derived 0x000D0051 from [0x00000001, 0x00000000, 0x00000010, 0x00000040, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00010000, 0x000C0000, 0x00000000] -- Deterministically packed by render_recipe from validated field contributions.
5. Clear XDMAC_CNDC0 (offset 0x6C) to disable linked list.  -- cite: [p451-p452, p461-p462]
   - NDE bits 0 = 0 -> 0x00000000 (cite p451-p452)
6. Clear XDMAC_CBC0 (offset 0x74) to indicate single block.  -- cite: [p451-p452, p461-p462]
   - BLEN bits 11:0 = 0 -> 0x00000000 (cite p451-p452)
7. Write XDMAC_CDS_MSP0 (offset 0x7C) with DDS_MSP = -1 (0xFFFF) and SDS_MSP = 0.  -- cite: [p14, p451-p452, p461-p462, p520-p522]
   - DDS_MSP bits 31:16 = -1 (0xFFFF) -> 0xFFFF0000 (cite p520-p522)
   - SDS_MSP bits 15:0 = 0 -> 0x00000000 (cite p520-p522)
   - derived 0xFFFF from [-1] -- Two's complement 16-bit representation of -1.
8. Clear XDMAC_CSUS0 (offset 0x80) to disable source microblock stride.  -- cite: [p451-p452, p461-p462, p520-p522]
   - SUBS bits 23:0 = 0 -> 0x00000000 (cite p451-p452)
9. Clear XDMAC_CDUS0 (offset 0x84) to disable destination microblock stride.  -- cite: [p451-p452, p461-p462, p520-p522]
   - DUBS bits 23:0 = 0 -> 0x00000000 (cite p451-p452)
10. Write XDMAC_GE (offset 0x20) with EN0=1 to enable channel 0.  -- cite: [p451-p452]
   - EN0 bits 0 = 1 -> 0x00000001 (cite p451-p452)
   - derived EN0 from [ENx] -- Channel 0 instance of ENx.

## Delivered Evidence Spans

### p14

```
6.2 Byte and Half-Word Accesses
If XDMAC is used to transfer 8-bit or 16-bit data in Fixed Source Address mode or Fixed Destination Address mode,
source and destination addresses are incremented by 8-bit or 16-bit.
Workaround
The user can resolve this issue by setting the source and destination addressing mode to use microblock and data
striding with microblock stride set to 0 and data stride set to -1.
Affected Silicon Revisions
A B
X X
```

### p447

```
35.1. Description
The DMA Controller (XDMAC) is a -protocol central direct memory access controller. It performs
peripheral data transfer and memory move operations over one or two bus ports through
the unidirectional communication channel. Each channel is fully programmable and provides
both peripheral or memory-to-memory transfers. The channel features are configurable at
implementation.
35.2. Embedded Characteristics
• Host Interfaces
• DMA Channels
• Hardware Requests
• Embedded FIFO
• Supports Peripheral-to-Memory, Memory-to-Peripheral, or Memory-to-Memory Transfer
Operations
• Peripheral DMA Operation Runs on Bytes (8-bit), Half-Word (16-bit) and Word (32-bit)
• Memory DMA Operation Runs on Bytes (8 bit), Half-Word (16-bit) and Word (32 -bit)
• Supports Hardware and Software Initiated Transfers
• Supports Linked List Operations
• Supports Incrementing or Fixed Addressing Mode
• Supports Programmable Independent Data Striding for Source and Destination
• Supports Programmable Independent Microblock Striding for Source and Destination
• Configurable Priority Group and Arbitration Policy
• Programmable Burst Length
• Configuration Interface Accessible through APB Interface
• XDMAC Architecture Includes Multiport FIFO
• Supports Multiple View Channel Descriptor
• Automatic Flush of Channel Trailing Bytes
• Automatic Coarse-Grain and Fine-Grain Clock Gating
• Hardware Acceleration of Memset Pattern
```

### p451-p452

```
35.5.4. XDMAC Transfer Software Operation
35.5.4.1. Single Block Transfer With Single Microblock
1. Read the XDMAC Global Channel Status Register (XDMAC_GS) to select a free channel.
2. Clear the pending Interrupt Status bit(s) by reading the selected XDMAC Channel x Interrupt
Status Register (XDMAC_CISx).
3. Write the XDMAC Channel x Source Address Register (XDMAC_CSAx) for channel x.
4. Write the XDMAC Channel x Destination Address Register (XDMAC_CDAx) for channel x.
5. Program field UBLEN in the XDMAC Channel x Microblock Control Register (XDMAC_CUBCx) with
the number of data.
6. Program the XDMAC Channel x Configuration Register (XDMAC_CCx):
a. Clear XDMAC_CCx.TYPE for a memory-to-memory transfer, otherwise set this bit.
b. Configure XDMAC_CCx.MBSIZE to the memory burst size used.
c. Configure XDMAC_CCx.SAM and DAM to Memory Addressing mode.
d. Configure XDMAC_CCx.DSYNC to select the peripheral transfer direction.
e. Configure XDMAC_CCx.CSIZE to configure the channel chunk size (only relevant for
peripheral synchronized transfer).

[[page 452]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 452
f. Configure XDMAC_CCx.DWIDTH to configure the transfer data width.
g. Configure XDMAC_CCx.SIF, XDMAC_CCx.DIF to configure the Host interface used to read data
and write data, respectively.
h. Configure XDMAC_CCx.PERID to select the active hardware request line (only relevant for a
peripheral synchronized transfer).
i. Set XDMAC_CCx.SWREQ to use a software request (only relevant for a peripheral
synchronized transfer).
7. Clear the following five registers:
– XDMAC Channel x Next Descriptor Control Register (XDMAC_CNDCx)
– XDMAC Channel x Block Control Register (XDMAC_CBCx)
– XDMAC Channel x Data Stride Memory Set Pattern Register (XDMAC_CDS_MSPx)
– XDMAC Channel x Source Microblock Stride Register (XDMAC_CSUSx)
– XDMAC Channel x Destination Microblock Stride Register (XDMAC_CDUSx)
This indicates that the linked list is disabled, there is only one block and striding is disabled.
8. Enable the Microblock interrupt by writing a ‘1’ to bit BIE in the XDMAC Channel x Interrupt
Enable Register (XDMAC_CIEx). Enable the Channel x Interrupt Enable bit by writing a ‘1’ to bit IEx
in the XDMAC Global Interrupt Enable Register (XDMAC_GIE).
9. Enable channel x by writing a ‘1’ to bit ENx in the XDMAC Global Channel Enable Register
(XDMAC_GE). XDMAC_GS.STx (XDMAC Channel x Status bit) is set by hardware.
10. Once completed, the DMA channel sets XDMAC_CISx.BIS (End of Block Interrupt Status bit) and
generates an interrupt. XDMAC_GS.STx is cleared by hardware. The software can either wait for
an interrupt or poll the channel status bit.
```

### p461-p462

```
0x60 XDMAC_CSA0
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x64 XDMAC_CDA0
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x68 XDMAC_CNDA0
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x6C XDMAC_CNDC0
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x70 XDMAC_CUBC0
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x74 XDMAC_CBC0
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x78 XDMAC_CC0
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

[[page 462]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 462
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x7C XDMAC_CDS_MSP0
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x80 XDMAC_CSUS0
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x84 XDMAC_CDUS0
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24
```

### p518-p519

```
35.9.28. XDMAC Channel n Configuration Register [n = 0..23]
Name:  XDMAC_CC
Offset:  0x78 + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
    PERID[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  WRIP RDIP INITD   DAM[1:0] SAM[1:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
    DIF SIF DWIDTH[1:0] CSIZE[2:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bits 30:24 – PERID[6:0] Channel x Peripheral Hardware Request Line Identifier
This field contains the peripheral hardware request line identifier. PERID refers to identifiers defined
in “DMA Controller Peripheral Connections”.
Bit 23 – WRIP Write in Progress (this bit is read-only)
0 (DONE): No active write transaction on the bus.
1 (IN_PROGRESS): A write transaction is in progress.
Bit 22 – RDIP Read in Progress (this bit is read-only)
0 (DONE): No active read transaction on the bus.
1 (IN_PROGRESS): A read transaction is in progress.
Bit 21 – INITD Channel Initialization Done (this bit is read-only)
0 (IN_PROGRESS): Channel initialization is in progress.
1 (TERMINATED): Channel initialization is completed.
Note: When set to 0, XDMAC_CUBC.UBLEN and XDMAC_CNDA.NDA field values are unreliable each
time a descriptor is being updated. See XDMAC Software Requirements.
Bits 19:18 – DAM[1:0] Channel x Destination Addressing Mode
Value Name Description
0 FIXED_AM The address remains unchanged.
1 INCREMENTED_AM The addressing mode is incremented (the increment size is set to the data size).
2 UBS_AM The microblock stride is added at the microblock boundary.
3 UBS_DS_AM The microblock stride is added at the microblock boundary; the data stride is added at the
data boundary.

[[page 519]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 519
Bits 17:16 – SAM[1:0] Channel x Source Addressing Mode
Value Name Description
0 FIXED_AM The address remains unchanged.
1 INCREMENTED_AM The addressing mode is incremented (the increment size is set to the data size).
2 UBS_AM The microblock stride is added at the microblock boundary.
3 UBS_DS_AM The microblock stride is added at the microblock boundary, the data stride is added at the
data boundary.
Bit 14 – DIF Channel x Destination Interface Identifier
0 (AHB_IF0): The data is written through system bus interface 0.
1 (AHB_IF1): The data is written though system bus interface 1.
Bit 13 – SIF Channel x Source Interface Identifier
0 (AHB_IF0): The data is read through system bus interface 0.
1 (AHB_IF1): The data is read through system bus interface 1.
Bits 12:11 – DWIDTH[1:0] Channel x Data Width
Value Name Description
0 BYTE The data size is set to 8 bits
1 HALFWORD The data size is set to 16 bits
2 WORD The data size is set to 32 bits
Bits 10:8 – CSIZE[2:0] Channel x Chunk Size
Value Name Description
0 CHK_1 1 data transferred
1 CHK_2 2 data transferred
2 CHK_4 4 data transferred
3 CHK_8 8 data transferred
4 CHK_16 16 data transferred
Bit 7 – MEMSET Channel x Fill Block of Memory
0 (NORMAL_MODE): Memset is not activated.
1 (HW_MODE): Sets the block of memory pointed by DA field to the specified value. This operation is
performed on 8-, 16- or 32-bit basis.
Bit 6 – SWREQ Channel x Software Request Trigger
0 (HWR_CONNECTED): Hardware request line is connected to the peripheral request line.
1 (SWR_CONNECTED): Software request is connected to the peripheral request line.
Bit 4 – DSYNC Channel x Synchronization
0 (PER2MEM): Peripheral-to-memory transfer.
1 (MEM2PER): Memory-to-peripheral transfer.
Bits 2:1 – MBSIZE[1:0] Channel x Memory Burst Size
Value Name Description
0 SINGLE The memory burst size is set to one.
1 FOUR The memory burst size is set to four.
2 EIGHT The memory burst size is set to eight.
3 SIXTEEN The memory burst size is set to sixteen.
Bit 0 – TYPE Channel x Transfer Type
0 (MEM_TRAN): Self-triggered mode (memory-to-memory transfer).
1 (PER_TRAN): Synchronized mode (peripheral-to-memory or memory-to-peripheral transfer).
```

### p520-p522

```
35.9.29. XDMAC Channel n Data Stride Memory Set Pattern Register [n = 0..23]
Name:  XDMAC_CDS_MSP
Offset:  0x7C + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  DDS_MSP[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  DDS_MSP[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  SDS_MSP[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  SDS_MSP[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 31:16 – DDS_MSP[15:0] Channel x Destination Data Stride or Memory Set Pattern
When XDMAC_CCx.MEMSET = 0, this field indicates the destination data stride.
When XDMAC_CCx.MEMSET = 1, this field indicates the memory set pattern.
Bits 15:0 – SDS_MSP[15:0] Channel x Source Data stride or Memory Set Pattern
When XDMAC_CCx.MEMSET = 0, this field indicates the source data stride.
When XDMAC_CCx.MEMSET = 1, this field indicates the memory set pattern.

[[page 521]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 521
35.9.30. XDMAC Channel n Source Microblock Stride Register [n = 0..23]
Name:  XDMAC_CSUS
Offset:  0x80 + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  SUBS[23:16]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  SUBS[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  SUBS[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 23:0 – SUBS[23:0] Channel x Source Microblock Stride
Two’s complement microblock stride for channel x.

[[page 522]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 522
35.9.31. XDMAC Channel n Destination Microblock Stride Register [n = 0..23]
Name:  XDMAC_CDUS
Offset:  0x84 + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  DUBS[23:16]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  DUBS[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  DUBS[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 23:0 – DUBS[23:0] Channel x Destination Microblock Stride
Two’s complement microblock stride for channel x.
```

### p51

```
Internal SRAM
DTCM
0x20000000
SRAM
0x20400000
Reserved
0x20C00000
0x3FFFFFFF
Peripherals
HSMCI
18
0x40000000
SSC
22
0x40004000
SPI0
21
0x40008000
TC0_CH0
0x4000C000
23
TC0_CH1
+0x40
24
TC0_CH2
+0x80
25
TC1_CH0
0x40010000
26
TC1_CH1
+0x40
27
TC1_CH2
+0x80
28
TC2_CH0
0x40014000
47
TC2_CH1
+0x40
48
TC2_CH2
+0x80
49
TWIHS0
19
0x40018000
TWIHS1
20
0x4001C000
PWM0
31
0x40020000
USART0
13
0x40024000
USART1
14
0x40028000
USART2
15
0x4002C000
MCAN0
0x40030000
MCAN1
0x40034000
USBHS
34
0x40038000
```

## Cite or Flag

Every register, offset, bit field, address, bit position, and value in the recipe above is either cited to a datasheet/errata page locator or flagged as an explicit ASSUMPTION. Keep those citations in your code comments. Any value not supplied by a cited claim, the delivered evidence spans, or the task is flagged above -- do not silently choose one.
