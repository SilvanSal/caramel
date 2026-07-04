# Retrieved documentation excerpts (chunk-and-query baseline)

(Top-scoring excerpts from the device documentation for this task. Retrieval is
lexical; excerpts may be incomplete or out of context.)

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00019 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 12, bm25=83.01) -----
Scan mode.
Affected Silicon Revisions
A B
X
 SAM E70/S70/V70/V71 Family
Boundary Scan Mode
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 12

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
source and

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00020 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 14, bm25=79.92) -----
the core.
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

[[page 16]]
8. Ethernet MAC (GMAC)
8.1 Priority Queues
Only three priority queues are available with the following sizes:
Queue Number Queue Size
2 (highest priority) 4

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00012 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 7, bm25=77.89) -----
M site. X X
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
I2SC Corrupted First Sent Data 9.2 Immediately after the I2SC module is reset, the first data sent by the controller on the Serial Data
Output (I2SC_DO) line is corrupted. X
MCAN Non-ISO Operati

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00146 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 77, bm25=75.31) -----
d to write in hexadecimal
• Read commands: Read a byte (o), a halfword (h) or a word (w) from the target
– Address: Address in hexadecimal
– Output: The byte, halfword or word read in hexadecimal
• Send a file (S): Send a file to a specified address
– Address: Address in hexadecimal
Note: There is a timeout on this command which is reached when the prompt ‘>’ appears
before the end of the command execution.
• Receive a file (R): Receive data into a file from a specified address
– Address: Address in hexadecimal
– NbOfBytes: Number of bytes in hexadecimal to receive
• Go (G): Jump to a specified address and execute the code
– Address: Address to jump in hexadecimal
• Get Version (V): Return the SAM-BA boot version
Note: In Terminal mode, when the requested command is performed, SAM-BA Monitor adds the
following prompt sequence to its answer: <LF>+<CR>+'>'.
17.6.1. UART0 Serial Port
Communication is performed through the UART0 initialized to 115200 Baud, 8, n, 1.
The Send and Receive File commands use the Xmodem protocol to communicate. Any terminal
performing this protocol can be used to send the application file to the target. The size of the
binary file to send depends on the SRAM size embedded in the product. In all cases, the size of the
binary file must be smaller than the SRAM size because the Xmodem protocol requires some SRAM
memory to work. Refer to the "Hardware and Software Constraints" section.
17.6.2. Xmodem Protocol
The Xmodem protocol supported is the 128-byte length block. This protocol uses a two-character
CRC-16 to guarantee detection of a maximum bit error

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01275 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1084, bm25=70.05) -----
smit DMA (memory pointers, transfer size, etc).
2. Configure the Client mode.
3. Enable the DMA.
4. Wait for the DMA status flag indicating that the buffer transfer is complete.
5. Disable the DMA.
6. (Only if peripheral clock must be disabled) Wait for the TXCOMP flag to be raised in TWIHS_SR.
42.7.5.5.2. Data Receive with the DMA in Client Mode
The following procedure shows an example to transmit data with DMA where the number of
characters to receive is known.
1. Initialize the DMA (channels, memory pointers, size, etc.).
2. Configure the Client mode.
3. Enable the DMA.
4. Wait for the DMA status flag indicating that the buffer transfer is complete.
5. Disable the DMA.
6. (Only if peripheral clock must be disabled) Wait for the TXCOMP flag to be raised in TWIHS_SR.
42.7.5.6. SMBus Mode
SMBus mode is enabled when a one is written to TWIHS_CR.SMBEN. SMBus mode operation is
similar to I²C operation with the following exceptions:
• Only 7-bit addressing can be used.
• The SMBus standard describes a set of timeout values to ensure progress and throughput on the
bus. These timeout values must be programmed into the TWIHS_SMBTR.
• Transmissions can optionally include a CRC byte, called Packet Error Check (PEC).
• A set of addresses have been reserved for protocol handling, such as alert response address
(ARA) and host header (HH) address. Address matching on these addresses can be enabled by
configuring the TWIHS_CR.
42.7.5.6.1. Packet Error Checking
Each SMBus transfer can optionally end with a CRC byte, called the PEC byte. Writing a one to
TWIHS_CR.PECEN will send/check the

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00145 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 76, bm25=67.71) -----
allowed; see Step 4.).
10. Wait for one of the following events:
a. Check if USB device enumeration has occurred.
b. Check if characters have been received in UART0.
11. Jump to SAM-BA Monitor (refer to SAM-BA Monitor)
17.6. SAM-BA Monitor
Once the communication interface is identified, the monitor runs in an infinite loop, waiting for
different commands, as shown in the following table.
Table 17-2. Commands Available through the SAM-BA Boot
Command Action Arguments Example
N Set Normal mode No argument N#
T Set Terminal mode No argument T#
O Write a byte Address, Value# O200001,CA#
o Read a byte Address,# o200001,#
H Write a half word Address, Value# H200002,CAFE#
h Read a half word Address,# h200002,#
W Write a word Address, Value# W200000,CAFEDECA#
w Read a word Address,# w200000,#
S Send a file Address,# S200000,#
R Receive a file Address, NbOfBytes# R200000,1234#
G Go Address# G200200#
V Display version No argument V#
• Mode commands:
– Normal mode configures SAM-BA Monitor to send/receive data in binary format
– Terminal mode configures SAM-BA Monitor to send/receive data in ASCII format

[[page 77]]
 SAM E70/S70/V70/V71
SAM-BA Boot Program
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 77
• Write commands: Write a byte (O), a halfword (H) or a word (W) to the target
– Address: Address in hexadecimal
– Value: Byte, halfword or word to write in hexadecimal
• Read commands: Read a byte (o), a halfword (h) or a word (w) from the target
– Address: Address in hexadecimal
– Output: The byte, halfword or word read in hexadecimal
• Se

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00556 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 451, bm25=66.74) -----
te access in the XDMAC_GSWR. Each bit of that register triggers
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

[[page 452]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 452
f. Configure XDMAC_CCx.DWIDTH to configure the transfer data width.
g. Configure XDMAC_CCx.SIF, XDMAC_CCx.DIF to configure the Host interface used to read data
and w

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01252 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1059, bm25=65.49) -----
the use of internal
addresses to access the device.

[[page 1060]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1060
Figure 42-12. Internal Address Usage
S
T
A
R
T
M
S
B
Device
Address
0
L
S
B
R
/
W
A
C
K
M
S
B
W
R
I
T
E
A
C
K
A
C
K
L
S
B
A
C
K
FIRST
WORD ADDRESS
SECOND
WORD ADDRESS DATA
S
T
O
P
42.7.3.6. Repeated Start
In addition to internal address mode, REPEATED START (Sr) can be generated manually by writing
the START bit at the end of a transfer instead of the STOP bit. In such case, the parameters of the
next transfer (direction, SADR, and so on) need to be set before writing the START bit at the end of
the previous transfer.
See Read/Write Flowcharts for detailed flowcharts.
Notes: 
1. Generating a REPEATED START after a single data read is not supported.
2. To generate a repeat start for a write followed by read, the START bit must be set before writing
the last byte during write transfer.
42.7.3.7. Bus Clear Command
The TWIHS can perform a Bus Clear command:
1. Configure the Host mode (DADR, CKDIV, etc).
2. Start the transfer by setting TWIHS_CR.CLEAR.
42.7.3.8. Using the DMA Controller (DMAC) in Host Mode
The use of the DMA significantly reduces the CPU load.
To ensure correct implementation, follow the programming sequences below:
42.7.3.8.1. Data Transmit with the DMA in Host Mode
The DMA transfer size must be defined with the buffer size -1. The remaining character must be
managed without DMA to ensure that the exact number of bytes are transmitted regardless of
system

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00553 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 449, bm25=63.76) -----
RT3 Receive 27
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

[[page 450]]
 SAM E70/S70/V70/V71
DMA Controller (XDMAC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 450
35.5.2. Transfer Hierarchy Diagram
XDMAC Host Transfer: The Host Transfer is composed of a linked list of blocks. The channel
address, control and configuration registers can be modified at the inter b

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01609 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1373, bm25=63.30) -----
0/V70/V71
Media Local Bus (MLB)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1373
Table 47-10. CTR Address Mapping (continued)
Label Address Bits 127…96 Bits 95…64 Bits 63…32 Bits 31…0
ADT(1) 0x40 ADT0[127:0]
0x41 ADT1[127:0]
0x42 ADT2[127:0]
... ...
0x7D ADT61[127:0]
0x7E ADT62[127:0]
0x7F ADT63[127:0]
Channel Allocation Table (CAT):
CAT for MediaLB 0x80 CAT7 CAT6 CAT5 CAT4 CAT3 CAT2 CAT1 CAT0
... ... ... ... ... ... ... ... ...
0x87 CAT63 CAT62 CAT61 CAT60 CAT59 CAT58 CAT57 CAT56
CAT for HBI(1) 0x88 CAT71 CAT70 CAT69 CAT68 CAT67 CAT66 CAT65 CAT64
... ... ... ... ... ... ... ... ...
0x8F CAT127 CAT126 CAT125 CAT124 CAT123 CAT122 CAT121 CAT120
Note: 1. A fixed relationship exists between ADT entries and HBI CAT entries. When using HBI
channel 0 (CAT64) one should program ADT0. When using HBI channel 1 (CAT65) one should
program ADT1, and so on.
Channel Allocation Table
The Channel Allocation Table (CAT) is comprised of 16 CTR entries (addresses 0x80–0x8F), as shown
in Table 1-12. Each 16-bit CAT entry represents a logical connection to or from a transmit/receive
device (e.g. MediaLB or HBI channel). All entries are indexed according to a fixed physical address
assigned to every Rx/Tx channel (as shown in the following table). The value stored in a CAT entry
includes a 6-bit Connection Label, which provides a pointer to the CDT. To complete a logical
channel and form a routing connection, system software must assign the same Connection Label to
both the Rx and Tx channels.
Table 47-11. CAT Entry Map
Peripheral Tx Channels Rx Channe

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01251 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1059, bm25=62.50) -----
R Device Address
IADR Internal Address
Figure 42-10. Host Write with One-, Two- or Three-Byte Internal Address and One Data Byte
S DADR W A IADR(23:16) A IADR(15:8) A IADR(7:0) A DATA A P
S DADR W A IADR(15:8) A IADR(7:0) A P DATA A
A IADR(7:0) A P DATA AS DADR W
TWD
Three-byte internal address
Two-byte internal address
One-byte internal address
TWD
TWD
Figure 42-11. Host Read with One-, Two- or Three-Byte Internal Address and One Data Byte
S DADR W A IADR(23:16) A IADR(15:8) A IADR(7:0) A
S DADR W A IADR(15:8) A IADR(7:0) A
A IADR(7:0) AS DADR W
DATA N P
Sr DADR R A
Sr DADR R A DATA N P
Sr DADR R A DATA N P
TWD
TWD
TWD
Three-byte internal address
Two-byte internal address
One-byte internal address
42.7.3.5.2. 10-bit Client Addressing
For a Client address higher than seven bits, configure the address size (IADRSZ) and set the
other Client address bits in the Internal Address register (TWIHS_IADR). The two remaining internal
address bytes, IADR[15:8] and IADR[23:16], can be used the same way as in 7-bit Client addressing.
Example: Address a 10-bit device (10-bit device address is b1 b2 b3 b4 b5 b6 b7 b8 b9 b10)
1. Program IADRSZ = 1,
2. Program DADR with 1 1 1 1 0 b1 b2 (b1 is the MSB of the 10-bit address, b2, etc.)
3. Program TWIHS_IADR with b3 b4 b5 b6 b7 b8 b9 b10 (b10 is the LSB of the 10-bit address)
The figure below shows a byte write to a memory device. This demonstrates the use of internal
addresses to access the device.

[[page 1060]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS6000152

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00554 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 450, bm25=61.94) -----
5.5.2. Transfer Hierarchy Diagram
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
microblock splits into a number of data chunks. The chunk size is programmable. The la
