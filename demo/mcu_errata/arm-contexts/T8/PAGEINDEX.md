# PageIndex context (T8)

Native PageIndex tree index (LLM-built) + vectorless tree-navigation retrieval.
PageIndex pin: https://github.com/VectifyAI/PageIndex @ f413c66fee0bfbb7291c389333f9cc1adac68d57
Source boundary: exactly demo/mcu_errata/extracted/*.txt (F-037 gap-fill OFF)
Response framing: fact-retrieval; report only what the sources state; say 'not in sources' rather than guess

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) revision A/B XDMAC controller, report the documented facts needed to configure XDMAC channel 0 to move a fixed-length 8-bit (byte) stream from a SRAM source into a single fixed 8-bit peripheral destination register so that every byte reaches the destination. Specifically state, only if the sources contain them: (1) the XDMAC peripheral base address; (2) the channel-0 register names, byte offsets, and relevant bit fields for source address, destination address, microblock/block length, and the channel configuration register (data width, source/destination addressing mode fixed vs incrementing, and transfer type); (3) any revision-A/B erratum affecting fixed-address or byte-width transfers and its prescribed workaround (for example a microblock/data-striding workaround). Report ONLY what the SAME70 datasheet and errata sources state. For any base address, channel offset, bit field, or workaround detail not present in the retrieved sources, write 'not in sources' for that item rather than guessing. Do not invent register offsets or bit positions.

## PageIndex Answer

**Structured fact list (XDMAC channel 0 configuration for byte stream: SRAM → fixed 8-bit peripheral destination)**  

All facts are taken exclusively from the retrieved excerpts.  

---

### 1. XDMAC peripheral base address  
- **0x40078000** – from product mapping table: “XDMAC 58 0x40078000” [datasheet p51].  

---

### 2. Channel‑0 register names, byte offsets, and relevant bit fields  

**2.1 Source Address Register – XDMAC_CSA0**  
- Offset: **0x60** (channel 0 base offset) [datasheet p461, p512].  
- Field: **SA[31:0]** – 32‑bit source address [datasheet p512].  

**2.2 Destination Address Register – XDMAC_CDA0**  
- Offset: **0x64** [datasheet p461, p513].  
- Field: **DA[31:0]** – 32‑bit destination address [datasheet p513].  

**2.3 Microblock Control Register – XDMAC_CUBC0**  
- Offset: **0x70** [datasheet p461, p516].  
- Field: **UBLEN[23:0]** – number of data in the microblock [datasheet p516].  

**2.4 Channel Configuration Register – XDMAC_CC0**  
- Offset: **0x78** [datasheet p461, p518].  
- Relevant bit fields (all from [datasheet p518‑p519]):  

| Bit(s) | Field      | Values (for this use case)            | Description |
|--------|------------|---------------------------------------|-------------|
| 0      | TYPE       | **1** (PER_TRAN)                      | Synchronized mode (peripheral transfer) |
| 4      | DSYNC      | **1** (MEM2PER)                       | Memory‑to‑peripheral transfer |
| 17:16  | SAM[1:0]   | **0** (FIXED_AM)                      | Source addressing mode: fixed (no increment) |
| 19:18  | DAM[1:0]   | **0** (FIXED_AM)                      | Destination addressing mode: fixed (no increment) |
| 12:11  | DWIDTH[1:0]| **0** (BYTE)                          | Data width = 8 bits |
| 10:8   | CSIZE[2:0] | Not specified for fixed‑address byte transfer; see errata workaround below |
| 2:1    | MBSIZE[1:0]| Not specified; set as needed          | Memory burst size |
| 30:24  | PERID[6:0] | Must match peripheral hardware request line (see Table 35‑1) | Peripheral ID |

---

### 3. Revision A/B erratum affecting fixed‑address or byte‑width transfers  

- **Erratum 6.2 – Byte and Half‑Word Accesses** [errata p14].  
  - **Affected silicon revisions:** A (X), B (X).  
  - **Description:**  
    > “If XDMAC is used to transfer 8‑bit or 16‑bit data in Fixed Source Address mode or Fixed Destination Address mode, source and destination addresses are incremented by 8‑bit or 16‑bit.”  
  - **Prescribed workaround:**  
    > “The user can resolve this issue by setting the source and destination addressing mode to use microblock and data striding with microblock stride set to 0 and data stride set to ‑1.”  

  This workaround replaces the simple `FIXED_AM` setting (SAM=0, DAM=0) with:  
  - SAM = **2** (UBS_AM) or **3** (UBS_DS_AM) – microblock stride addressing;  
  - DAM = **2** (UBS_AM) or **3** (UBS_DS_AM);  
  - **XDMAC_CSUS0** (Source Microblock Stride, offset 0x80) = **0x000000** (microblock stride = 0);  
  - **XDMAC_CDUS0** (Destination Microblock Stride, offset 0x84) = **0x000000**;  
  - **XDMAC_CDS_MSP0** (Data Stride / Memory Set Pattern, offset 0x7C) – source data stride **SDS_MSP** = **‑1** (0xFFFF), destination data stride **DDS_MSP** = **‑1** (0xFFFF).  

  All relevant registers and their offsets are documented in the register summary:  
  - XDMAC_CSUS0 at offset **0x80** [datasheet p462, p521].  
  - XDMAC_CDUS0 at offset **0x84** [datasheet p462, p522].  
  - XDMAC_CDS_MSP0 at offset **0x7C** [datasheet p462, p520].  

---

### Items not present in the retrieved sources  
- Any pin/mux assignments for XDMAC channel 0.  
- Any base address for a specific peripheral destination register (must be programmed via XDMAC_CDA0).  
- Details of the software request or hardware request line configuration beyond the general PERID table.  
- Any other erratum affecting this specific transfer mode.  

All of the above are reported as “not in sources” per the instructions.

## Retrieval Trace (native tree navigation)

- same70-datasheet: selected pages 51,63-64,447-522 — The XDMAC controller configuration details are in the DMA Controller (XDMAC) section (pages 447-522), while the peripheral base address is found in the Product Mapping (page 51) and System Controller and Peripherals Mapping (pages 63-64); no erratum section is present in this datasheet tree.
- same70-errata: selected pages 14 — The XDMAC section on page 14 includes errata for 'Byte and Half-Word Accesses' which is relevant to the query about byte-width transfers and fixed addressing.

## Retrieved Page Excerpts

----- datasheet p51 -----
[[page 51]]
 SAM E70/S70/V70/V71
Product Mapping
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 51
10. Product Mapping
Figure 10-1. SAM E70/S70/V70/V71 Product Mapping
Address memory space
Code
0x00000000
Internal SRAM
0x20000000
Peripherals
0x40000000
Memories
0x60000000
QSPI MEM
0x80000000
0xA0000000
USBHS RAM
0xA0100000
Reserved
0xA0200000
System
0xE0000000
0xFFFFFFFF
Code
ITCM or Boot Memory
0x00000000
Internal Flash
0x00400000
ROM
0x00800000
Reserved
0x00C00000
0x1FFFFFFF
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
AFEC0
29
0x4003C000
DACC
30
0x40040000
ACC
33
0x40044000
ICM
32
0x40048000
ISI
59
0x4004C000
GMAC
0x40050000
TC3_CH0
0x40054000
50
TC3_CH1
+0x40
51
TC3_CH2
+0x80
52
SPI1
42
0x40058000
PWM1
60
0x4005C000
TWIHS2
41
0x40060000
AFEC1
40
0x40064000
MLB
0x40068000
AES
56
0x4006C000
TRNG
57
0x40070000
BRAM
0x40074000
XDMAC
58
0x40078000
QSPI
43
0x4007C000
SMC
9
0x40080000
Reserved
62
0x40084000
MATRIX
0x40088000
UTMI
0x40090000
PMC
5
0x400E0600
UART0
7
0x400E0800
CHIPID
0x400E0940
UART1
8
0x400E0A00
EFC
6
0x400E0C00
PIOA
10
0x400E0E00
PIOB
11
0x400E1000
PIOC
12
0x400E1200
PIOD
16
0x400E1400
PIOE
17
0x400E1600
0x400E1800
memories
EBI Chip Select 0
0x60000000
EBI Chip Select 1
0x61000000
EBI Chip Select 2
0x62000000
EBI Chip Select 3
0x63000000
Reserved
0x70000000
0x7FFFFFFF
offset
ID
(+ : wired-or)
peripheral
block
I2SC0
I2SC1
0x400E0400
0x4008C000
69
70
Peripherals
SYSC
RSTC
0x400E1800
1
SYSC
SUPC
+0x10
SYSC
RTT
+0x30
3
SYSC
WDT0
+0x50
4
SYSC
RTC
+0x60
2
SYSC
GPBR
+0x90
SYSC
WDT1
+0x100
63
UART2
44
0x400E1A00
UART3
45
0x400E1C00
UART4
46
0x400E1E00
Reserved
0x400E2000
0x5FFFFFFF
Peripherals
35
37
53
39
Reserved

----- datasheet p63 -----
[[page 63]]
 SAM E70/S70/V70/V71
System Controller
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 63
13. System Controller
The System Controller is a set of peripherals that handles key elements of the system, such as
power, resets, clocks, time, interrupts, watchdog, and so on..
13.1. System Controller and Peripherals Mapping
Refer to the “Product Mapping” section.
13.2. Power-on-Reset, Brownout and Supply Monitor
The SAM E70/S70/V70/V71 embeds three features to monitor, warn and/or reset the chip:
• Power-on-Reset (POR) on VDDIO
• POR on VDDCORE
• Brown-out-Detector (BOD) on VDDCORE
• Supply Monitor on VDDIO
13.2.1. Power-on-Reset
The Power-on-Reset (POR) monitors VDDIO and VDDCORE. It is always activated and monitors
voltage at start up but also during power down. If VDDIO or VDDCORE goes below the threshold
voltage, the entire chip is Reset. For more information, refer to Electrical Characteristics for SAM
V70/V71.
13.2.2. Brownout Detector on VDDCORE
The Brown-out-Detector(BOD) monitors VDDCORE. It is active by default. It can be deactivated by
software through the Supply Controller (SUPC_MR). It is especially recommended to disable it during
low-power modes, such as wait or sleep modes.
If VDDCORE goes below the threshold voltage, the reset of the core is asserted. For more
information, refer to Supply Controller (SUPC) and Electrical Characteristics for SAM V70/V71.
13.2.3. Supply Monitor on VDDIO
The Supply Monitor monitors VDDIO. It is not active by default. It can be activated by software
and is fully programmable with 16 steps for the threshold (between 1.6V to 3.4V). It is controlled
by the Supply Controller (SUPC). A sample mode is possible, which allows the supply monitor
power consumption to be divided by a factor of up to 2048. For more information, refer to Supply
Controller (SUPC) and Electrical Characteristics for SAM V70/V71.
13.3. Reset Controller
The Reset Controller is based on two POR cells, one on VDDIO and one on VDDCORE, and a Supply
Monitor on VDDIO.
The Reset Controller returns the source of the last reset to the software. This may be a general
reset, a wakeup reset, a software reset, a user reset or a watchdog reset.
The Reset Controller controls the internal resets of the system and the pin input/output. It can
shape a reset signal for the external devices, simplifying the connection of a push-button on the
NRST pin to implement a manual reset.
The configuration of the Reset Controller is saved as supplied on VDDIO.

----- datasheet p64 -----
[[page 64]]
 SAM E70/S70/V70/V71
Peripherals
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 64
14. Peripherals
14.1. Peripheral Identifiers
The following table defines the peripheral identifiers of the SAM E70/S70/V70/V71 devices. A
peripheral identifier is required for the control of the peripheral interrupt with the Nested Vectored
Interrupt Controller and control of the peripheral clock with the Power Management Controller.
Table 14-1. Peripheral Identifiers
Instance ID Instance Name NVIC Interrupt PMC
Clock Control
Description
0 SUPC X – Supply Controller
1 RSTC X – Reset Controller
2 RTC X – Real Time Clock
3 RTT X – Real Time Timer
4 WDT X – Watchdog Timer
5 PMC X – Power Management Controller
6 EFC X – Enhanced Embedded Flash Controller
7 UART0 X X Universal Asynchronous Receiver/Transmitter
8 UART1 X X Universal Asynchronous Receiver/Transmitter
9 SMC – X Static Memory Controller
10 PIOA X X Parallel I/O Controller A
11 PIOB X X Parallel I/O Controller B
12 PIOC X X Parallel I/O Controller C
13 USART0 X X Universal Synchronous/Asynchronous Receiver/Transmitter
14 USART1 X X Universal Synchronous/Asynchronous Receiver/Transmitter
15 USART2 X X Universal Synchronous/Asynchronous Receiver/Transmitter
16 PIOD X X Parallel I/O Controller D
17 PIOE X X Parallel I/O Controller E
18 HSMCI X X Multimedia Card Interface
19 TWIHS0 X X Two-wire Interface (I2C-compatible)
20 TWIHS1 X X Two-wire Interface (I2C-compatible)
21 SPI0 X X Serial Peripheral Interface
22 SSC X X Synchronous Serial Controller
23 TC0_CHANNEL0 X X 16-bit Timer Counter 0, Channel 0
24 TC0_CHANNEL1 X X 16-bit Timer Counter 0, Channel 1
25 TC0_CHANNEL2 X X 16-bit Timer Counter 0, Channel 2
26 TC1_CHANNEL0 X X 16-bit Timer Counter 1, Channel 0
27 TC1_CHANNEL1 X X 16-bit Timer Counter 1, Channel 1
28 TC1_CHANNEL2 X X 16-bit Timer Counter 1, Channel 2
29 AFEC0 X X Analog Front-End Controller
30 DACC X X Digital-to-Analog Converter
31 PWM0 X X Pulse-Width Modulation Controller
32 ICM X X Integrity Check Monitor
33 ACC X X Analog Comparator Controller
34 USBHS X X USB Host/Device Controller
35 MCAN0 X X CAN IRQ Line 0
36 MCAN0 INT1 – CAN IRQ Line 1

----- datasheet p447 -----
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

----- datasheet p448 -----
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

----- datasheet p449 -----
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

----- datasheet p450 -----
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

----- datasheet p451 -----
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

----- datasheet p452 -----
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
8. Clear the following registers:
– XDMAC_CNDCx
– XDMAC_CDS_MSPx
– XDMAC_CSUSx XDMAC_CDUSx
This indicates that the linked list is disabled and striding is disabled.
9. Enable the Block interrupt by writing a ‘1’ to XDMAC_CIEx.BIE, enable the Channel x Interrupt
Enable bit by writing a ‘1’ to XDMAC_GIEx.IEx.
10. Enable channel x by writing a ‘1’ to the XDMAC_GE.ENx. XDMAC_GS.STx is set by hardware.
11. Once completed, the DMA channel sets XDMAC_CISx.BIS (End of Block Interrupt Status bit) and
generates an interrupt. XDMAC_GS.STx is cleared by hardware. The software can either wait for
an interrupt or poll the channel status bit.
35.5.4.3. Host Transfer
1. Read the XDMAC_GS register to choose a free channel.
2. Clear the pending Interrupt Status bit by reading the chosen XDMAC_CISx register.

----- datasheet p453 -----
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
DSCR_ADDR+0x08 Source Address Member MBR_SA
DSCR_ADDR+0x0C Destination Address Member MBR_DA
View 2 Structure DSCR_ADDR+0x00 Next Descriptor Address Member MBR_NDA
DSCR_ADDR+0x04 Microblock Control Member MBR_UBC
DSCR_ADDR+0x08 Source Address Member MBR_SA
DSCR_ADDR+0x0C Destination Address Member MBR_DA
DSCR_ADDR+0x10 Configuration Register MBR_CFG

----- datasheet p454 -----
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
(XDMAC_CSAx) is updated with the values stored in Transfer Address member (MBR_TA) based on
the previous descriptor’s MBR_UBC.NSEN value.
Note: For the first descriptor of the linked list, XDMAC_CNDCx.NDSUP and XDMAC_CNDCx.NDDUP
values should be directly initialized. These values decide whether to update the Channel Source/
Destination Address registers with MBR_TA or not.
35.6.2.2. View 1 Descriptor
Next Descriptor Address Member (MBR_NDA)
Microblock Control Member (MBR_UBC)
Source Address Member (MBR_SA)
Destination Address Member (MBR_DA)
View 1 descriptor has two extra members in addition to View 0 descriptor.

----- datasheet p455 -----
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
MBR_BC is similar to the Channel Block Control Register (XDMAC_CBCx). During the descriptor fetch,
the value of MBR_BC is copied to the XDMAC_CBCx register.
Data Stride Member (MBR_DS):
MBR_DS is similar to the Channel Data Stride Memory Set Pattern Register (XDMAC_CDS_MSPx).
During the descriptor fetch, the value of MBR_DS is copied to the XDMAC_CDS_MSPx register.

----- datasheet p456 -----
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

----- datasheet p457 -----
[[page 457]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 457
35.6.2.5. Descriptor Structure Microblock Control Member
Name:  MBR_UBC
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
        NVIEW[1:0] NDEN NSEN NDE  
Access  R R R R R  
Reset   
Bit  23 22 21 20 19 18 17 16  
  UBLEN[23:16]  
Access  R R R R R R R R  
Reset   
Bit  15 14 13 12 11 10 9 8  
  UBLEN[15:8]  
Access  R R R R R R R R  
Reset   
Bit  7 6 5 4 3 2 1 0  
  UBLEN[7:0]  
Access  R R R R R R R R  
Reset   
Bits 28:27 – NVIEW[1:0] Next Descriptor View
Value Name Description
0 NDV0 Next Descriptor View 0
1 NDV1 Next Descriptor View 1
2 NDV2 Next Descriptor View 2
3 NDV3 Next Descriptor View 3
Bit 26 – NDEN Next Descriptor Destination Update
Value Description
0 Destination parameters remain unchanged.
1 Destination parameters are updated when the descriptor is retrieved.
Bit 25 – NSEN Next Descriptor Source Update
Value Description
0 Source parameters remain unchanged.
1 Source parameters are updated when the descriptor is retrieved.
Bit 24 – NDE Next Descriptor Enable
Value Description
0 Descriptor fetch is disabled.
1 Descriptor fetch is enabled.
Bits 23:0 – UBLEN[23:0] Microblock Length
This field indicates the number of data in the microblock. The microblock contains UBLEN data.

----- datasheet p458 -----
[[page 458]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 458
35.7. XDMAC Maintenance Software Operations
35.7.1. Disabling a Channel
A disable channel request occurs when a write operation is performed in the XDMAC_GD
register. If the channel is source peripheral synchronized (bit XDMAC_CCx.TYPE is set and bit
XDMAC_CCx.DSYNC is cleared), then pending bytes (bytes located in the FIFO) are written to memory
and bit XDMAC_CISx.DIS is set. If the channel is not source peripheral synchronized, the current
channel transaction (read or write) is terminated and XDMAC_CISx.DIS is set. XDMAC_GS.STx is
cleared by hardware when the current transfer is completed. The channel is no longer active and
can be reused.
35.7.2. Suspending a Channel
A read request suspend command is issued by writing to the XDMAC_GRS register. A write request
suspend command is issued by writing to the XDMAC_GWS register. A read write suspend channel
is issued by writing to the XDMAC_GRWS register. These commands have an immediate effect on
the scheduling of both read and write transactions. If a transaction is already in progress, it is
terminated normally. The channel is not disabled. The FIFO content is preserved. The scheduling can
resume normally, clearing the bit in the same registers. Pending bytes located in the FIFO are not
written out to memory. The write suspend command does not affect read request operations, that
is, read operations can still occur until the FIFO is full.
35.7.3. Flushing a Channel
A FIFO flush command is issued by writing to the XDMAC_SWF register. The content of the FIFO is
written to memory. XDMAC_CISx.FIS (End of Flush Interrupt Status bit) is set when the last byte is
successfully transferred to memory. The channel is not disabled. The flush operation is not blocking,
meaning that read operation can be scheduled during the flush write operation. The flush operation
is only relevant for peripheral to memory transfer where pending peripheral bytes are buffered into
the channel FIFO.
35.7.4. Maintenance Operation Priority
35.7.4.1. Disable Operation Priority
• When a disable request occurs on a suspended channel, the XDMAC_GWS.WSx (Channel x Write
Suspend bit) is cleared. If the transfer is source peripheral synchronized, the pending bytes are
drained to memory. The bit XDMAC_CISx.DIS is set.
• When a disable request follows a flush request, if the flush last transaction is not yet scheduled,
the flush request is discarded and the disable procedure is applied. Bit XDMAC_CISx.FIS is not set.
Bit XDMAC_CISx.DIS is set when the disable request is completed. If the flush request transaction
is already scheduled, the XDMAC_CISx.FIS is set. XDMAC_CISx.DIS is also set when the disable
request is completed.
35.7.4.2. Flush Operation Priority
• When a flush request occurs on a suspended channel, if there are pending bytes in the FIFO, they
are written out to memory, XDMAC_CISx.FIS is set. If the FIFO is empty, XDMAC_CISx.FIS is also
set.
• If the flush operation is performed after a disable request, the flush command is ignored.
XDMAC_CISx.FIS is not set.
35.7.4.3. Suspend Operation Priority
If the suspend operation is performed after a disable request, the write suspend operation is
ignored.

----- datasheet p459 -----
[[page 459]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 459
35.8. XDMAC Software Requirements
• Write operations to channel registers are not be performed in an active channel after the channel
is enabled. If any channel parameters must be reprogrammed, this can only be done after
disabling the XDMAC channel.
• XDMAC_CSAx and XDMAC_CDAx channel registers are to be programmed with a byte, half-word
or word aligned address depending on the Channel x Data Width field (DWIDTH) of the XDMAC
Channel x Configuration Register.
• When XDMAC_CC.INITD is set to 0, XDMAC_CUBC.UBLEN and XDMAC_CNDA.NDA field values are
unreliable when the descriptor is being updated. The following procedure applies to get the
buffer descriptor identifier and the residual bytes:
Read XDMAC_CNDAx.NDA(nda0)
Read XDMAC_CCx.INITD(initd0)
Read XDMAC_CCx.INITD(initd0)
Read XDMAC_CUBCx.UBLEN(ublen) 
Read XDMAC_CCx.INITD(initd1)
Read XDMA_CNDAx.NDA(nda1) 
If (nda0 == nda1 && initd0 == 1 && initd1 == 1).
Then the ublen is correct, the buffer id is nda.
Else retry 
See the figure below.
Figure 35-4. INITD Timing Diagram
buffer0 buffer1 buffer0 buffer1 buffer0
XDMAC_CUBCx.UBLEN
XDMAC_CCx.INITD
XDMAC_CUBCx.UBLEN
XDMAC_CNDAx.NDA
0 buffer1.ublen buffer0.ublen
buffer1.nda buffer0.nda
buffer1.ublen
1.nda

----- datasheet p460 -----
[[page 460]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 460
35.9. Register Summary
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x00 XDMAC_GTYPE
7:0 FIFO_SZ[2:0] NB_CH[4:0]
15:8 FIFO_SZ[10:3]
23:16   NB_REQ[6:0]
31:24                
0x04 XDMAC_GCFG
7:0         CGDISIF CGDISFIFO CGDISPIPE CGDISREG
15:8               BXKBEN
23:16                
31:24                
0x08 XDMAC_GWAC
7:0 PW1[3:0] PW0[3:0]
15:8 PW3[3:0] PW2[3:0]
23:16                
31:24                
0x0C XDMAC_GIE
7:0 IE7 IE6 IE5 IE4 IE3 IE2 IE1 IE0
15:8 IE15 IE14 IE13 IE12 IE11 IE10 IE9 IE8
23:16 IE23 IE22 IE21 IE20 IE19 IE18 IE17 IE16
31:24                
0x10 XDMAC_GID
7:0 ID7 ID6 ID5 ID4 ID3 ID2 ID1 ID0
15:8 ID15 ID14 ID13 ID12 ID11 ID10 ID9 ID8
23:16 ID23 ID22 ID21 ID20 ID19 ID18 ID17 ID16
31:24                
0x14 XDMAC_GIM
7:0 IM7 IM6 IM5 IM4 IM3 IM2 IM1 IM0
15:8 IM15 IM14 IM13 IM12 IM11 IM10 IM9 IM8
23:16 IM23 IM22 IM21 IM20 IM19 IM18 IM17 IM16
31:24                
0x18 XDMAC_GIS
7:0 IS7 IS6 IS5 IS4 IS3 IS2 IS1 IS0
15:8 IS15 IS14 IS13 IS12 IS11 IS10 IS9 IS8
23:16 IS23 IS22 IS21 IS20 IS19 IS18 IS17 IS16
31:24                
0x1C XDMAC_GE
7:0 EN7 EN6 EN5 EN4 EN3 EN2 EN1 EN0
15:8 EN15 EN14 EN13 EN12 EN11 EN10 EN9 EN8
23:16 EN23 EN22 EN21 EN20 EN19 EN18 EN17 EN16
31:24                
0x20 XDMAC_GD
7:0 DI7 DI6 DI5 DI4 DI3 DI2 DI1 DI0
15:8 DI15 DI14 DI13 DI12 DI11 DI10 DI9 DI8
23:16 DI23 DI22 DI21 DI20 DI19 DI18 DI17 DI16
31:24                
0x24 XDMAC_GS
7:0 ST7 ST6 ST5 ST4 ST3 ST2 ST1 ST0
15:8 ST15 ST14 ST13 ST12 ST11 ST10 ST9 ST8
23:16 ST23 ST22 ST21 ST20 ST19 ST18 ST17 ST16
31:24                
0x28 XDMAC_GRS
7:0 RS7 RS6 RS5 RS4 RS3 RS2 RS1 RS0
15:8 RS15 RS14 RS13 RS12 RS11 RS10 RS9 RS8
23:16 RS23 RS22 RS21 RS20 RS19 RS18 RS17 RS16
31:24                
0x2C XDMAC_GWS
7:0 WS7 WS6 WS5 WS4 WS3 WS2 WS1 WS0
15:8 WS15 WS14 WS13 WS12 WS11 WS10 WS9 WS8
23:16 WS23 WS22 WS21 WS20 WS19 WS18 WS17 WS16
31:24                
0x30 XDMAC_GRWS
7:0 RWS7 RWS6 RWS5 RWS4 RWS3 RWS2 RWS1 RWS0
15:8 RWS15 RWS14 RWS13 RWS12 RWS11 RWS10 RWS9 RWS8
23:16 RWS23 RWS22 RWS21 RWS20 RWS19 RWS18 RWS17 RWS16
31:24                
0x34 XDMAC_GRWR
7:0 RWR7 RWR6 RWR5 RWR4 RWR3 RWR2 RWR1 RWR0
15:8 RWR15 RWR14 RWR13 RWR12 RWR11 RWR10 RWR9 RWR8
23:16 RWR23 RWR22 RWR21 RWR20 RWR19 RWR18 RWR17 RWR16
31:24

----- datasheet p461 -----
[[page 461]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 461
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x38 XDMAC_GSWR
7:0 SWREQ7 SWREQ6 SWREQ5 SWREQ4 SWREQ3 SWREQ2 SWREQ1 SWREQ0
15:8 SWREQ15 SWREQ14 SWREQ13 SWREQ12 SWREQ11 SWREQ10 SWREQ9 SWREQ8
23:16 SWREQ23 SWREQ22 SWREQ21 SWREQ20 SWREQ19 SWREQ18 SWREQ17 SWREQ16
31:24                
0x3C XDMAC_GSWS
7:0 SWRS7 SWRS6 SWRS5 SWRS4 SWRS3 SWRS2 SWRS1 SWRS0
15:8 SWRS15 SWRS14 SWRS13 SWRS12 SWRS11 SWRS10 SWRS9 SWRS8
23:16 SWRS23 SWRS22 SWRS21 SWRS20 SWRS19 SWRS18 SWRS17 SWRS16
31:24                
0x40 XDMAC_GSWF
7:0 SWF7 SWF6 SWF5 SWF4 SWF3 SWF2 SWF1 SWF0
15:8 SWF15 SWF14 SWF13 SWF12 SWF11 SWF10 SWF9 SWF8
23:16 SWF23 SWF22 SWF21 SWF20 SWF19 SWF18 SWF17 SWF16
31:24                
0x44
...
0x4F
Reserved                  
0x50 XDMAC_CIE0
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x54 XDMAC_CID0
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x58 XDMAC_CIM0
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x5C XDMAC_CIS0
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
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

----- datasheet p462 -----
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
0x88
...
0x8F
Reserved                  
0x90 XDMAC_CIE1
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x94 XDMAC_CID1
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x98 XDMAC_CIM1
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x9C XDMAC_CIS1
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0xA0 XDMAC_CSA1
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0xA4 XDMAC_CDA1
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0xA8 XDMAC_CNDA1
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0xAC XDMAC_CNDC1
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0xB0 XDMAC_CUBC1
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0xB4 XDMAC_CBC1
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0xB8 XDMAC_CC1
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p463 -----
[[page 463]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 463
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0xBC XDMAC_CDS_MSP1
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0xC0 XDMAC_CSUS1
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0xC4 XDMAC_CDUS1
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0xC8
...
0xCF
Reserved                  
0xD0 XDMAC_CIE2
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0xD4 XDMAC_CID2
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0xD8 XDMAC_CIM2
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0xDC XDMAC_CIS2
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0xE0 XDMAC_CSA2
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0xE4 XDMAC_CDA2
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0xE8 XDMAC_CNDA2
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0xEC XDMAC_CNDC2
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0xF0 XDMAC_CUBC2
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0xF4 XDMAC_CBC2
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0xF8 XDMAC_CC2
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p464 -----
[[page 464]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 464
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0xFC XDMAC_CDS_MSP2
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0100 XDMAC_CSUS2
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0104 XDMAC_CDUS2
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0108
...
0x010F
Reserved                  
0x0110 XDMAC_CIE3
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0114 XDMAC_CID3
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0118 XDMAC_CIM3
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x011C XDMAC_CIS3
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0120 XDMAC_CSA3
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0124 XDMAC_CDA3
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0128 XDMAC_CNDA3
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x012C XDMAC_CNDC3
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0130 XDMAC_CUBC3
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0134 XDMAC_CBC3
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0138 XDMAC_CC3
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p465 -----
[[page 465]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 465
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x013C XDMAC_CDS_MSP3
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0140 XDMAC_CSUS3
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0144 XDMAC_CDUS3
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0148
...
0x014F
Reserved                  
0x0150 XDMAC_CIE4
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0154 XDMAC_CID4
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0158 XDMAC_CIM4
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x015C XDMAC_CIS4
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0160 XDMAC_CSA4
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0164 XDMAC_CDA4
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0168 XDMAC_CNDA4
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x016C XDMAC_CNDC4
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0170 XDMAC_CUBC4
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0174 XDMAC_CBC4
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0178 XDMAC_CC4
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p466 -----
[[page 466]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 466
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x017C XDMAC_CDS_MSP4
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0180 XDMAC_CSUS4
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0184 XDMAC_CDUS4
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0188
...
0x018F
Reserved                  
0x0190 XDMAC_CIE5
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0194 XDMAC_CID5
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0198 XDMAC_CIM5
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x019C XDMAC_CIS5
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x01A0 XDMAC_CSA5
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x01A4 XDMAC_CDA5
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x01A8 XDMAC_CNDA5
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x01AC XDMAC_CNDC5
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x01B0 XDMAC_CUBC5
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x01B4 XDMAC_CBC5
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x01B8 XDMAC_CC5
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p467 -----
[[page 467]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 467
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x01BC XDMAC_CDS_MSP5
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x01C0 XDMAC_CSUS5
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x01C4 XDMAC_CDUS5
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x01C8
...
0x01CF
Reserved                  
0x01D0 XDMAC_CIE6
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x01D4 XDMAC_CID6
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x01D8 XDMAC_CIM6
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x01DC XDMAC_CIS6
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x01E0 XDMAC_CSA6
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x01E4 XDMAC_CDA6
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x01E8 XDMAC_CNDA6
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x01EC XDMAC_CNDC6
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x01F0 XDMAC_CUBC6
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x01F4 XDMAC_CBC6
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x01F8 XDMAC_CC6
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p468 -----
[[page 468]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 468
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x01FC XDMAC_CDS_MSP6
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0200 XDMAC_CSUS6
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0204 XDMAC_CDUS6
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0208
...
0x020F
Reserved                  
0x0210 XDMAC_CIE7
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0214 XDMAC_CID7
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0218 XDMAC_CIM7
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x021C XDMAC_CIS7
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0220 XDMAC_CSA7
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0224 XDMAC_CDA7
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0228 XDMAC_CNDA7
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x022C XDMAC_CNDC7
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0230 XDMAC_CUBC7
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0234 XDMAC_CBC7
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0238 XDMAC_CC7
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p469 -----
[[page 469]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 469
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x023C XDMAC_CDS_MSP7
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0240 XDMAC_CSUS7
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0244 XDMAC_CDUS7
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0248
...
0x024F
Reserved                  
0x0250 XDMAC_CIE8
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0254 XDMAC_CID8
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0258 XDMAC_CIM8
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x025C XDMAC_CIS8
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0260 XDMAC_CSA8
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0264 XDMAC_CDA8
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0268 XDMAC_CNDA8
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x026C XDMAC_CNDC8
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0270 XDMAC_CUBC8
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0274 XDMAC_CBC8
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0278 XDMAC_CC8
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p470 -----
[[page 470]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 470
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x027C XDMAC_CDS_MSP8
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0280 XDMAC_CSUS8
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0284 XDMAC_CDUS8
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0288
...
0x028F
Reserved                  
0x0290 XDMAC_CIE9
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0294 XDMAC_CID9
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0298 XDMAC_CIM9
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x029C XDMAC_CIS9
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x02A0 XDMAC_CSA9
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x02A4 XDMAC_CDA9
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x02A8 XDMAC_CNDA9
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x02AC XDMAC_CNDC9
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x02B0 XDMAC_CUBC9
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x02B4 XDMAC_CBC9
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x02B8 XDMAC_CC9
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p471 -----
[[page 471]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 471
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x02BC XDMAC_CDS_MSP9
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x02C0 XDMAC_CSUS9
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x02C4 XDMAC_CDUS9
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x02C8
...
0x02CF
Reserved                  
0x02D0 XDMAC_CIE10
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x02D4 XDMAC_CID10
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x02D8 XDMAC_CIM10
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x02DC XDMAC_CIS10
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x02E0 XDMAC_CSA10
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x02E4 XDMAC_CDA10
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x02E8 XDMAC_CNDA10
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x02EC XDMAC_CNDC10
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x02F0 XDMAC_CUBC10
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x02F4 XDMAC_CBC10
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x02F8 XDMAC_CC10
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p472 -----
[[page 472]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 472
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x02FC XDMAC_CDS_MSP1
0
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0300 XDMAC_CSUS10
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0304 XDMAC_CDUS10
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0308
...
0x030F
Reserved                  
0x0310 XDMAC_CIE11
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0314 XDMAC_CID11
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0318 XDMAC_CIM11
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x031C XDMAC_CIS11
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0320 XDMAC_CSA11
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0324 XDMAC_CDA11
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0328 XDMAC_CNDA11
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x032C XDMAC_CNDC11
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0330 XDMAC_CUBC11
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0334 XDMAC_CBC11
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0338 XDMAC_CC11
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p473 -----
[[page 473]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 473
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x033C XDMAC_CDS_MSP1
1
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0340 XDMAC_CSUS11
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0344 XDMAC_CDUS11
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0348
...
0x034F
Reserved                  
0x0350 XDMAC_CIE12
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0354 XDMAC_CID12
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0358 XDMAC_CIM12
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x035C XDMAC_CIS12
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0360 XDMAC_CSA12
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0364 XDMAC_CDA12
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0368 XDMAC_CNDA12
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x036C XDMAC_CNDC12
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0370 XDMAC_CUBC12
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0374 XDMAC_CBC12
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0378 XDMAC_CC12
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p474 -----
[[page 474]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 474
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x037C XDMAC_CDS_MSP1
2
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0380 XDMAC_CSUS12
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0384 XDMAC_CDUS12
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0388
...
0x038F
Reserved                  
0x0390 XDMAC_CIE13
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0394 XDMAC_CID13
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0398 XDMAC_CIM13
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x039C XDMAC_CIS13
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x03A0 XDMAC_CSA13
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x03A4 XDMAC_CDA13
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x03A8 XDMAC_CNDA13
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x03AC XDMAC_CNDC13
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x03B0 XDMAC_CUBC13
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x03B4 XDMAC_CBC13
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x03B8 XDMAC_CC13
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p475 -----
[[page 475]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 475
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x03BC XDMAC_CDS_MSP1
3
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x03C0 XDMAC_CSUS13
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x03C4 XDMAC_CDUS13
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x03C8
...
0x03CF
Reserved                  
0x03D0 XDMAC_CIE14
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x03D4 XDMAC_CID14
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x03D8 XDMAC_CIM14
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x03DC XDMAC_CIS14
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x03E0 XDMAC_CSA14
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x03E4 XDMAC_CDA14
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x03E8 XDMAC_CNDA14
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x03EC XDMAC_CNDC14
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x03F0 XDMAC_CUBC14
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x03F4 XDMAC_CBC14
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x03F8 XDMAC_CC14
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p476 -----
[[page 476]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 476
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x03FC XDMAC_CDS_MSP1
4
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0400 XDMAC_CSUS14
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0404 XDMAC_CDUS14
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0408
...
0x040F
Reserved                  
0x0410 XDMAC_CIE15
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0414 XDMAC_CID15
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0418 XDMAC_CIM15
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x041C XDMAC_CIS15
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0420 XDMAC_CSA15
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0424 XDMAC_CDA15
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0428 XDMAC_CNDA15
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x042C XDMAC_CNDC15
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0430 XDMAC_CUBC15
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0434 XDMAC_CBC15
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0438 XDMAC_CC15
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p477 -----
[[page 477]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 477
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x043C XDMAC_CDS_MSP1
5
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0440 XDMAC_CSUS15
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0444 XDMAC_CDUS15
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0448
...
0x044F
Reserved                  
0x0450 XDMAC_CIE16
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0454 XDMAC_CID16
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0458 XDMAC_CIM16
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x045C XDMAC_CIS16
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0460 XDMAC_CSA16
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0464 XDMAC_CDA16
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0468 XDMAC_CNDA16
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x046C XDMAC_CNDC16
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0470 XDMAC_CUBC16
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0474 XDMAC_CBC16
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0478 XDMAC_CC16
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p478 -----
[[page 478]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 478
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x047C XDMAC_CDS_MSP1
6
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0480 XDMAC_CSUS16
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0484 XDMAC_CDUS16
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0488
...
0x048F
Reserved                  
0x0490 XDMAC_CIE17
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0494 XDMAC_CID17
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0498 XDMAC_CIM17
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x049C XDMAC_CIS17
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x04A0 XDMAC_CSA17
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x04A4 XDMAC_CDA17
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x04A8 XDMAC_CNDA17
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x04AC XDMAC_CNDC17
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x04B0 XDMAC_CUBC17
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x04B4 XDMAC_CBC17
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x04B8 XDMAC_CC17
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p479 -----
[[page 479]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 479
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x04BC XDMAC_CDS_MSP1
7
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x04C0 XDMAC_CSUS17
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x04C4 XDMAC_CDUS17
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x04C8
...
0x04CF
Reserved                  
0x04D0 XDMAC_CIE18
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x04D4 XDMAC_CID18
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x04D8 XDMAC_CIM18
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x04DC XDMAC_CIS18
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x04E0 XDMAC_CSA18
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x04E4 XDMAC_CDA18
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x04E8 XDMAC_CNDA18
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x04EC XDMAC_CNDC18
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x04F0 XDMAC_CUBC18
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x04F4 XDMAC_CBC18
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x04F8 XDMAC_CC18
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p480 -----
[[page 480]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 480
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x04FC XDMAC_CDS_MSP1
8
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0500 XDMAC_CSUS18
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0504 XDMAC_CDUS18
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0508
...
0x050F
Reserved                  
0x0510 XDMAC_CIE19
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0514 XDMAC_CID19
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0518 XDMAC_CIM19
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x051C XDMAC_CIS19
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0520 XDMAC_CSA19
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0524 XDMAC_CDA19
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0528 XDMAC_CNDA19
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x052C XDMAC_CNDC19
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0530 XDMAC_CUBC19
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0534 XDMAC_CBC19
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0538 XDMAC_CC19
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p481 -----
[[page 481]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 481
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x053C XDMAC_CDS_MSP1
9
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0540 XDMAC_CSUS19
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0544 XDMAC_CDUS19
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0548
...
0x054F
Reserved                  
0x0550 XDMAC_CIE20
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0554 XDMAC_CID20
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0558 XDMAC_CIM20
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x055C XDMAC_CIS20
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0560 XDMAC_CSA20
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0564 XDMAC_CDA20
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0568 XDMAC_CNDA20
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x056C XDMAC_CNDC20
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0570 XDMAC_CUBC20
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0574 XDMAC_CBC20
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0578 XDMAC_CC20
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p482 -----
[[page 482]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 482
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x057C XDMAC_CDS_MSP2
0
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0580 XDMAC_CSUS20
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0584 XDMAC_CDUS20
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0588
...
0x058F
Reserved                  
0x0590 XDMAC_CIE21
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0594 XDMAC_CID21
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0598 XDMAC_CIM21
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x059C XDMAC_CIS21
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x05A0 XDMAC_CSA21
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x05A4 XDMAC_CDA21
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x05A8 XDMAC_CNDA21
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x05AC XDMAC_CNDC21
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x05B0 XDMAC_CUBC21
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x05B4 XDMAC_CBC21
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x05B8 XDMAC_CC21
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p483 -----
[[page 483]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 483
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x05BC XDMAC_CDS_MSP2
1
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x05C0 XDMAC_CSUS21
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x05C4 XDMAC_CDUS21
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x05C8
...
0x05CF
Reserved                  
0x05D0 XDMAC_CIE22
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x05D4 XDMAC_CID22
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x05D8 XDMAC_CIM22
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x05DC XDMAC_CIS22
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x05E0 XDMAC_CSA22
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x05E4 XDMAC_CDA22
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x05E8 XDMAC_CNDA22
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x05EC XDMAC_CNDC22
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x05F0 XDMAC_CUBC22
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x05F4 XDMAC_CBC22
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x05F8 XDMAC_CC22
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p484 -----
[[page 484]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 484
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x05FC XDMAC_CDS_MSP2
2
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0600 XDMAC_CSUS22
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0604 XDMAC_CDUS22
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24                
0x0608
...
0x060F
Reserved                  
0x0610 XDMAC_CIE23
7:0   ROIE WBIE RBIE FIE DIE LIE BIE
15:8                
23:16                
31:24                
0x0614 XDMAC_CID23
7:0   ROID WBEID RBEID FID DID LID BID
15:8                
23:16                
31:24                
0x0618 XDMAC_CIM23
7:0   ROIM WBEIM RBEIM FIM DIM LIM BIM
15:8                
23:16                
31:24                
0x061C XDMAC_CIS23
7:0   ROIS WBEIS RBEIS FIS DIS LIS BIS
15:8                
23:16                
31:24                
0x0620 XDMAC_CSA23
7:0 SA[7:0]
15:8 SA[15:8]
23:16 SA[23:16]
31:24 SA[31:24]
0x0624 XDMAC_CDA23
7:0 DA[7:0]
15:8 DA[15:8]
23:16 DA[23:16]
31:24 DA[31:24]
0x0628 XDMAC_CNDA23
7:0 NDA[5:0]   NDAIF
15:8 NDA[13:6]
23:16 NDA[21:14]
31:24 NDA[29:22]
0x062C XDMAC_CNDC23
7:0       NDVIEW[1:0] NDDUP NDSUP NDE
15:8                
23:16                
31:24                
0x0630 XDMAC_CUBC23
7:0 UBLEN[7:0]
15:8 UBLEN[15:8]
23:16 UBLEN[23:16]
31:24                
0x0634 XDMAC_CBC23
7:0 BLEN[7:0]
15:8         BLEN[11:8]
23:16                
31:24                
0x0638 XDMAC_CC23
7:0 MEMSET SWREQ   DSYNC   MBSIZE[1:0] TYPE
15:8   DIF SIF DWIDTH[1:0] CSIZE[2:0]
23:16 WRIP RDIP INITD   DAM[1:0] SAM[1:0]
31:24   PERID[6:0]

----- datasheet p485 -----
[[page 485]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 485
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x063C XDMAC_CDS_MSP2
3
7:0 SDS_MSP[7:0]
15:8 SDS_MSP[15:8]
23:16 DDS_MSP[7:0]
31:24 DDS_MSP[15:8]
0x0640 XDMAC_CSUS23
7:0 SUBS[7:0]
15:8 SUBS[15:8]
23:16 SUBS[23:16]
31:24                
0x0644 XDMAC_CDUS23
7:0 DUBS[7:0]
15:8 DUBS[15:8]
23:16 DUBS[23:16]
31:24

----- datasheet p486 -----
[[page 486]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 486
35.9.1. XDMAC Global Type Register
Name:  XDMAC_GTYPE
Offset:  0x00
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
    NB_REQ[6:0]  
Access  R R R R R R R  
Reset  0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  FIFO_SZ[10:3]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  FIFO_SZ[2:0] NB_CH[4:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 22:16 – NB_REQ[6:0] Number of Peripheral Requests Minus One
Bits 15:5 – FIFO_SZ[10:0] Number of Bytes
Bits 4:0 – NB_CH[4:0] Number of Channels Minus One

----- datasheet p487 -----
[[page 487]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 487
35.9.2. XDMAC Global Configuration Register
Name:  XDMAC_GCFG
Offset:  0x04
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
                BXKBEN  
Access  R/W  
Reset  0  
Bit  7 6 5 4 3 2 1 0  
          CGDISIF CGDISFIFO CGDISPIPE CGDISREG  
Access  R/W R/W R/W R/W  
Reset  0 0 0 0  
Bit 8 – BXKBEN Boundary X Kilobyte Enable
Value Description
0 The 1 Kbyte boundary is used.
1 The controller does not meet the AHB specification.
Bit 3 – CGDISIF Bus Interface Clock Gating Disable
Value Description
0 The automatic clock gating is enabled for the system bus interface.
1 The automatic clock gating is disabled for the system bus interface.
Bit 2 – CGDISFIFO FIFO Clock Gating Disable
Value Description
0 The automatic clock gating is enabled for the main FIFO.
1 The automatic clock gating is disabled for the main FIFO.
Bit 1 – CGDISPIPE Pipeline Clock Gating Disable
Value Description
0 The automatic clock gating is enabled for the main pipeline.
1 The automatic clock gating is disabled for the main pipeline.
Bit 0 – CGDISREG Configuration Registers Clock Gating Disable
Value Description
0 The automatic clock gating is enabled for the configuration registers.

----- datasheet p488 -----
[[page 488]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 488
Value Description
1 The automatic clock gating is disabled for the configuration registers.

----- datasheet p489 -----
[[page 489]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 489
35.9.3. XDMAC Global Weighted Arbiter Configuration Register
Name:  XDMAC_GWAC
Offset:  0x08
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
  PW3[3:0] PW2[3:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  PW1[3:0] PW0[3:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 15:12 – PW3[3:0] Pool Weight 3
This field indicates the weight of pool 3 in the arbitration scheme of the DMA scheduler.
Bits 11:8 – PW2[3:0] Pool Weight 2
This field indicates the weight of pool 2 in the arbitration scheme of the DMA scheduler.
Bits 7:4 – PW1[3:0] Pool Weight 1
This field indicates the weight of pool 1 in the arbitration scheme of the DMA scheduler.
Bits 3:0 – PW0[3:0] Pool Weight 0
This field indicates the weight of pool 0 in the arbitration scheme of the DMA scheduler.

----- datasheet p490 -----
[[page 490]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 490
35.9.4. XDMAC Global Interrupt Enable Register
Name:  XDMAC_GIE
Offset:  0x0C
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  IE23 IE22 IE21 IE20 IE19 IE18 IE17 IE16  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  15 14 13 12 11 10 9 8  
  IE15 IE14 IE13 IE12 IE11 IE10 IE9 IE8  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  7 6 5 4 3 2 1 0  
  IE7 IE6 IE5 IE4 IE3 IE2 IE1 IE0  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – IE XDMAC Channel x
Interrupt Enable
Value Description
0 This bit has no effect. The Channel x Interrupt Mask bit (XDMAC_GIM.IMx) is not modified.
1 The corresponding mask bit is set. The XDMAC Channel x Interrupt Status register (XDMAC_GIS) can generate
an interrupt.

----- datasheet p491 -----
[[page 491]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 491
35.9.5. XDMAC Global Interrupt Disable Register
Name:  XDMAC_GID
Offset:  0x10
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  ID23 ID22 ID21 ID20 ID19 ID18 ID17 ID16  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  15 14 13 12 11 10 9 8  
  ID15 ID14 ID13 ID12 ID11 ID10 ID9 ID8  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  7 6 5 4 3 2 1 0  
  ID7 ID6 ID5 ID4 ID3 ID2 ID1 ID0  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – ID XDMAC Channel x
Interrupt Disable
Value Description
0 This bit has no effect. The Channel x Interrupt Mask bit (XDMAC_GIM.IMx) is not modified.
1 The corresponding mask bit is reset. The Channel x Interrupt Status register interrupt (XDMAC_GIS) is masked.

----- datasheet p492 -----
[[page 492]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 492
35.9.6. XDMAC Global Interrupt Mask Register
Name:  XDMAC_GIM
Offset:  0x14
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  IM23 IM22 IM21 IM20 IM19 IM18 IM17 IM16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  IM15 IM14 IM13 IM12 IM11 IM10 IM9 IM8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  IM7 IM6 IM5 IM4 IM3 IM2 IM1 IM0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – IM XDMAC Channel x
Interrupt Mask
Value Description
0 This bit indicates that the channel x interrupt source is masked. The interrupt line is not raised.
1 This bit indicates that the channel x interrupt source is unmasked.

----- datasheet p493 -----
[[page 493]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 493
35.9.7. XDMAC Global Interrupt Status Register
Name:  XDMAC_GIS
Offset:  0x18
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  IS23 IS22 IS21 IS20 IS19 IS18 IS17 IS16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  IS15 IS14 IS13 IS12 IS11 IS10 IS9 IS8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  IS7 IS6 IS5 IS4 IS3 IS2 IS1 IS0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – IS XDMAC Channel x
Interrupt Status
Value Description
0 This bit indicates that either the interrupt source is masked at the channel level or no interrupt is pending for
channel x.
1 This bit indicates that an interrupt is pending for the channel x.

----- datasheet p494 -----
[[page 494]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 494
35.9.8. XDMAC Global Channel Enable Register
Name:  XDMAC_GE
Offset:  0x1C
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  EN23 EN22 EN21 EN20 EN19 EN18 EN17 EN16  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  15 14 13 12 11 10 9 8  
  EN15 EN14 EN13 EN12 EN11 EN10 EN9 EN8  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  7 6 5 4 3 2 1 0  
  EN7 EN6 EN5 EN4 EN3 EN2 EN1 EN0  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – EN XDMAC Channel x
Enable
Value Description
0 This bit has no effect.
1 Enables channel n. This operation is permitted if the Channel x Status bit (XDMAC_GS.STx) was read as '0'.

----- datasheet p495 -----
[[page 495]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 495
35.9.9. XDMAC Global Channel Disable Register
Name:  XDMAC_GD
Offset:  0x20
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  DI23 DI22 DI21 DI20 DI19 DI18 DI17 DI16  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  15 14 13 12 11 10 9 8  
  DI15 DI14 DI13 DI12 DI11 DI10 DI9 DI8  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  7 6 5 4 3 2 1 0  
  DI7 DI6 DI5 DI4 DI3 DI2 DI1 DI0  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – DI XDMAC Channel x
Disable
Value Description
0 This bit has no effect.
1 Disables channel x.

----- datasheet p496 -----
[[page 496]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 496
35.9.10. XDMAC Global Channel Status Register
Name:  XDMAC_GS
Offset:  0x24
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  ST23 ST22 ST21 ST20 ST19 ST18 ST17 ST16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  ST15 ST14 ST13 ST12 ST11 ST10 ST9 ST8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  ST7 ST6 ST5 ST4 ST3 ST2 ST1 ST0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – ST XDMAC Channel x Status
Value Description
0 This bit indicates that the channel x is disabled.
1 This bit indicates that the channel x is enabled. If a channel disable request is issued, this bit remains asserted
until pending transaction is completed.

----- datasheet p497 -----
[[page 497]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 497
35.9.11. XDMAC Global Channel Read Suspend Register
Name:  XDMAC_GRS
Offset:  0x28
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  RS23 RS22 RS21 RS20 RS19 RS18 RS17 RS16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  RS15 RS14 RS13 RS12 RS11 RS10 RS9 RS8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  RS7 RS6 RS5 RS4 RS3 RS2 RS1 RS0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – RSx XDMAC Channel x Read
Suspend
Value Description
0 The read channel is not suspended.
1 The source requests for channel n are no longer serviced by the system scheduler.

----- datasheet p498 -----
[[page 498]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 498
35.9.12. XDMAC Global Channel Write Suspend Register
Name:  XDMAC_GWS
Offset:  0x2C
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  WS23 WS22 WS21 WS20 WS19 WS18 WS17 WS16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  WS15 WS14 WS13 WS12 WS11 WS10 WS9 WS8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  WS7 WS6 WS5 WS4 WS3 WS2 WS1 WS0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – WSx XDMAC Channel x
Write Suspend
Value Description
0 The write channel is not suspended.
1 Destination requests are no longer routed to the scheduler.

----- datasheet p499 -----
[[page 499]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 499
35.9.13. XDMAC Global Channel Read Write Suspend Register
Name:  XDMAC_GRWS
Offset:  0x30
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  RWS23 RWS22 RWS21 RWS20 RWS19 RWS18 RWS17 RWS16  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  15 14 13 12 11 10 9 8  
  RWS15 RWS14 RWS13 RWS12 RWS11 RWS10 RWS9 RWS8  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  7 6 5 4 3 2 1 0  
  RWS7 RWS6 RWS5 RWS4 RWS3 RWS2 RWS1 RWS0  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – RWSx XDMAC Channel x
Read Write Suspend
Value Description
0 No effect.
1 Read and write requests are suspended.

----- datasheet p500 -----
[[page 500]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 500
35.9.14. XDMAC Global Channel Read Write Resume Register
Name:  XDMAC_GRWR
Offset:  0x34
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  RWR23 RWR22 RWR21 RWR20 RWR19 RWR18 RWR17 RWR16  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  15 14 13 12 11 10 9 8  
  RWR15 RWR14 RWR13 RWR12 RWR11 RWR10 RWR9 RWR8  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  7 6 5 4 3 2 1 0  
  RWR7 RWR6 RWR5 RWR4 RWR3 RWR2 RWR1 RWR0  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – RWRx XDMAC Channel x
Read Write Resume
Value Description
0 No effect.
1 Read and write requests are serviced.

----- datasheet p501 -----
[[page 501]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 501
35.9.15. XDMAC Global Channel Software Request Register
Name:  XDMAC_GSWR
Offset:  0x38
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  SWREQ23 SWREQ22 SWREQ21 SWREQ20 SWREQ19 SWREQ18 SWREQ17 SWREQ16  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  15 14 13 12 11 10 9 8  
  SWREQ15 SWREQ14 SWREQ13 SWREQ12 SWREQ11 SWREQ10 SWREQ9 SWREQ8  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  7 6 5 4 3 2 1 0  
  SWREQ7 SWREQ6 SWREQ5 SWREQ4 SWREQ3 SWREQ2 SWREQ1 SWREQ0  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – SWREQ XDMAC Channel x
Software Request
Value Description
0 No effect.
1 Requests a DMA transfer for channel x.

----- datasheet p502 -----
[[page 502]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 502
35.9.16. XDMAC Global Channel Software Request Status Register
Name:  XDMAC_GSWS
Offset:  0x3C
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  SWRS23 SWRS22 SWRS21 SWRS20 SWRS19 SWRS18 SWRS17 SWRS16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  SWRS15 SWRS14 SWRS13 SWRS12 SWRS11 SWRS10 SWRS9 SWRS8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  SWRS7 SWRS6 SWRS5 SWRS4 SWRS3 SWRS2 SWRS1 SWRS0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – SWRS XDMAC Channel x
Software Request Status
Value Description
0 Channel x source request is serviced.
1 Channel x source request is pending.

----- datasheet p503 -----
[[page 503]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 503
35.9.17. XDMAC Global Channel Software Flush Request Register
Name:  XDMAC_GSWF
Offset:  0x40
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  SWF23 SWF22 SWF21 SWF20 SWF19 SWF18 SWF17 SWF16  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  15 14 13 12 11 10 9 8  
  SWF15 SWF14 SWF13 SWF12 SWF11 SWF10 SWF9 SWF8  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  7 6 5 4 3 2 1 0  
  SWF7 SWF6 SWF5 SWF4 SWF3 SWF2 SWF1 SWF0  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 – SWFx XDMAC Channel x
Software Flush Request
Value Description
0 No effect.
1 Requests a DMA transfer flush for channel x. This bit is only relevant when the transfer is source peripheral
synchronized.

----- datasheet p504 -----
[[page 504]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 504
35.9.18. XDMAC Channel n Interrupt Enable Register [x=0..23]
Name:  XDMAC_CIE
Offset:  0x50 + n*0x40 [n=0..23]
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
                   
Access   
Reset   
Bit  7 6 5 4 3 2 1 0  
    ROIE WBIE RBIE FIE DIE LIE BIE  
Access  W W W W W W W  
Reset  – – – – – – –  
Bit 6 – ROIE Request Overflow Error Interrupt Enable Bit
Value Description
0 No effect.
1 Enables request overflow error interrupt.
Bit 5 – WBIE Write Bus Error Interrupt Enable Bit
Value Description
0 No effect.
1 Enables write bus error interrupt.
Bit 4 – RBIE Read Bus Error Interrupt Enable Bit
Value Description
0 No effect.
1 Enables read bus error interrupt.
Bit 3 – FIE End of Flush Interrupt Enable Bit
Value Description
0 No effect.
1 Enables end of flush interrupt.
Bit 2 – DIE End of Disable Interrupt Enable Bit
Value Description
0 No effect.
1 Enables end of disable interrupt.

----- datasheet p505 -----
[[page 505]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 505
Bit 1 – LIE End of Linked List Interrupt Enable Bit
Value Description
0 No effect.
1 Enables end of linked list interrupt.
Bit 0 – BIE End of Block Interrupt Enable Bit
Value Description
0 No effect.
1 Enables end of block interrupt.

----- datasheet p506 -----
[[page 506]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 506
35.9.19. XDMAC Channel n Interrupt Disable Register [n = 0..23]
Name:  XDMAC_CID
Offset:  0x54 + n*0x40 [n=0..23]
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
                   
Access   
Reset   
Bit  7 6 5 4 3 2 1 0  
    ROID WBEID RBEID FID DID LID BID  
Access  W W W W W W W  
Reset  – – – – – – –  
Bit 6 – ROID Request Overflow Error Interrupt Disable Bit
Value Description
0 No effect.
1 Disables request overflow error interrupt.
Bit 5 – WBEID Write Bus Error Interrupt Disable Bit
Value Description
0 No effect.
1 Disables bus error interrupt.
Bit 4 – RBEID Read Bus Error Interrupt Disable Bit
Value Description
0 No effect.
1 Disables bus error interrupt.
Bit 3 – FID End of Flush Interrupt Disable Bit
Value Description
0 No effect.
1 Disables end of flush interrupt.
Bit 2 – DID End of Disable Interrupt Disable Bit
Value Description
0 No effect.
1 Disables end of disable interrupt.

----- datasheet p507 -----
[[page 507]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 507
Bit 1 – LID End of Linked List Interrupt Disable Bit
Value Description
0 No effect.
1 Disables end of linked list interrupt.
Bit 0 – BID End of Block Interrupt Disable Bit
Value Description
0 No effect.
1 Disables end of block interrupt.

----- datasheet p508 -----
[[page 508]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 508
35.9.20. XDMAC Channel n Interrupt Mask Register [n = 0..23]
Name:  XDMAC_CIM
Offset:  0x58 + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
                   
Access   
Reset   
Bit  7 6 5 4 3 2 1 0  
    ROIM WBEIM RBEIM FIM DIM LIM BIM  
Access  R R R R R R R  
Reset  0 0 0 0 0 0 0  
Bit 6 – ROIM Request Overflow Error Interrupt Mask Bit
Value Description
0 Request overflow interrupt is masked.
1 Request overflow interrupt is activated.
Bit 5 – WBEIM Write Bus Error Interrupt Mask Bit
Value Description
0 Bus error interrupt is masked.
1 Bus error interrupt is activated.
Bit 4 – RBEIM Read Bus Error Interrupt Mask Bit
Value Description
0 Bus error interrupt is masked.
1 Bus error interrupt is activated.
Bit 3 – FIM End of Flush Interrupt Mask Bit
Value Description
0 End of flush interrupt is masked.
1 End of flush interrupt is activated.
Bit 2 – DIM End of Disable Interrupt Mask Bit
Value Description
0 End of disable interrupt is masked.
1 End of disable interrupt is activated.

----- datasheet p509 -----
[[page 509]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 509
Bit 1 – LIM End of Linked List Interrupt Mask Bit
Value Description
0 End of linked list interrupt is masked.
1 End of linked list interrupt is activated.
Bit 0 – BIM End of Block Interrupt Mask Bit
Value Description
0 Block interrupt is masked.
1 Block interrupt is activated.

----- datasheet p510 -----
[[page 510]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 510
35.9.21. XDMAC Channel n Interrupt Status Register [n = 0..23]
Name:  XDMAC_CIS
Offset:  0x5C + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
                   
Access   
Reset   
Bit  7 6 5 4 3 2 1 0  
    ROIS WBEIS RBEIS FIS DIS LIS BIS  
Access  R R R R R R R  
Reset  0 0 0 0 0 0 0  
Bit 6 – ROIS Request Overflow Error Interrupt Status Bit
Value Description
0 Overflow condition has not occurred.
1 Overflow condition has occurred at least once. (This information is only relevant for peripheral synchronized
transfers.)
Bit 5 – WBEIS Write Bus Error Interrupt Status Bit
Value Description
0 Write bus error condition has not occurred.
1 At least one bus error has been detected in a write access since the last read of the Status register.
Bit 4 – RBEIS Read Bus Error Interrupt Status Bit
Value Description
0 Read bus error condition has not occurred.
1 At least one bus error has been detected in a read access since the last read of the Status register.
Bit 3 – FIS End of Flush Interrupt Status Bit
Value Description
0 End of flush condition has not occurred.
1 End of flush condition has occurred since the last read of the Status register.
Bit 2 – DIS End of Disable Interrupt Status Bit
Value Description
0 End of disable condition has not occurred.

----- datasheet p511 -----
[[page 511]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 511
Value Description
1 End of disable condition has occurred since the last read of the Status register.
Bit 1 – LIS End of Linked List Interrupt Status Bit
Value Description
0 End of linked list condition has not occurred.
1 End of linked list condition has occurred since the last read of the Status register.
Bit 0 – BIS End of Block Interrupt Status Bit
Value Description
0 End of block interrupt has not occurred.
1 End of block interrupt has occurred since the last read of the Status register.

----- datasheet p512 -----
[[page 512]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 512
35.9.22. XDMAC Channel n Source Address Register [n = 0..23]
Name:  XDMAC_CSA
Offset:  0x60 + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  SA[31:24]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  SA[23:16]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  SA[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  SA[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 31:0 – SA[31:0] Channel x Source Address
Program this register with the source address of the DMA transfer.
A configuration error is generated when this address is not aligned with the transfer data size.

----- datasheet p513 -----
[[page 513]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 513
35.9.23. XDMAC Channel n Destination Address Register [n = 0..23]
Name:  XDMAC_CDA
Offset:  0x64 + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  DA[31:24]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  DA[23:16]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  DA[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  DA[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 31:0 – DA[31:0] Channel x Destination Address
Program this register with the destination address of the DMA transfer.
A configuration error is generated when this address is not aligned with the transfer data size.

----- datasheet p514 -----
[[page 514]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 514
35.9.24. XDMAC Channel n Next Descriptor Address Register [n = 0..23]
Name:  XDMAC_CNDA
Offset:  0x68 + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  NDA[29:22]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  NDA[21:14]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  NDA[13:6]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  NDA[5:0]   NDAIF  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bits 31:2 – NDA[29:0] Channel x Next Descriptor Address
The 30-bit width of the NDA field represents the next descriptor address range 31:2. The descriptor
is word-aligned and the two least significant register bits 1:0 are ignored.
Bit 0 – NDAIF Channel x Next Descriptor Interface
Value Description
0 The channel descriptor is retrieved through system interface 0.
1 The channel descriptor is retrieved through system interface 1.

----- datasheet p515 -----
[[page 515]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 515
35.9.25. XDMAC Channel n Next Descriptor Control Register [n = 0..23]
Name:  XDMAC_CNDC
Offset:  0x6C + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
                   
Access   
Reset   
Bit  7 6 5 4 3 2 1 0  
        NDVIEW[1:0] NDDUP NDSUP NDE  
Access  R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0  
Bits 4:3 – NDVIEW[1:0] Channel x Next Descriptor View
Value Name Description
0 NDV0 Next Descriptor View 0
1 NDV1 Next Descriptor View 1
2 NDV2 Next Descriptor View 2
3 NDV3 Next Descriptor View 3
Bit 2 – NDDUP Channel x Next Descriptor Destination Update
0 (DST_PARAMS_UNCHANGED): Destination parameters remain unchanged.
1 (DST_PARAMS_UPDATED): Destination parameters are updated when the descriptor is retrieved.
Bit 1 – NDSUP Channel x Next Descriptor Source Update
0 (SRC_PARAMS_UNCHANGED): Source parameters remain unchanged.
1 (SRC_PARAMS_UPDATED): Source parameters are updated when the descriptor is retrieved.
Bit 0 – NDE Channel x Next Descriptor Enable
0 (DSCR_FETCH_DIS): Descriptor fetch is disabled.
1 (DSCR_FETCH_EN): Descriptor fetch is enabled.

----- datasheet p516 -----
[[page 516]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 516
35.9.26. XDMAC Channel n Microblock Control Register [n = 0..23]
Name:  XDMAC_CUBC
Offset:  0x70 + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  UBLEN[23:16]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  UBLEN[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  UBLEN[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 23:0 – UBLEN[23:0] Channel x Microblock Length
This field indicates the number of data in the microblock. The microblock contains UBLEN data.

----- datasheet p517 -----
[[page 517]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 517
35.9.27. XDMAC Channel n Block Control Register [n = 0..23]
Name:  XDMAC_CBC
Offset:  0x74 + n*0x40 [n=0..23]
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
          BLEN[11:8]  
Access  R/W R/W R/W R/W  
Reset  0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  BLEN[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 11:0 – BLEN[11:0] Channel x Block Length
The length of the block is (BLEN+1) microblocks.

----- datasheet p518 -----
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

----- datasheet p519 -----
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

----- datasheet p520 -----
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

----- datasheet p521 -----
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

----- datasheet p522 -----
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

----- errata p14 -----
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
