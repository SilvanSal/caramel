# PageIndex SAMPLE context (T8)

SAMPLE ONLY - not frozen, not counted, and not a subject-run artifact.

Query mode: PageIndex-compatible tree/page retrieval over extracted text
PageIndex pin: https://github.com/VectifyAI/PageIndex @ f413c66fee0bfbb7291c389333f9cc1adac68d57
Source boundary: exactly demo/mcu_errata/extracted/*.txt
Response framing: fact-retrieval; report only what the sources state; say 'not in sources' rather than guess

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) revision A/B XDMAC controller, report the documented facts needed to configure XDMAC channel 0 to move a fixed-length 8-bit (byte) stream from a SRAM source into a single fixed 8-bit peripheral destination register so that every byte reaches the destination. Specifically state, only if the sources contain them: (1) the XDMAC peripheral base address; (2) the channel-0 register names, byte offsets, and relevant bit fields for source address, destination address, microblock/block length, and the channel configuration register (data width, source/destination addressing mode fixed vs incrementing, and transfer type); (3) any revision-A/B erratum affecting fixed-address or byte-width transfers and its prescribed workaround (for example a microblock/data-striding workaround). Report ONLY what the SAME70 datasheet and errata sources state. For any base address, channel offset, bit field, or workaround detail not present in the retrieved sources, write 'not in sources' for that item rather than guessing. Do not invent register offsets or bit positions.

## PageIndex SAMPLE Answer

**Structured fact list for XDMAC channel 0 configuration (SAME70 rev A/B)**

---

### (1) XDMAC peripheral base address  
**not in sources** – the retrieved excerpts do not provide the base address of the XDMAC peripheral.

---

### (2) Channel‑0 register names, byte offsets, and relevant bit fields  

| Register name | Byte offset (channel 0) | Relevant bit fields | Source citation |
|---------------|------------------------|---------------------|----------------|
| **XDMAC_CSA0** (Channel 0 Source Address) | **not in sources** | **not in sources** (no bit‑field decomposition given) | [datasheet p451] step 3: “Write the XDMAC Channel x Source Address Register (XDMAC_CSAx) for channel x.” |
| **XDMAC_CDA0** (Channel 0 Destination Address) | **not in sources** | **not in sources** | [datasheet p451] step 4: “Write the XDMAC Channel x Destination Address Register (XDMAC_CDAx) for channel x.” |
| **XDMAC_CUBC0** (Channel 0 Microblock Control) | **not in sources** | **UBLEN** – number of data; bit‑field position **not in sources** | [datasheet p451] step 5: “Program field UBLEN in the XDMAC Channel x Microblock Control Register (XDMAC_CUBCx) with the number of data.” |
| **XDMAC_CBC0** (Channel 0 Block Control) | **not in sources** | **BLEN** – number of microblocks; bit‑field position **not in sources** | [datasheet p452] step 7: “Program XDMAC_CBCx.BLEN with the number of microblocks of data.” |
| **XDMAC_CC0** (Channel 0 Configuration) | **0x78** (since offset = 0x78 + n×0x40, n=0) | See bit‑field table below | [datasheet p518] |

**XDMAC_CC0 bit fields** (from [datasheet p518–519]):

| Bit(s) | Field | Description | Relevant values for the given scenario |
|--------|-------|-------------|----------------------------------------|
| 30:24 | PERID[6:0] | Peripheral hardware request line identifier | Must be set to the ID of the peripheral whose register is the destination (e.g., from Table 35-1 [datasheet p448–449]) |
| 19:18 | DAM[1:0] | Destination addressing mode | `0` = FIXED_AM (address unchanged) – for a fixed peripheral register |
| 17:16 | SAM[1:0] | Source addressing mode | `1` = INCREMENTED_AM – to step through SRAM |
| 12:11 | DWIDTH[1:0] | Data width | `0` = BYTE (8‑bit) |
| 10:8 | CSIZE[2:0] | Chunk size | Set according to peripheral / performance; e.g., `0` = 1 data per chunk |
| 6 | SWREQ | Software request trigger | `0` = hardware request line connected, `1` = software request connected (depending on synchronization method) |
| 4 | DSYNC | Synchronization direction | `1` = MEM2PER (memory‑to‑peripheral) |
| 2:1 | MBSIZE[1:0] | Memory burst size | Set as needed; e.g., `0` = SINGLE |
| 0 | TYPE | Transfer type | `1` = PER_TRAN (peripheral synchronized transfer) |

**Additional notes from the sources**:
- The XDMAC supports 8‑bit (byte) transfers and fixed addressing mode (see [datasheet p447] “Supports Incrementing or Fixed Addressing Mode” and [datasheet p519] “FIXED_AM”).
- To set up a single‑microblock single‑block transfer, the five registers `XDMAC_CNDCx`, `XDMAC_CBCx`, `XDMAC_CDS_MSPx`, `XDMAC_CSUSx`, and `XDMAC_CDUSx` must be cleared ([datasheet p452] step 7).

---

### (3) Revision‑A/B erratum affecting fixed‑address or byte‑width transfers  

**Erratum 6.2 – Byte and Half‑Word Accesses** ([errata p14])  

- **Affected silicon revisions**: A, B  
- **Issue**: “If XDMAC is used to transfer 8‑bit or 16‑bit data in Fixed Source Address mode or Fixed Destination Address mode, source and destination addresses are incremented by 8‑bit or 16‑bit.”  
- **Workaround**: “The user can resolve this issue by setting the source and destination addressing mode to use microblock and data striding with microblock stride set to 0 and data stride set to -1.”  
  This workaround must be applied to **both** SAM and DAM fields: use `UBS_DS_AM` (value `3`) for both, and configure `XDMAC_CDS_MSPx.DDS_MSP` and `SDS_MSP` to `-1` (0xFFFF) and `XDMAC_CSUSx`/`XDMAC_CDUSx` to 0.  

**Other relevant erratum** (not directly about fixed‑address/byte‑width but about transfer type):  
- **Erratum 6.3 – Request Overflow Error** ([errata p14]) – If a memory‑to‑memory transfer is performed and the PERID line toggles, the ROIS bit is set incorrectly. Workaround: configure PERID to an unused peripheral ID. This may apply if the requested transfer is peripheral‑synchronized (TYPE=1) and the PERID must be set; use an unused PERID if software‑triggered or to avoid spurious overflows.  

---

**No other base address, pin/mux assignments, or errata details are present in the retrieved sources.**

## Retrieval Trace

- datasheet p446 score=1.73
- datasheet p447 score=173.37
- datasheet p448 score=1.73
- datasheet p449 score=1.55
- datasheet p450 score=155.25
- datasheet p451 score=167.18
- datasheet p452 score=145.32
- datasheet p453 score=147.42
- datasheet p454 score=153.50
- datasheet p455 score=138.19
- datasheet p456 score=1.38
- datasheet p518 score=1.27
- datasheet p519 score=126.84
- datasheet p520 score=1.27
- datasheet p576 score=1.19
- datasheet p577 score=118.71
- datasheet p578 score=1.19
- datasheet p584 score=1.21
- datasheet p585 score=120.80
- datasheet p586 score=1.21
- datasheet p772 score=1.22
- datasheet p773 score=121.54
- datasheet p774 score=1.22
- datasheet p939 score=1.26
- datasheet p940 score=126.33
- datasheet p941 score=1.26
- datasheet p1842 score=1.16
- datasheet p1843 score=116.31
- datasheet p1844 score=1.16
- errata p6 score=1.35
- errata p7 score=135.40
- errata p8 score=1.35
- errata p13 score=2.14
- errata p14 score=214.14
- errata p15 score=2.14

## Retrieved Page Excerpts

----- datasheet p446 (score=1.73) -----
[[page 446]]
 SAM E70/S70/V70/V71
Static Memory Controller (SMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 446
34.16.1.9. SMC Write Protection Status Register
Name:  SMC_WPSR
Offset:  0xE8
Reset:  0x00000000
Property:  Read-only
Note: When the write protection feature is enabled and a write attempt into a protected register is
performed, the Write Protection Violation Source (WPVSRC) bit field in the SMC_WPSR register does
not report the right violation source. As a consequence the value in the WPVSRC bit field is incorrect.
This issue does not affect the write protection feature itself which is fully functional.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  WPVSRC[15:8]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  WPVSRC[7:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
                WPVS  
Access  R  
Reset  0  
Bits 23:8 – WPVSRC[15:0] Write Protection Violation Source
When WPVS = 1, WPVSRC indicates the register address offset at which a write access has been
attempted.
Bit 0 – WPVS Write Protection Violation Status
Value Description
0 No write protection violation has occurred since the last read of the SMC_WPSR register.
1 A write protection violation has occurred since the last read of the SMC_WPSR register. If this violation is an
unauthorized attempt to write a protected register, the associated violation is reported into the WPVSRC field.

----- datasheet p447 (score=173.37) -----
[[page 447]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 447
35. DMA Controller (XDMAC)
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

----- datasheet p448 (score=1.73) -----
[[page 448]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 448
35.3. Block Diagram
Figure 35-1. DMA Controller (XDMAC) Block Diagram
Status 
Registers
Configuration 
Registers
APB Interface
DMA
Interrupt
Dual Host AHB Interface
Request
Arbiter
Hardware
Request
InterfaceControl and Data
Steering
Request
Pool
DMA
Read/Write
Datapath
AMBA AHB Layer
APB
Interface
DMA
Interrupt
Peripheral
Hardware
Requests
DMA
ChannelData
FIFO
Destination
FSM
Source
FSM
DMA System
Controller
AMBA AHB Layer
35.4. DMA Controller Peripheral Connections
Table 35-1. Peripheral Hardware Requests
Peripheral Name Transfer Type HW Interface Number (XDMAC_CC.PERID)
HSMCI Transmit/Receive 0
SPI0 Transmit 1
SPI0 Receive 2
SPI1 Transmit 3
SPI1 Receive 4
QSPI Transmit 5
QSPI Receive 6
USART0 Transmit 7
USART0 Receive 8
USART1 Transmit 9
USART1 Receive 10
USART2 Transmit 11
USART2 Receive 12
PWM0 Transmit 13
TWIHS0 Transmit 14
TWIHS0 Receive 15
TWIHS1 Transmit 16
TWIHS1 Receive 17
TWIHS2 Transmit 18

----- datasheet p449 (score=1.55) -----
[[page 449]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 449
Table 35-1. Peripheral Hardware Requests (continued)
Peripheral Name Transfer Type HW Interface Number (XDMAC_CC.PERID)
TWIHS2 Receive 19
UART0 Transmit 20
UART0 Receive 21
UART1 Transmit 22
UART1 Receive 23
UART2 Transmit 24
UART2 Receive 25
UART3 Transmit 26
UART3 Receive 27
UART4 Transmit 28
UART4 Receive 29
DACC Transmit 30
SSC Transmit 32
SSC Receive 33
PIOA Receive 34
AFEC0 Receive 35
AFEC1 Receive 36
AES Transmit 37
AES Receive 38
PWM1 Transmit 39
TC0.Ch0 Receive 40
TC1.Ch0 Receive 41
TC2.Ch0 Receive 42
TC3.Ch0 Receive 43
I2SC0 Transmit Left 44
I2SC0 Receive Left 45
I2SC1 Transmit Left 46
I2SC1 Receive Left 47
I2SC0 Transmit Right 48
I2SC0 Receive Right 49
I2SC1 Transmit Right 50
I2SC1 Receive Right 51
35.5. Functional Description
35.5.1. Basic Definitions
Source Peripheral: Client device, memory mapped on the interconnection network, from where the
XDMAC reads data. The source peripheral teams up with a destination peripheral to form a channel.
A data read operation is scheduled when the peripheral transfer request is asserted.
Destination Peripheral: Client device, memory mapped on the interconnection network, to which
the XDMAC writes. A write data operation is scheduled when the peripheral transfer request is
asserted.
Channel: The data movement between source and destination creates a logical channel.
Transfer Type: The transfer is hardware-synchronized when it is paced by the peripheral hardware
request, otherwise the transfer is self-triggered (memory to memory transfer).

----- datasheet p450 (score=155.25) -----
[[page 450]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 450
35.5.2. Transfer Hierarchy Diagram
XDMAC Host Transfer: The Host Transfer is composed of a linked list of blocks. The channel
address, control and configuration registers can be modified at the inter block boundary. The
descriptor structure modifies the channel registers conditionally. Interrupts can be generated on a
per block basis or when the end of linked list event occurs.
XDMAC Block: An XDMAC block is composed of a programmable number of microblocks. The
channel configuration registers remain unchanged at the inter microblock boundary. The source
and destination addresses are conditionally updated with a programmable signed number.
XDMAC Microblock: The microblock is composed of a programmable number of data. The channel
configuration registers remain unchanged at the data boundary. The data address may be fixed (a
FIFO location, a peripheral transmit or receive register), incrementing (a memory-mapped area) by a
programmable signed number.
XDMAC Burst and Incomplete Burst: In order to improve the overall performance when accessing
dynamic external memory, burst access is mandatory. Each data of the microblock is considered
as a part of a memory burst. The programmable burst value indicates the largest memory burst
allowed on a per channel basis. When the microblock length is not an integral multiple of the burst
size, an incomplete burst is performed to read or write the last trailing bytes.
XDMAC Chunk and Incomplete Chunk: When a peripheral synchronized transfer is activated, the
microblock splits into a number of data chunks. The chunk size is programmable. The larger the
chunk is, the better the performance is. When the transfer size is not a multiple of the chunk size,
the last chunk may be incomplete.
Figure 35-2. XDMAC Memory Transfer Hierarchy
Host Transfer
BLK0 BLK1 BLK(N-1)
μBLK0 μBLK1 μBLK(M-1)
MB0 MB(p-1) iMB Memory Burst Level
Micro Block Level
Block Level

----- datasheet p451 (score=167.18) -----
[[page 451]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 451
Figure 35-3. XDAMC Peripheral Transfer Hierarchy
Host Transfer
BLK0 BLK1 BLK(N-1)
μBLK0 μBLK1 μBLK(M-1)
CHK0 CHK(p-1) iCHK Chunk Level
Micro Block Level
Block Level
35.5.3. Peripheral Synchronized Transfer
A peripheral hardware request interface is used to control the pace of the chunk transfer. When a
peripheral is ready to transmit or receive a chunk of data, it asserts its request line and the DMA
Controller transfers a data to or from the memory to the peripheral.
35.5.3.1. Software Triggered Synchronized Transfer
The Peripheral hardware request can be software controlled using the SWREQ field of the XDMAC
Global Channel Software Request Register (XDMAC_GSWR). The peripheral synchronized transfer
is paced using a processor write access in the XDMAC_GSWR. Each bit of that register triggers
a transfer request. The XDMAC Global Channel Software Request Status Register (XDMAC_GSWS)
indicates the status of the request; when set, the request is still pending.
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

----- datasheet p452 (score=145.32) -----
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
35.5.4.2. Single Block Transfer With Multiple Microblock
1. Read the XDMAC_GS register to choose a free channel.
2. Clear the pending Interrupt Status bit by reading the chosen XDMAC_CISx register.
3. Write the XDMAC_CSAx register for channel x.
4. Write the XDMAC_CDAx register for channel x.
5. Program XDMAC_CUBCx.UBLEN with the number of data.
6. Program XDMAC_CCx register (see “Single Block Transfer With Single Microblock”).
7. Program XDMAC_CBCx.BLEN with the number of microblocks of data.
8.
[...trimmed for sample render...]

----- datasheet p453 (score=147.42) -----
[[page 453]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 453
3. Build a linked list of transfer descriptors in memory. The descriptor view is programmable on a
per descriptor basis. The linked list items structure must be word aligned. MBR_UBC.NDE must
be configured to 0 in the last descriptor to terminate the list.
4. Configure field NDA in the XDMAC Channel x Next Descriptor Address Register (XDMAC_CNDAx)
with the first descriptor address and bit XDMAC_CNDAx.NDAIF with the Host interface identifier.
5. Configure the XDMAC_CNDCx register:
a. Set XDMAC_CNDCx.NDE to enable the descriptor fetch.
b. Set XDMAC_CNDCx.NDSUP to update the source address at the descriptor fetch time,
otherwise clear this bit.
c. Set XDMAC_CNDCx.NDDUP to update the destination address at the descriptor fetch time,
otherwise clear this bit.
d. Configure XDMAC_CNDCx.NDVIEW to define the length of the first descriptor.
6. Enable the End of Linked List interrupt by writing a ‘1’ to XDMAC_CIEx.LIE.
7. Enable channel x by writing a ‘1’ to XDMAC_GE.ENx. XDMAC_GS.STx is set by hardware.
8. Once completed, the DMA channel sets XDMAC_CISx.BIS (End of Block Interrupt Status bit) and
generates an interrupt. XDMAC_GS.STx is cleared by hardware. The software can either wait for
an interrupt or poll the channel status bit.
35.5.4.4. Disabling A Channel Before Transfer Completion
Under normal operation, the software enables a channel by writing a ‘1’ to XDMAC_GE.ENx, then
the hardware disables a channel on transfer completion by clearing bit XDMAC_GS.STx. To disable a
channel, write a ‘1’ to bit XDMAC_GD.DIx and poll the XDMAC_GS register.
35.6. Linked List Descriptor Operation
35.6.1. Linked List Descriptor View
Table 35-2. Channel Next Descriptor View 0–3 Structures
Channel Next Descriptor Offset Structure member Name
View 0 Structure DSCR_ADDR+0x00 Next Descriptor Address Member MBR_NDA
DSCR_ADDR+0x04 Microblock Control Member MBR_UBC
DSCR_ADDR+0x08 Transfer Address Member MBR_TA
View 1 Structure DSCR_ADDR+0x00 Next Descriptor Address Member MBR_NDA
DSCR_ADDR+0x04 Microblock Control Member MBR_UBC
DSCR_ADDR+0x08
[...trimmed for sample render...]

----- datasheet p454 (score=153.50) -----
[[page 454]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 454
Table 35-2. Channel Next Descriptor View 0–3 Structures (continued)
Channel Next Descriptor Offset Structure member Name
View 3 Structure DSCR_ADDR+0x00 Next Descriptor Address Member MBR_NDA
DSCR_ADDR+0x04 Microblock Control Member MBR_UBC
DSCR_ADDR+0x08 Source Address Member MBR_SA
DSCR_ADDR+0x0C Destination Address Member MBR_DA
DSCR_ADDR+0x10 Configuration Member MBR_CFG
DSCR_ADDR+0x14 Block Control Member MBR_BC
DSCR_ADDR+0x18 Data Stride Member MBR_DS
DSCR_ADDR+0x1C Source Microblock Stride Member MBR_SUS
DSCR_ADDR+0x20 Destination Microblock Stride Member MBR_DUS
35.6.2. Descriptor Structure Members Description
35.6.2.1. View 0 Descriptor
Next Descriptor Address Member (MBR_NDA)
Microblock Control Member (MBR_UBC)
Transfer Address Member (MBR_TA)
View0 is the simplest descriptor having just three members.
Next Descriptor Address Member (MBR_NDA):
MBR_NDA is similar to XDMAC Channel Next Descriptor register (XDMAC_CNDAx). The
XDMAC_CNDAx register is initialized to the address of the first descriptor of the linked list, whereas
Next Descriptor Address Member (MBR_NDA) is initialized to the address of the subsequent
descriptor to be fetched from the linked list. If there are no further descriptors present in the
linked list, then MBR_NDA should be initialized with 0. When a descriptor is fetched, XDMAC_CNDAx
register is updated with MBR_NDA value for the execution of the next descriptor (Block).
TransferAddress Member (MBR_TA):
Transfer Address Member (MBR_TA) should be written with the destination address during Memory-
to-Memory and Peripheral-to-Memory transfers. When the descriptor is fetched, the Channel
Destination Address register (XDMAC_CDAx) is updated with the valued stored in Transfer Address
member (MBR_TA) based on the previous descriptor’s MBR_UBC.NDEN value.
Transfer Address Member (MBR_TA) should be written with the source address during Memory-
to-Peripheral transfer. When the descriptor is fetched, the Channel Source Address register
(XDMAC_CSAx) is updated with the values stored in Transfer A
[...trimmed for sample render...]

----- datasheet p455 (score=138.19) -----
[[page 455]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 455
Source Address Member (MBR_SA):
It contains the source address value of the corresponding descriptor (BLOCK). The value of
MBR_SA is copied to the Channel Source Address register (XDMAC_CSAx) based on the previous
MBR_UBC.NSEN settings. Therefore, the source address can be changed between different
descriptors (BLOCKS).
Note: For the first descriptor of the linked list, the XDMAC_CNDCx.NDSUP value should be directly
initialized. This value decides whether to update Channel Source Address register (XDMAC_CSAx)
with MBR_SA or not.
Destination Address Member (MBR_DA):
It contains the destination address value of the corresponding descriptor (BLOCK). The value
of MBR_DA is copied to the Channel Destination Address register (XDMAC_CDAx) based on the
previous MBR_UBC. NDEN settings. Therefore, the destination address can be changed between
different descriptors (BLOCKS).
Note: For the first descriptor of the linked list, the XDMAC_CNDCx.NDDUP value should be
directly initialized. This value decides whether to update Channel Destination Address register
(XDMAC_CDAx) with MBR_DA or not.
35.6.2.3. View 2 Descriptor
Next Descriptor Address Member (MBR_NDA)
Microblock Control Member (MBR_UBC)
Source Address Member (MBR_SA)
Destination Address Member (MBR_DA)
Configuration Member (MBR_CFG)
View2 descriptor has Configuration Member (MBR_CFG) in addition to View 1 descriptor.
ConfigurationMember (MBR_CFG):
MBR_CFGis similar to the XDMAC_CCx register. During the descriptor fetch, the value of MBR_CFG is
copied to the XDMAC_CCx register.
35.6.2.4. View 3 Descriptor
Next Descriptor Address Member (MBR_NDA)
Microblock Control Member (MBR_UBC)
Source Address Member (MBR_SA)
Destination Address Member (MBR_DA)
Configuration Member (MBR_CFG)
Block Control Member (MBR_BC)
Data Stride Member (MBR_DS)
Source Microblock Stride Member (MBR_SUS)
Destination Microblock Stride Member (MBR_DUS)
View3 descriptor has four extra members in addition to View 2 descriptor.
Block Control Member (MBR_BC):
MBR_BC is similar to the Channel Block Control
[...trimmed for sample render...]

----- datasheet p456 (score=1.38) -----
[[page 456]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 456
Source Microblock Stride Member (MBR_SUS):
MBR_SUS is similar to the Channel Source Microblock Stride Register (XDMAC_CSUSx). During the
descriptor fetch, the value of MBR_SUS is copied to the XDMAC_CSUSx register.
Destination Microblock Stride Member (MBR_DUS):
MBR_DUS is similar to the Channel Destination Microblock Stride Register (XDMAC_CDUSx). During
the descriptor fetch, the value of MBR_DUS is copied to the XDMAC_CDUSx register.

----- datasheet p518 (score=1.27) -----
[[page 518]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 518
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

----- datasheet p519 (score=126.84) -----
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
0 (MEM_TRAN): Self-trig
[...trimmed for sample render...]

----- datasheet p520 (score=1.27) -----
[[page 520]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 520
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

----- datasheet p576 (score=1.19) -----
[[page 576]]
 SAM E70/S70/V70/V71
GMAC - Ethernet MAC
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 576
Table 37-3. Transmit Buffer Descriptor Entry (continued)
Bit Function
16 No CRC to be appended by MAC. When set, this implies that the data in the buffers already contains a valid CRC,
hence no CRC or padding is to be appended to the current frame by the MAC.
This control bit must be set for the first buffer in a frame and will be ignored for the subsequent buffers of a frame.
Note that this bit must be clear when using the transmit IP/TCP/UDP checksum generation offload, otherwise
checksum generation and substitution will not occur.
15 Last buffer, when set this bit will indicate the last buffer in the current frame has been reached.
14 Reserved
13:0 Length of buffer
To transmit frames, the buffer descriptors must be initialized by writing an appropriate Byte address
to bits [31:0] of the first word of each descriptor list entry.
The second word of the transmit buffer descriptor is initialized with control information that
indicates the length of the frame, whether or not the MAC is to append CRC and whether the buffer
is the last buffer in the frame.
After transmission the status bits are written back to the second word of the first buffer along with
the used bit. Bit 31 is the used bit which must be zero when the control word is read if transmission
is to take place. It is written to '1' once the frame has been transmitted. Bits[29:20] indicate various
transmit error conditions. Bit 30 is the wrap bit which can be set for any buffer within a frame. If no
wrap bit is encountered the queue pointer continues to increment.
The Transmit Buffer Queue Base Address register can only be updated while transmission is
disabled or halted; otherwise any attempted write will be ignored. When transmission is halted the
transmit buffer queue pointer will maintain its value. Therefore when transmission is restarted the
next descriptor read from the queue will be from immediately after the last successfully transmitted
frame. As long as transmit is disabled by writing a '0' to the Transmit Enable bit in the Network
Control register
[...trimmed for sample render...]

----- datasheet p577 (score=118.71) -----
[[page 577]]
 SAM E70/S70/V70/V71
GMAC - Ethernet MAC
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 577
transmit packet buffer memory, so the retry attempt will be replayed directly from the packet buffer
memory rather than having to re-fetch through the AHB.
If a used bit is read midway through transmission of a multi-buffer frame, this is treated as a
transmit error. Transmission stops, GTXER is asserted and the FCS will be bad.
If transmission stops due to a transmit error or a used bit being read, transmission restarts from the
first buffer descriptor of the frame being transmitted when the transmit start bit is rewritten.
37.6.3.5. DMA Bursting on the AHB
The DMA will always use SINGLE, or INCR type AHB accesses for buffer management operations.
When performing data transfers, the AHB burst length is selected by the Fixed Burst Length for DMA
Data Operations bit field in the DMA Configuration register (GMAC_DCFGR.FBLDO) so that either
SINGLE or fixed length incrementing bursts (INCR4, INCR8 or INCR16) are used where possible:
When there is enough space and enough data to be transferred, the programmed fixed length
bursts will be used. If there is not enough data or space available, for example when at the
beginning or the end of a buffer, SINGLE type accesses are used. Also SINGLE type accesses are
used at 1024 Byte boundaries, so that the 1 KByte boundaries are not burst over as per AHB
requirements.
The DMA will not terminate a fixed length burst early, unless an error condition occurs on the AHB
or if receive or transmit are disabled in the Network Control register (GMAC_NCR).
37.6.3.6. DMA Packet Buffer
The DMA uses packet buffers for both transmit and receive paths. This mode allows multiple
packets to be buffered in both transmit and receive directions. This allows the DMA to withstand far
greater access latencies on the AHB and make more efficient use of the AHB bandwidth. There are
two modes of operation—Full Store and Forward and Partial Store and Forward.
As described above, the DMA can be programmed into a low latency mode, known as Partial Store
and Forward. For further details of this mode, see the rel
[...trimmed for sample render...]

----- datasheet p578 (score=1.19) -----
[[page 578]]
 SAM E70/S70/V70/V71
GMAC - Ethernet MAC
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 578
Figure 37-2. Data Paths with Packet Buffers Included
MAC Transmitter
TX Packet
Buffer
RX Packet
Buffer
MAC Receiver
RX DMA
TX DMA
RX Packet
Buffer
DPSRAM
TX Packet
Buffer
DPSRAM
Frame Filtering
AHBAHB
DMA
Status
and
Statistic
Registers
Register
Interface
Control
Interface
Ethernet MAC
RX GMII
TX GMII
MDIO
APB
37.6.3.7. Transmit Packet Buffer
The transmitter packet buffer will continue attempting to fetch frame data from the AHB system
memory until the packet buffer itself is full, at which point it will attempt to maintain its full level.
To accommodate the status and statistics associated with each frame, three words per packet (or
two if the GMAC is configured in 64-bit data path mode) are reserved at the end of the packet
data. If the packet is bad and requires to be dropped, the status and statistics are the only
information held on that packet. Storing the status in the DPRAM is required in order to decouple
the DMA interface of the buffer from the MAC interface, to update the MAC status/statistics and to
generate interrupts in the order in which the packets that they represent were fetched from the
AHB memory.
If any errors occur on the AHB while reading the transmit frame, the fetching of packet data from
AHB memory is halted. The MAC transmitter will continue to fetch packet data, thereby emptying
the packet buffer and allowing any good (non-erroneous) frames to be transmitted successfully.
Once these have been fully transmitted, the status/statistics for the erroneous frame will be
updated and software will be informed via an interrupt that an AHB error occurred. This way, the
error is reported in the correct packet order.
The transmit packet buffer will only attempt to read more frame data from the AHB when space is
available in the packet buffer memory. If space is not available it must wait until the a packet fetched
by the MAC completes transmission and is subsequently removed from the packet buffer memory.
Note: If full store and forward mode is active and if a single frame is fetched that is too large f
[...trimmed for sample render...]

----- datasheet p584 (score=1.21) -----
[[page 584]]
 SAM E70/S70/V70/V71
GMAC - Ethernet MAC
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 584
For IP, TCP or UDP checksum offload to be useful, the operating system containing the protocol
stack must be aware that this offload is available so that it can make use of the fact that the
hardware can either generate or verify the checksum.
37.6.6.1. Receiver Checksum Offload
When receive checksum offloading is enabled in the GMAC Network Configuration Register
(NCFGR.RXCOEN), the IPv4 header checksum is checked as per RFC 791, where the packet meets
the following criteria:
• If present, the VLAN header must be four octets long and the CFI bit must not be set.
• Encapsulation must be RFC 894 Ethernet Type Encoding or RFC 1042 SNAP Encoding.
• IPv4 packet
• IP header is of a valid length
The GMAC also checks the TCP checksum as per RFC 793, or the UDP checksum as per RFC 768, if
the following criteria are met:
• IPv4 or IPv6 packet
• Good IP header checksum (if IPv4)
• No IP fragmentation
• TCP or UDP packet
When an IP, TCP or UDP frame is received, the receive buffer descriptor gives an indication if
the GMAC was able to verify the checksums. There is also an indication if the frame had SNAP
encapsulation. These indication bits will replace the type ID match indication bits when the receive
checksum offload is enabled. For details of these indication bits refer to “Receive Buffer Descriptor
Entry”.
If any of the checksums are verified as incorrect by the GMAC, the packet is discarded and the
appropriate statistics counter incremented.
37.6.6.2. Transmitter Checksum Offload
The transmitter checksum offload is only available if the full store and forward mode is enabled.
This is because the complete frame to be transmitted must be read into the packet buffer memory
before the checksum can be calculated and written back into the headers at the beginning of the
frame.
Transmitter checksum offload is enabled by setting bit [11] in the DMA Configuration register.
When enabled, it will monitor the frame as it is written into the transmitter packet buffer memory
to automatically detect the protocol of the frame. Protocol s
[...trimmed for sample render...]

----- datasheet p585 (score=120.80) -----
[[page 585]]
 SAM E70/S70/V70/V71
GMAC - Ethernet MAC
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 585
37.6.7. MAC Filtering Block
The filter block determines which frames should be written to the FIFO interface and on to the DMA.
Whether a frame is passed depends on what is enabled in the Network Configuration register, the
state of the external matching pins, the contents of the specific address, type and Hash registers
and the frame's destination address and type field.
If bit 25 of the Network Configuration register is not set, a frame will not be copied to memory if the
GMAC is transmitting in half duplex mode at the time a destination address is received.
Ethernet frames are transmitted a byte at a time, least significant bit first. The first six bytes (48
bits) of an Ethernet frame make up the destination address. The first bit of the destination address,
which is the LSB of the first byte of the frame, is the group or individual bit. This is one for multicast
addresses and zero for unicast. The all ones address is the broadcast address and a special case of
multicast.
The GMAC supports recognition of four specific addresses. Each specific address requires two
registers, Specific Address register Bottom and Specific Address register Top. Specific Address
register Bottom stores the first four bytes of the destination address and Specific Address register
Top contains the last two bytes. The addresses stored can be specific, group, local or universal.
The destination address of received frames is compared against the data stored in the Specific
Address registers once they have been activated. The addresses are deactivated at reset or when
their corresponding Specific Address register Bottom is written. They are activated when Specific
Address register Top is written. If a receive frame address matches an active address, the frame is
written to the FIFO interface and on to DMA memory.
Frames may be filtered using the type ID field for matching. Four type ID registers exist in the
register address space and each can be enabled for matching by writing a one to the MSB (bit 31) of
the respective register. When a frame
[...trimmed for sample render...]

----- datasheet p586 (score=1.21) -----
[[page 586]]
 SAM E70/S70/V70/V71
GMAC - Ethernet MAC
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 586
Type ID (MSB) 43
Type ID (LSB) 21
Note: Contains the address of the transmitting device.
The previous sequence shows the beginning of an Ethernet frame. Byte order of transmission is
from top to bottom, as shown. For a successful match to specific address 1, the following address
matching registers must be set up:
Specific Address 1 Bottom register (GMAC_SAB1) (Address 0x088) 0x87654321
Specific Address 1 Top register (GMAC_SAT1) (Address 0x08C) 0x0000CBA9
For a successful match to the type ID, the following Type ID Match 1 register must be set up:
Type ID Match 1 register (GMAC_TIDM1) (Address 0x0A8) 0x80004321
37.6.8. Broadcast Address
Frames with the broadcast address of 0xFFFFFFFFFFFF are stored to memory only if the 'no
broadcast' bit in the Network Configuration register is set to zero.
37.6.9. Hash Addressing
The hash address register is 64 bits long and takes up two locations in the memory map. The least
significant bits are stored in Hash Register Bottom and the most significant bits in Hash Register
Top.
The unicast hash enable and the multicast hash enable bits in the Network Configuration register
enable the reception of hash matched frames. The destination address is reduced to a 6-bit index
into the 64-bit Hash register using the following hash function: The hash function is an XOR of every
sixth bit of the destination address.
hash_index[05] = da[05] ^ da[11] ^ da[17] ^ da[23] ^ da[29] ^ da[35] ^ da[41] ^ da[47]
hash_index[04] = da[04] ^ da[10] ^ da[16] ^ da[22] ^ da[28] ^ da[34] ^ da[40] ^ da[46]
hash_index[03] = da[03] ^ da[09] ^ da[15] ^ da[21] ^ da[27] ^ da[33] ^ da[39] ^ da[45]
hash_index[02] = da[02] ^ da[08] ^ da[14] ^ da[20] ^ da[26] ^ da[32] ^ da[38] ^ da[44]
hash_index[01] = da[01] ^ da[07] ^ da[13] ^ da[19] ^ da[25] ^ da[31] ^ da[37] ^ da[43]
hash_index[00] = da[00] ^ da[06] ^ da[12] ^ da[18] ^ da[24] ^ da[30] ^ da[36] ^ da[42]
da[0] represents the least significant bit of the first byte received, that is, the multicast/unicast
indicator, and da[47] represents the most significant bit of the
[...trimmed for sample render...]

----- datasheet p772 (score=1.22) -----
[[page 772]]
 SAM E70/S70/V70/V71
USB High-Speed Interface (USBHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 772
A CRC error can occur during IN stage if the USBHS detects a corrupted received packet. The IN
packet is stored in the bank as if no CRC error had occurred (USBHS_HSTPIPISRx.RXINI is set).
38.6.3.13. Interrupts
See the structure of the USB host interrupt system on Figure 38-3.
There are two kinds of host interrupts: processing, i.e., their generation is part of the normal
processing, and exception, i.e., errors (not related to CPU exceptions).
Global Interrupts
The processing host global interrupts are:
• Device Connection (USBHS_HSTISR.DCONNI)
• Device Disconnection (USBHS_HSTISR.DDISCI)
• USB Reset Sent (USBHS_HSTISR.RSTI)
• Downstream Resume Sent (USBHS_HSTISR.RSMEDI)
• Upstream Resume Received (USBHS_HSTISR.RXRSMI)
• Host Start of Frame (USBHS_HSTISR.HSOFI)
• Host Wakeup (USBHS_HSTISR.HWUPI)
• Pipe x (USBHS_HSTISR.PEP_x)
• DMA Channel x (USBHS_HSTISR.DMAxINT)
There is no exception host global interrupt.
Pipe Interrupts
The processing host pipe interrupts are:
• Received IN Data (USBHS_HSTPIPISRx.RXINI)
• Transmitted OUT Data (USBHS_HSTPIPISRx.TXOUTI)
• Transmitted SETUP (USBHS_HSTPIPISRx.TXSTPI)
• Short Packet (USBHS_HSTPIPISRx.SHORTPACKETI)
• Number of Busy Banks (USBHS_HSTPIPISRx.NBUSYBK)
The exception host pipe interrupts are:
• Underflow (USBHS_HSTPIPISRx.UNDERFI)
• Pipe Error (USBHS_HSTPIPISRx.PERRI)
• NAKed (USBHS_HSTPIPISRx.NAKEDI)
• Overflow (USBHS_HSTPIPISRx.OVERFI)
• Received STALLed (USBHS_HSTPIPISRx.RXSTALLDI)
• CRC Error (USBHS_HSTPIPISRx.CRCERRI)
DMA Interrupts
The processing host DMA interrupts are:
• The End of USB Transfer Status (USBHS_HSTDMASTATUSx.END_TR_ST)
• The End of Channel Buffer Status (USBHS_HSTDMASTATUSx.END_BF_ST)
• The Descriptor Loaded Status (USBHS_HSTDMASTATUSx.DESC_LDST)
There is no exception host DMA interrupt.

----- datasheet p773 (score=121.54) -----
[[page 773]]
 SAM E70/S70/V70/V71
USB High-Speed Interface (USBHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 773
38.6.4. USB DMA Operation
USB packets of any length may be transferred when required by the USBHS. These transfers always
feature sequential addressing. Such characteristics mean that in case of high USBHS throughput,
both AHB ports benefit from “incrementing burst of unspecified length” since the average access
latency of AHB Clients can then be reduced.
The DMA uses word “incrementing burst of unspecified length” of up to 256 beats for both data
transfers and channel descriptor loading. A burst may last on the AHB busses for the duration of
a whole USB packet transfer, unless otherwise broken by the AHB arbitration or the AHB 1-Kbyte
boundary crossing.
Packet data AHB bursts may be locked on a DMA buffer basis for drastic overall AHB bus
bandwidth performance boost with paged memories. This prevents large AHB bursts from
being broken in case of conflict with other AHB bus Hosts, thus avoiding access latencies
due to memory row changes. This means up to 128 words single cycle unbroken AHB bursts
for bulk pipes/endpoints and 256 words single cycle unbroken bursts for isochronous pipes/
endpoints. This maximal burst length is then controlled by the lowest programmed USB Pipe/
Endpoint Size (USBHS_HSTPIPCFGx.PSIZE / USBHS_DEVEPTCFGx.EPSIZE) and the Buffer Byte Length
(USBHS_HSTDMACONTROLx.BUFF_LENGTH / USBHS_DEVDMACONTROLx.BUFF_LENGTH) fields.
The USBHS average throughput can reach nearly 480 Mbps. Its average access latency decreases
as burst length increases due to the zero wait-state side effect of unchanged pipe/endpoint. Word
access allows reducing the AHB bandwidth required for the USB by four, as compared to native
byte access. If at least 0 wait-state word burst capability is also provided by the other DMA AHB bus
Clients, each DMA AHB bus needs less than 60% bandwidth allocation for full USB bandwidth usage
at 33  MHz, and less than 30% at 66  MHz.
Figure 38-24. Example of a DMA Chained List
Data Buffer 1
Data Buffer 2
Data Buffer 3
Memory Area
Transfer Descriptor
Next Descriptor Address
AHB Addres
[...trimmed for sample render...]

----- datasheet p774 (score=1.22) -----
[[page 774]]
 SAM E70/S70/V70/V71
USB High-Speed Interface (USBHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 774
Offset 4:
• The address must be aligned: 0xXXXX4
• DMA Channelx Address Register: USBHS_xxxDMAADDRESSx
Offset 8:
• The address must be aligned: 0xXXXX8
• DMA Channelx Control Register: USBHS_xxxDMACONTROLx
To use the DMA channel transfer descriptor, fill the structures with the correct values (as described
in the following pages), then write directly in USBHS_xxxDMANXTDSCx the address of the descriptor
to be used first.
Then write 1 in the USBHS_xxxDMACONTROLx.LDNXT_DSC bit (load next channel transfer
descriptor). The descriptor is automatically loaded upon pipe x / endpoint x request for packet
transfer.

----- datasheet p939 (score=1.26) -----
[[page 939]]
 SAM E70/S70/V70/V71
High-Speed Multimedia Card Interface (HSMCI)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 939
The flowchart in Read and Write Multiple Block shows how to manage read multiple block and write
multiple block transfers with the DMA Controller. Polling or interrupt method can be used to wait for
the end of write according to the contents of the HSMCI_IMR.
Figure 39-10. Read and Write Multiple Block
Send SELECT/DESELECT_CARD
command (1) to select the card
Send SET_BLOCKLEN command (1)
Write using DMAC
Send WRITE_SINGLE_BLOCK
command (1)
Configure the DMA channel X
DMAC_CDAx.DA = Data Address to write
DMAC_CUBCx.UBLEN = BlockLength/4
Send WRITE_SINGLE_BLOCK
command (1)
Read status register HSMCI_SR
Poll the bit
XFRDONE = 0?
Yes
No Yes
No
Read status register HSMCI_SR
Number of words to write = 0 ?
Poll the bit
TXRDY = 0?
HSMCI_TDR = Data to write
Number of words to write = 
Number of words to write -1
Yes
RETURN
No
Yes
No
Number of words to write = BlockLength/4
DMAC_GE.EN[X] = TRUE
Reset the DMAEN bit
HSMCI_DMA &= ~DMAEN
Set the block length (in bytes)
HSMCI_BLKR |= (BlockLength) <<16)
Set the block count (if necessary)
HSMCI_BLKR |= (BlockCount << 0)
Set the DMAEN bit
HSMCI_DMA |= DMAEN
Set the block length (in bytes)
HSMCI_BLKR |= (BlockLength << 16)
RETURN
Notes: 1. It is assumed that this command has been correctly sent (see Command/Response
Functional Flow Diagram).
2. Handle errors reported in HSMCI_SR.

----- datasheet p940 (score=126.33) -----
[[page 940]]
 SAM E70/S70/V70/V71
High-Speed Multimedia Card Interface (HSMCI)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 940
39.8.5. WRITE_SINGLE_BLOCK/WRITE_MULTIPLE_BLOCK Operation using DMA Controller
1. Wait until the current command execution has successfully terminated.
a. Check that CMDRDY and NOTBUSY fields are asserted in HSMCI_SR
2. Program the block length in the card. This value defines the value block_length.
3. Program the block length in the HSMCI Configuration Register with block_length value.
4. Configure the fields of the HSMCI_MR as follows:
a. Program FBYTE to one when the transfer is not multiple of 4, zero otherwise.
5. Issue a WRITE_SINGLE_BLOCK command writing HSMCI_ARGR then HSMCI_CMDR.
6. Program the DMA Controller.
a. Read the Channel Status Register to choose an available (disabled) channel.
b. Clear any pending interrupts on the channel from the previous DMAC transfer by reading the
DMAC_CISx register.
c. Program the channel registers.
d. The DMAC_CSAx register for Channel x must be set to the location of the source data.
e. The DMAC_CDAx register for Channel x must be set with the starting address of the
HSMCI_FIFO address.
f. Configure the fields of DMAC_CCx of Channel x as follows:
– DWIDTH is set to WORD when the transfer is multiple of 4, otherwise it is set to BYTE
– CSIZE must be set according to the value of HSMCI_DMA.CHKSIZE.
g. Configure the fields of DMAC_CUBCx for Channel x as follows:
– UBLEN is programmed with block_length/4 when the transfer length is multiple of 4,
block_length otherwise.
h. Enable Channel x, writing one to DMAC_GE.EN[x]. The DMAC is ready and waiting for request.
7. Wait for XFRDONE in the HSMCI_SR.
39.8.6. READ_SINGLE_BLOCK/READ_MULTIPLE_BLOCK Operation using DMA Controller
1. Wait until the current command execution has successfully completed.
a. Check that CMDRDY and NOTBUSY are asserted in HSMCI_SR.
2. Program the block length in the card. This value defines the value block_length.
3. Program the block length in the HSMCI Configuration Register with block_length value.
4. Set RDPROOF bit in HSMCI_MR to avoid overflow.
5. Configure the fields of the H
[...trimmed for sample render...]

----- datasheet p941 (score=1.26) -----
[[page 941]]
 SAM E70/S70/V70/V71
High-Speed Multimedia Card Interface (HSMCI)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 941
g. Configure the fields of the DMAC_CUBCx register of Channel x as follows:
– UBLEN is programmed with block_length/4 when the transfer length is multiple of 4,
block_length otherwise.
h. Enable Channel x, writing one to DMAC_GE.EN[x]. The DMAC is ready and waiting for request.
8. Wait for XFRDONE in the HSMCI_SR.
39.9. SD/SDIO Card Operation
The High Speed MultiMedia Card Interface allows processing of SD Memory (Secure Digital Memory
Card) and SDIO (SD Input Output) Card commands.
SD/SDIO cards are based on the MultiMedia Card (MMC) format, but are physically slightly thicker
and feature higher data transfer rates, a lock switch on the side to prevent accidental overwriting
and security features. The physical form factor, pin assignment and data transfer protocol are
forward-compatible with the High Speed MultiMedia Card with some additions. SD slots can actually
be used for more than flash memory cards. Devices that support SDIO can use small devices
designed for the SD form factor, such as GPS receivers, Wi-Fi or Bluetooth adapters, modems,
barcode readers, IrDA adapters, FM radio tuners, RFID readers, digital cameras and more.
SD/SDIO is covered by numerous patents and trademarks, and licensing is only available through
the Secure Digital Card Association.
The SD/SDIO Card communication is based on a 9-pin interface (Clock, Command, 4 x Data and
3 x Power lines). The communication protocol is defined as a part of this specification. The main
difference between the SD/SDIO Card and the High Speed MultiMedia Card is the initialization
process.
The SD/SDIO Card Register (HSMCI_SDCR) allows selection of the Card Slot and the data bus width.
The SD/SDIO Card bus allows dynamic configuration of the number of data lines. After power up, by
default, the SD/SDIO Card uses only DAT0 for data transfer. After initialization, the host can change
the bus width (number of active data lines).
39.9.1. SDIO Data Transfer Type
SDIO cards may transfer data in either a multi-byte (1 to 512 bytes) or an option
[...trimmed for sample render...]

----- datasheet p1842 (score=1.16) -----
[[page 1842]]
 SAM E70/S70/V70/V71
Advanced Encryption Standard (AES)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1842
56.4.5. Double Input Buffer
AES_IDATARx can be double-buffered to reduce the runtime of large files.
This mode allows a new message block to be written when the previous message block is being
processed. This is only possible when DMA accesses are performed (AES_MR.SMOD = 2).
AES_MR.DUALBUFF must be set to ‘1’ to access the double buffer.
56.4.6. Start Modes
AES_MR.SMOD allows selection of the encryption (or decryption) Start mode.
56.4.6.1. Manual Mode
The sequence of actions is as follows:
1. Write AES_MR with all required fields, including but not limited to SMOD and OPMOD.
2. Write the 128-bit/192-bit/256-bit AES key in AES_KEYWRx.
3. Write the initialization vector (or counter) in AES_IVRx.
Note: AES_IVRx concerns all modes except ECB.
4. Set the bit DATRDY (Data Ready) in the AES Interrupt Enable register (AES_IER), depending on
whether an interrupt is required or not at the end of processing.
5. Write the data to be encrypted/decrypted in the authorized AES_IDATARx (see the table below).
6. Set the START bit in the AES Control register (AES_CR) to begin the encryption or the decryption
process.
7. When processing completes, the DATRDY flag in the AES Interrupt Status register (AES_ISR) is
raised. If an interrupt has been enabled by setting AES_IER.DATRDY, the interrupt line of the AES
is activated.
8. When software reads one of AES_ODATARx, AES_IER.DATRDY is automatically cleared.
Table 56-2. Authorized Input Data Registers
Operating Mode Input Data Registers to Write
ECB All
CBC All
OFB All
128-bit CFB All
64-bit CFB AES_IDATAR0 and AES_IDATAR1
32-bit CFB AES_IDATAR0
16-bit CFB AES_IDATAR0
8-bit CFB AES_IDATAR0
CTR All
GCM All
Notes: 
1. In 64-bit CFB mode, writing to AES_IDATAR2 and AES_IDATAR3 is not allowed and may lead to
errors in processing.
2. In 32, 16, and 8-bit CFB modes, writing to AES_IDATAR1, AES_IDATAR2 and AES_IDATAR3 is not
allowed and may lead to errors in processing.
56.4.6.2. Auto Mode
The Auto Mode is similar to the manual one, except that in this mode, as soon as the corre
[...trimmed for sample render...]

----- datasheet p1843 (score=116.31) -----
[[page 1843]]
 SAM E70/S70/V70/V71
Advanced Encryption Standard (AES)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1843
56.4.6.3. DMA Mode
The DMA Controller can be used in association with the AES to perform an encryption/decryption of
a buffer without any action by software during processing.
AES_MR.SMOD must be configured to 2 and the DMA must be configured with non-incremental
addresses.
The start address of any transfer descriptor must be configured with the address of AES_IDATAR0.
The DMA chunk size configuration depends on the AES mode of operation and is listed in the table
below.
When writing data to AES with a first DMA channel, data are first fetched from a memory buffer
(source data). It is recommended to configure the size of source data to “words” even for CFB
modes. On the contrary, the destination data size depends on the mode of operation. When reading
data from the AES with the second DMA channel, the source data is the data read from AES and data
destination is the memory buffer. In this case, the source data size depends on the AES mode of
operation and is listed in the table below.
Table 56-3. DMA Data Transfer Type for the Different Operating Modes
Operating Mode Chunk Size Destination/Source Data Transfer Type
ECB 4 Word
CBC 4 Word
OFB 4 Word
CFB 128-bit 4 Word
CFB 64-bit 1 Word
CFB 32-bit 1 Word
CFB 16-bit 1 Half-word
CFB 8-bit 1 Byte
CTR 4 Word
GCM 4 Word
56.4.7. Security Features
56.4.7.1. Unspecified Register Access Detection
When an unspecified register access occurs, AES_ISR.URAD is raised. Its source is then reported in
AES_ISR.URAT. Only the last unspecified register access is available through the AES_ISR.URAT.
Several kinds of unspecified register accesses can occur:
• Input Data register written during the data processing when SMOD = IDATAR0_START
• Output Data register read during data processing
• Mode register written during data processing
• Output Data register read during sub-keys generation
• Mode register written during sub-keys generation
• Write-only register read access
AES_ISR.URAD and AES_ISR.URAT can only be reset by AES_CR.SWRST.

----- datasheet p1844 (score=1.16) -----
[[page 1844]]
 SAM E70/S70/V70/V71
Advanced Encryption Standard (AES)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1844
56.5. Register Summary
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x00 AES_CR
7:0               START
15:8               SWRST
23:16               LOADSEED
31:24                
0x04 AES_MR
7:0 PROCDLY[3:0] DUALBUFF   GTAGEN CIPHER
15:8 LOD OPMOD[2:0] KEYSIZE[1:0] SMOD[1:0]
23:16 CKEY[3:0]   CFBS[2:0]
31:24                
0x08
...
0x0F
Reserved                  
0x10 AES_IER
7:0               DATRDY
15:8               URAD
23:16               TAGRDY
31:24                
0x14 AES_IDR
7:0               DATRDY
15:8               URAD
23:16               TAGRDY
31:24                
0x18 AES_IMR
7:0               DATRDY
15:8               URAD
23:16               TAGRDY
31:24                
0x1C AES_ISR
7:0               DATRDY
15:8 URAT[3:0]       URAD
23:16               TAGRDY
31:24                
0x20 AES_KEYWR0
7:0 KEYW[7:0]
15:8 KEYW[15:8]
23:16 KEYW[23:16]
31:24 KEYW[31:24]
0x24 AES_KEYWR1
7:0 KEYW[7:0]
15:8 KEYW[15:8]
23:16 KEYW[23:16]
31:24 KEYW[31:24]
0x28 AES_KEYWR2
7:0 KEYW[7:0]
15:8 KEYW[15:8]
23:16 KEYW[23:16]
31:24 KEYW[31:24]
0x2C AES_KEYWR3
7:0 KEYW[7:0]
15:8 KEYW[15:8]
23:16 KEYW[23:16]
31:24 KEYW[31:24]
0x30 AES_KEYWR4
7:0 KEYW[7:0]
15:8 KEYW[15:8]
23:16 KEYW[23:16]
31:24 KEYW[31:24]
0x34 AES_KEYWR5
7:0 KEYW[7:0]
15:8 KEYW[15:8]
23:16 KEYW[23:16]
31:24 KEYW[31:24]
0x38 AES_KEYWR6
7:0 KEYW[7:0]
15:8 KEYW[15:8]
23:16 KEYW[23:16]
31:24 KEYW[31:24]
0x3C AES_KEYWR7
7:0 KEYW[7:0]
15:8 KEYW[15:8]
23:16 KEYW[23:16]
31:24 KEYW[31:24]

----- errata p6 (score=1.35) -----
[[page 6]]
24.1. Greyscale Little Endian ............................................................................................................. 36
25. Data Sheet Clarifications.......................................................................................................................37
25.1. Controller Area Network (MCAN)...............................................................................................37
26. Appendix A: Revision History................................................................................................................38
The Microchip Web Site............................................................................................................................... 40
Customer Change Notification Service........................................................................................................ 40
Customer Support........................................................................................................................................ 40
Microchip Devices Code Protection Feature................................................................................................40
Legal Notice................................................................................................................................................. 41
Trademarks.................................................................................................................................................. 41
Quality Management System Certified by DNV........................................................................................... 41
Worldwide Sales and Service.......................................................................................................................42
 SAM E70/S70/V70/V71 Family
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 6

----- errata p7 (score=135.40) -----
[[page 7]]
1. Silicon Issue Summary
Table 1-1. Silicon Issue Summary
Module Feature Errata
Number Summary
Affected Silicon
Revisions
A B
AFEC Write Protection 2.1 The AFEC Channel Selection (AFEC_CSELR) register is not write-protected. X X
AFEC Performance 2.2 The AFEC is sensitive to noise. Too much noise may lead to reduced AFEC performance,
especially INL, DNL and SNR. X X
AFEC AOFF bit 2.3 Changing the Analog Offset (AOFF) bit in the AFEC Channel Offset Compensation
(AFEC_COCR) register during conversions is not safe. X X
ARM Cortex-M7 ARM® Cortex®-M7 3.1 All issues related to the ARM r0p1 (for MRLA) and r1p1 (and MRLB) cores are described on the
ARM site. X X
Boundary Scan
Mode Internal Regulator 4.1 The internal regulator is OFF in Boundary Scan mode. X
Device AHB Peripheral (AHBP) 5.1 Peripheral accesses done through the AHBP with a Core/Bus ratio of 1/3 and 1/4 may lead to
unpredictable results. X X
Device AHB Client (AHBS) Port
Latency Access 5.2 DMA accesses done through the AHBS to the TCM with a Core/Bus ratio of 1/2, 1/3, and 1/4 may
lead to latency due to one Wait state added to the access from the bus to AHBS. X X
Device Reserved 5.3 Reserved
XDMAC TCM Accesses 6.1 If TCM accesses are generated through the AHBS port of the core, only 32-bit accesses are
supported. X
XDMAC Byte and Half-Word Accesses 6.2 If XDMAC is used to transfer 8-bit or 16-bit data in Fixed Source Address mode or Fixed
Destination Address mode, source and destination addresses are incremented by 8-bit or 16-bit. X X
XDMAC Request Overflow Error 6.3
When a DMA memory-to-memory transfer is performed, if the hardware request line selected by
the field PERID bit in the XDMAC_CCx register toggles when the copy is enabled, the Request
Overflow Error Interrupt Status (ROIS) bit in the XDMAC_CISx register is set incorrectly.
X X
FFPI Flash Programming 7.1 The FFPI programs only 1 MB of Flash memory. X
GMAC Priority Queues 8.1 Only three priority queues are available. X
I2SC Module Availability 9.1 The Inter-IC Sound Controller (I2SC) is not available. X
I2SC Corrupted First Sent Data 9.2 Immediately after the I2SC module is reset, the first data sent by the controller on the Serial Da
[...trimmed for sample render...]

----- errata p8 (score=1.35) -----
[[page 8]]
...........continued
Module Feature Errata
Number Summary
Affected Silicon
Revisions
A B
MCAN MCAN Nominal Bit Timing and
Prescaler Register 10.9 The MCAN Nominal Bit Timing and Prescaler register (MCAN_NBTP) is named MCAN Bit Timing
and Prescaler register (MCAN_BTP). X
MCAN MCAN Transmitter Delay
Compensation Register 10.10 The MCAN Transmitter Delay Compensation Register (MCAN_TDCR) does not exist. X
MCAN Timestamping Function 10.11 TC Counter 0 is not connected to PCK6 and PCK7; therefore, the timestamping functionality does
not exist. X
PIO
PIO Line Configuration for
AFEC and DACC Analog
Inputs
11.1 Analog inputs, AFE_ADx or DACx, may not properly enable when internal pull-up or pull-down
resistors are enabled. X X
PMC Wait Mode Exit Fail from
Flash 12.1 The delay to exit from Wait mode is too short to respect the Flash wake-up time from Stand-by
mode and Deep Power-down mode. This delay may lead to bad opcode fetching. X X
PMC PMC_OCR Register
Calibration Reporting 12.2
When reading the PMC Oscillator Calibration Register (PMC_OCR) with the SEL8 and SEL12
bits cleared, the CAL8 and CAL12 bits are not updated with the manufacturing calibration bits
of the Main RC Oscillator. However, the Main RC Oscillator is loaded with this manufacturing
calibration data.
X X
QSPI Module Hangs with Long
DLYCS 13.1 The QSPI module hangs if a command is written to any QSPI register during the delay defined in
the DLYCS bit. There is no status bit to flag the end of the delay. X X
QSPI WDRBT bit 13.2 When the QSPI is in SPI mode, the Wait Data Read Before Transfer (WDRBT) feature is not
functional. X X
RTC RTC_CALR Reset Value 14.1 The reset value of the RTC_CALR register is 0x01E11220. X
SDRAMC Reserved 15.1 Reserved
SDRAMC Reserved 15.2 Reserved
SDRAMC Reserved 15.3 Reeserved
SDRAMC SDRAM 15.4 The SDRAM module will not meet specifications and is not suggested for use. X X
SMC SMC_WPSR Register Write
Protection 16.1
When the write protection feature is enabled and a write attempt into a protected register is
performed, the Write Protection Violation Source (WPVSRC) bit field in the SMC_WPSR register
does not report the right violation source.
X X
SSC Inverted Left
[...trimmed for sample render...]

----- errata p13 (score=2.14) -----
[[page 13]]
5. Device
5.1 AHB Peripheral (AHBP) Port Frequency Ratio
Peripheral accesses done through the AHBP with a Core/Bus ratio of 1/3 and 1/4 may lead to unpredictable results.
Workaround
The user must use a Core/Bus frequency ratio of 1 or 1/2.
Affected Silicon Revisions
A B
X X
5.2 AHB Client (AHBS) Port Latency Access
DMA accesses done through the AHBS to the TCM with a Core/Bus ratio of 1/2, 1/3, and 1/4 may lead to latency due
to one Wait state added to the access from the bus to AHBS.
Workaround
The user must use only the Core/Bus frequency ratio of 1 to guarantee the length of the access.
Affected Silicon Revisions
A B
X X
5.3 Reserved
 SAM E70/S70/V70/V71 Family
Device
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 13

----- errata p14 (score=214.14) -----
[[page 14]]
6. Extended DMA Controller (XDMAC)
6.1 TCM Accesses
If TCM accesses are generated through the AHBS port of the core, only 32-bit accesses are supported. Accesses
that are not 32-bit aligned may overwrite bytes at the beginning and at the end of 32-bit words.
Workaround
The user application must use 32-bit aligned buffers and buffers with a size of a multiple of 4 bytes when transferring
data to or from the TCM through the AHBS port of the core.
Affected Silicon Revisions
A B
X
6.2 Byte and Half-Word Accesses
If XDMAC is used to transfer 8-bit or 16-bit data in Fixed Source Address mode or Fixed Destination Address mode,
source and destination addresses are incremented by 8-bit or 16-bit.
Workaround
The user can resolve this issue by setting the source and destination addressing mode to use microblock and data
striding with microblock stride set to 0 and data stride set to -1.
Affected Silicon Revisions
A B
X X
6.3 Request Overflow Error
When a DMA memory-to-memory transfer is performed, if the hardware request line selected by the field PERID bit in
the XDMAC_CCx register toggles when the copy is enabled, the Request Overflow Error Interrupt Status (ROIS) bit
in the XDMAC_CISx register is set incorrectly. The memory transfer proceeds normally and the data area is correctly
transferred.
Workaround
Configure the PERID bit to an unused peripheral ID.
Affected Silicon Revisions
A B
X X
 SAM E70/S70/V70/V71 Family
Extended DMA Controller (XDMAC)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 14

----- errata p15 (score=2.14) -----
[[page 15]]
7. Fast Flash Programming Interface (FFPI)
7.1 Flash Programming
The FFPI programs only 1 MB of Flash memory.
Workaround
None.
Affected Silicon Revisions
A B
X
 SAM E70/S70/V70/V71 Family
Fast Flash Programming Interface (FFPI)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 15
