# Retrieved documentation excerpts (chunk-and-query baseline)

(Top-scoring excerpts from the device documentation for this task. Retrieval is
lexical; excerpts may be incomplete or out of context.)

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01667 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1426, bm25=58.83) -----
forms communication according to ISO 11898-1:2015 and
to Bosch CAN-FD specification. Additional transceiver hardware is required for connection to the
physical layer.
All functions concerning the handling of messages are implemented by the Rx Handler and the Tx
Handler. The Rx Handler manages message acceptance filtering, the transfer of received messages
from the CAN core to the Message RAM, as well as providing receive message status information.
The Tx Handler is responsible for the transfer of transmit messages from the Message RAM to the
CAN core, as well as providing transmit status information.
Acceptance filtering is implemented by a combination of up to 128 filter elements, where each
element can be configured as a range, as a bit mask, or as a dedicated ID filter.
48.2. Embedded Characteristics
• Compliant with CAN Protocol Version 2.0 Part A, B and ISO 11898-1
• CAN-FD with up to 64 Data Bytes Supported
• CAN Error Logging
• AUTOSAR Optimized
• SAE J1939 Optimized
• Improved Acceptance Filtering
• Two Configurable Receive FIFOs
• Separate Signalling on Reception of High Priority Messages
• Up to 64 Dedicated Receive Buffers
• Up to 32 Dedicated Transmit Buffers
• Configurable Transmit FIFO
• Configurable Transmit Queue
• Configurable Transmit Event FIFO
• Direct Message RAM Access for Processor
• Multiple MCANs May Share the Same Message RAM
• Programmable Loop-back Test Mode
• Maskable Module Interrupts
• Support for Asynchronous CAN and System Bus Clocks
• Power-down Support
• Debug on CAN Support

[[page 1427]]
 SAM E70/S70/V70/V71
Controller Area Network (MCA

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01697 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1441, bm25=58.30) -----
bug messages are stored to three
consecutive Rx Buffers in the correct order. If some messages are missing, the process is restarted.
The DMA request is activated only when all three debug messages A, B, C have been received in the
correct order.

[[page 1442]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1442
The status of the debug message handling state machine is signalled via MCAN_RXF1S.DMS.
Figure 48-9. Debug Message Handling State Machine
HW reset or
Init state
T0
DMS = 01
DMS = 00
DMS = 11
T2
T0: reset m_can_dma_req output, enable reception of debug messages A, B, and C
T1: reception of debug message A
T2: reception of debug message A
DMS = 10
T3
T4
T5
T6
T7
T3: reception of debug message C
T4: reception of debug message B
T5: reception of debug messages A, B
T6: reception of debug message C
T7: DMA transfer completed
T1T8
T8: reception of debug message A,B,C (message rejected)
48.5.5. Tx Handling
The Tx Handler handles transmission requests for the dedicated Tx Buffers, the Tx FIFO, and the
Tx Queue. It controls the transfer of transmit messages to the CAN Core, the Put and Get Indices,
and the Tx Event FIFO. Up to 32 Tx Buffers can be set up for message transmission. The CAN mode
for transmission (Classic CAN or CAN FD) can be configured separately for each Tx Buffer element.
The Tx Buffer element is described in Tx Buffer Element. The table below describes the possible
configurations for frame transmission.
Table 48-5. Possible Configurations for Frame Transmission
MCA

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01675 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1430, bm25=53.38) -----
ding of the DLC differs from the standard CAN format. The DLC codes 0
to 8 have the same coding as in standard CAN, the codes 9 to 15, which in standard CAN all code a
data field of 8 bytes, are coded according to the table below.
Table 48-1. Coding of DLC in CAN FD
DLC 9 10 11 12 13 14 15
Number of Data Bytes 12 16 20 24 32 48 64
In CAN FD frames, the bit timing will be switched inside the frame, after the BRS (Bit Rate Switch)
bit, if this bit is recessive. Before the BRS bit, in the CAN FD arbitration phase, the nominal CAN
bit timing is used as defined by the Nominal Bit Timing and Prescaler register (MCAN_NBTP). In the
following CAN FD data phase, the data phase CAN bit timing is used as defined by the Data Bit
Timing and Prescaler register (MCAN_DBTP). The bit timing reverts back from the data phase timing
at the CRC delimiter or when an error is detected, whichever occurs first.
The maximum configurable bit rate in the CAN FD data phase depends on the CAN core clock
frequency. Example: with a CAN clock frequency of 20 MHz and the shortest configurable bit time of
4 tq, the bit rate in the data phase is 5 Mbit/s.
In both data frame formats, CAN FD and CAN FD with bit rate switching, the value of the bit ESI
(Error Status Indicator) is determined by the transmitter’s error state at the start of the transmission.
If the transmitter is error passive, ESI is transmitted recessive, else it is transmitted dominant.
48.5.1.4. Transmitter Delay Compensation
During the data phase of a CAN FD transmission only one node is transmitting, all others are
receivers. The length of th

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01672 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1429, bm25=52.64) -----
t when MCAN_CCCR.INIT = ‘1’ and
MCAN_CCCR.CCE = ‘1’. Both bits may be cleared at any time. MCAN_CCCR.DAR can only be
configured when MCAN_CCCR.INIT = ‘1’ and MCAN_CCCR.CCE = ‘1’.
48.5.1.2. Normal Operation
Once the MCAN is initialized and MCAN_CCCR.INIT is cleared, the MCAN synchronizes itself to the
CAN bus and is ready for communication.
After passing the acceptance filtering, received messages including Message ID and DLC are stored
into a dedicated Rx Buffer or into Rx FIFO 0 or Rx FIFO 1.
For messages to be transmitted, dedicated Tx Buffers and/or a Tx FIFO or a Tx Queue can be
initialized or updated. Automated transmission on reception of remote frames is not implemented.
48.5.1.3. CAN FD Operation
There are two variants in the CAN FD frame format, first the CAN FD frame without bit rate switching
where the data field of a CAN frame may be longer than 8 bytes. The second variant is the CAN FD
frame where control field, data field, and CRC field of a CAN frame are transmitted with a higher bit
rate than the beginning and the end of the frame.
The previously reserved bit in CAN frames with 11-bit identifiers and the first previously reserved bit
in CAN frames with 29-bit identifiers will now be decoded as FDF bit. FDF = recessive signifies a CAN
FD frame, FDF = dominant signifies a Classic CAN frame. In a CAN FD frame, the two bits following
FDF, res and BRS, decide whether the bit rate inside of this CAN FD frame is switched. A CAN FD
bit rate switch is signified by res = dominant and BRS = recessive. The coding of res = recessive
is reserved for future expansion of th

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00056 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 15, bm25=50.27) -----
er Channels
Timer Counter Channels I/O
I2SC
I/O Pins
12-bit ADC Channels
Analog Comparators
DAC Channels
ATSAMS70Q19 512 256
144
LQFP,
LFBGA,
UFBGA
HS 3/5 Y 3 3 1/4 12
-bit Y Y Y 24 Y Y 12 36 2 114 24 Y 2ATSAMS70Q20 1024
384
ATSAMS70Q21 2048
ATSAMS70N19 512 256
100
LQFP,
TFBGA,
VFBGA
HS 3/5 Y 3 3 1/4 12
-bit Y N N 24 Y Y 12 9 1 75 10 Y 2ATSAMS70N20 1024
384
ATSAMS70N21 2048
ATSAMS70J19 512 256
64 LQFP, QFN
HS (for
QFN
only)
0/5 SPI
only 0 2 N 8-bit N N N 24 Y Y 12 3 0 44 5 Y 1ATSAMS70J20 1024
384
ATSAMS70J21 2048
Note: HS = High-Speed and FS = Full-Speed.

[[page 16]]
 SAM E70/S70/V70/V71
Ordering Information
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 16
2. Ordering Information
ATSAM V71 Q  21 B - ANB
Product Family
J = 64 pins
N = 100 pins
Q = 144 pins


                                  T = Tape and Reel
                    N = Industrial (-40 - +105°C)
                    B = Grade 2 (-40 - +105°C)

A = LQFP
AA = LQFP (1)
C = LFBGA/TFBGA
CF = UFBGA/VFBGA
M = QFN
+ Ethernet + up to 2 CAN-FD + Media LB
A = Revision A, legacy version
B = Revision B, current variant
V70 = Cortex-M7 + Advanced Feature Set
+ up to 2 CAN-FD + Media LB
E70 = Cortex-M7 + Advanced Feature Set
+ Ethernet + up to 2 CAN-FD
Product Series
Flash Memory Density Device Variant
Pin Count
Package Carrier ( If Applicable )
Temperature Operating Range
Package Type

21 = 2048 KB
20 = 1024 KB
19 = 512 KB

S70 = Cortex-M7 + Advanced Feature Set
V71 = Cortex-M7 + Advanced Feature Set
SAM = SMART ARM Microcontroller
Note: 
1. LQFP package type for Grade 2 var

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01673 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1429, bm25=48.33) -----
the bit rate inside of this CAN FD frame is switched. A CAN FD
bit rate switch is signified by res = dominant and BRS = recessive. The coding of res = recessive
is reserved for future expansion of the protocol. In case the MCAN receives a frame with FDF =
recessive and res = recessive, it will signal a Protocol Exception Event by setting bit MCAN_PSR.PXE.
When Protocol Exception Handling is enabled (MCAN_CCCR.PXHD = 0), this causes the operation
state to change from Receiver (MCAN_PSR.ACT = 2) to Integrating (MCAN_PSR.ACT = 00) at the next
sample point. In case Protocol Exception Handling is disabled (MCAN_CCCR.PXHD = 1), the MCAN
will treat a recessive res bit as an form error and will respond with an error frame.
CAN FD operation is enabled by programming CCCR.FDOE. In case CCCR.FDOE = ‘1’, transmission
and reception of CAN FD frames is enabled. Transmission and reception of Classic CAN frames
is always possible. Whether a CAN FD frame or a Classic CAN frame is transmitted can be
configured via bit FDF in the respective Tx Buffer element. With CCCR.FDOE = ‘0’, received frames are
interpreted as Classic CAN frames, which leads to the transmission of an error frame when receiving
a CAN FD frame. When CAN FD operation is disabled, no CAN FD frames are transmitted even if bit
FDF of a Tx Buffer element is set. CCCR.FDOE and CCCR.BRSE can only be changed while CCCR.INIT
and CCCR.CCE are both set.
With MCAN_CCCR.FDOE = 0, the setting of bits FDF and BRS is ignored and frames are transmitted
in Classic CAN format. With MCAN_CCCR.FDOE = 1 and MCAN_CCCR.BRSE = 0, only bit FDF of

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01713 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1450, bm25=46.57) -----
d in CAN FD format
• T1 Bit 20 BRS: Bit Rate Switching
0: CAN FD frames transmitted without bit rate switching
1: CAN FD frames transmitted with bit rate switching
Note: 
Bits ESI, FDF, and BRS are only evaluated when CAN FD operation is enabled (MCAN_CCCR.FDOE =
1). Bit BRS is only evaluated when in addition MCAN_CCCR.BRSE = 1.
• T1 Bits 19:16 DLC[3:0]: Data Length Code
0-8: CAN + CAN FD: transmit frame has 0-8 data bytes.
9-15: CAN: transmit frame has 8 data bytes.
9-15: CAN FD: transmit frame has 12/16/20/24/32/48/64 data bytes.
• T2 Bits 31:24 DB3[7:0]: Data Byte 3
• T2 Bits 23:16 DB2[7:0]: Data Byte 2
• T2 Bits 15:8 DB1[7:0]: Data Byte 1
• T2 Bits 7:0 DB0[7:0]: Data Byte 0
• T3 Bits 31:24 DB7[7:0]: Data Byte 7
• T3 Bits 23:16 DB6[7:0]: Data Byte 6
• T3 Bits 15:8 DB5[7:0]: Data Byte 5
• T3 Bits 7:0 DB4[7:0]: Data Byte 4
... ... ...
• Tn Bits 31:24 DBm[7:0]: Data Byte m
• Tn Bits 23:16 DBm-1[7:0]: Data Byte m-1
• Tn Bits 15:8 DBm-2[7:0]: Data Byte m-2
• Tn Bits 7:0 DBm-3[7:0]: Data Byte m-3
Note: Depending on the configuration of the element size (MCAN_TXESC), between two and sixteen
32-bit words (Tn = 3 ..17) are used for storage of a CAN message’s data field.

[[page 1451]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1451
48.5.7.4. Tx Event FIFO Element
Each element stores information about transmitted messages. By reading the Tx Event FIFO the
processor gets this information in the order the messages were transmitted. Status information
about the Tx Event FIFO can be obtai

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01674 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1429, bm25=46.22) -----
CCE are both set.
With MCAN_CCCR.FDOE = 0, the setting of bits FDF and BRS is ignored and frames are transmitted
in Classic CAN format. With MCAN_CCCR.FDOE = 1 and MCAN_CCCR.BRSE = 0, only bit FDF of a Tx
Buffer element is evaluated. With MCAN_CCCR.FDOE = 1 and MCAN_CCCR.BRSE = 1, transmission of

[[page 1430]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1430
CAN FD frames with bit rate switching is enabled. All Tx Buffer elements with bits FDF and BRS set
are transmitted in CAN FD format with bit rate switching.
A mode change during CAN operation is only recommended under the following conditions:
• The failure rate in the CAN FD data phase is significant higher than in the CAN FD arbitration
phase. In this case disable the CAN FD bit rate switching option for transmissions.
• During system startup all nodes are transmitting according to ISO11898-1 until it is verified that
they are able to communicate in CAN FD format. If this is true, all nodes switch to CAN FD
operation.
• Wake-up messages in CAN Partial Networking have to be transmitted in Classic CAN format.
• End-of-line programming in case not all nodes are CAN FD-capable. Non-CAN FD nodes are
held in Silent mode until programming has completed. Then all nodes revert to Classic CAN
communication.
In the CAN FD format, the coding of the DLC differs from the standard CAN format. The DLC codes 0
to 8 have the same coding as in standard CAN, the codes 9 to 15, which in standard CAN all code a
data field of 8 bytes, are coded

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00507 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 408, bm25=46.09) -----
ve. NANDOE and NANDWE are disabled as soon
as the transfer address fails to lie in the NCSx programmed address space.
Figure 34-5. NAND Flash Signal Multiplexing on SMC Pins
SMC
NRD
NWE
NANDOE
NANDWE
NAND Flash Logic
NCSx
NANDW E
NANDO E
Note: 1. NCSx is active when CCFG_SMCNFCS.SMC_NFCSx=1.
Note: 2. When the NAND Flash logic is activated, (SMC_NFCSx=1), the NWE pin can be used only
in Peripheral mode (NWE function). If the NWE function is not used for other external memories
(SRAM, LCD), it must be configured in one of the following modes:
PIO input with pull-up enabled (default state after reset)
and PIO output set at level 1.
The address latch enable and command latch enable signals on the NAND Flash device are driven
by address bits A22 and A21of the address bus. Any bit of the address bus can also be used for this
purpose. The command, address or data words on the data bus of the NAND Flash device use their
own addresses within the NCSx address space (configured in the register CCFG_SMCNFCS in the Bus
Matrixe). The chip enable (CE) signal of the device and the ready/busy (R/B) signals are connected
to PIO lines. The CE signal then remains asserted even when NAND Flash chip select is not selected,
preventing the device from returning to Standby mode. The NANDCS output signal should be used
in accordance with the external NAND Flash device type.
Two types of CE behavior exist depending on the NAND Flash device:
• Standard NAND Flash devices require that the CE pin remains asserted low continuously during
the read busy period to prevent the device from returning to Standb

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01711 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1449, bm25=45.45) -----
1[7:0]: Data Byte m-1
• Rn Bits 15:8 DBm-2[7:0]: Data Byte m-2
• Rn Bits 7:0 DBm-3[7:0]: Data Byte m-3
Note: Depending on the configuration of the element size (MCAN_RXESC), between two and sixteen
32-bit words (Rn = 3 ..17) are used for storage of a CAN message’s data field.
48.5.7.3. Tx Buffer Element
The Tx Buffers section can be configured to hold dedicated Tx Buffers as well as a Tx FIFO / Tx
Queue. In case that the Tx Buffers section is shared by dedicated Tx buffers and a Tx FIFO / Tx
Queue, the dedicated Tx Buffers start at the beginning of the Tx Buffers section followed by the
buffers assigned to the Tx FIFO or Tx Queue. The Tx Handler distinguishes between dedicated
Tx Buffers and Tx FIFO / Tx Queue by evaluating the Tx Buffer configuration TXBC.TFQS and
TXBC.NDTB. The element size can be configured for storage of CAN FD messages with up to 64
bytes data field via register TXESC.
Table 48-8. Tx Buffer Element
31 24 23 16 15 8 7 0
T0 ESI XTD RTR ID[28:0]
T1 MM[7:0] EFC reserved FDF BRS DLC[3:0] reserved
T2 DB3[7:0] DB2[7:0] DB1[7:0] DB0[7:0]
T3 DB7[7:0] DB6[7:0] DB5[7:0] DB4[7:0]
... ... ... ... ...
Tn DBm[7:0] DBm-1[7:0] DBm-2[7:0] DBm-3[7:0]
• T0 Bit 30 ESI: Error State Indicator
T0 Bit 31 ESI: Error State Indicator
0: ESI bit in CAN FD format depends only on error passive flag
1: ESI bit in CAN FD format transmitted recessive
Note: The ESI bit of the transmit buffer is or’ed with the error passive flag to decide the value of the
ESI bit in the transmitted FD frame. As required by the CAN FD protocol specification, an error active
node may optionally transmit th

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01731 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1466, bm25=44.93) -----
is set, the MCAN uses the CAN FD frame format as specified by the Bosch CAN FD
Specification V1.0.
Value Description
0 CAN FD frame format according to ISO11898-1 (default).
1 CAN FD frame format according to Bosch CAN FD Specification V1.0.
Bit 14 – TXP Transmit Pause (read/write, write protection)
If this bit is set, the MCAN pauses for two CAN bit times before starting the next transmission after
itself has successfully transmitted a frame (see Tx Handling).
Value Description
0 Transmit pause disabled.
1 Transmit pause enabled.
Bit 13 – EFBI Edge Filtering during Bus Integration (read/write, write protection)
Value Description
0 Edge filtering is disabled.
1 Edge filtering is enabled. Two consecutive dominant tq required to detect an edge for hard synchronization.
Bit 12 – PXHD Protocol Exception Event Handling (read/write, write protection)
Value Description
0 Protocol exception handling enabled.
1 Protocol exception handling disabled.

[[page 1467]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1467
Bit 9 – BRSE Bit Rate Switching Enable (read/write, write protection)
0 (DISABLED): Bit rate switching for transmissions disabled.
1 (ENABLED): Bit rate switching for transmissions enabled.
Bit 8 – FDOE CAN FD Operation Enable (read/write, write protection)
0 (DISABLED): FD operation disabled.
1 (ENABLED): FD operation enabled.
Bit 7 – TEST Test Mode Enable (read/write, write protection against ‘1’)
0 (DISABLED): Normal operation, MCAN_TEST register holds reset values.
1 (ENABLED

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01741 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1475, bm25=44.65) -----
t together with RFDF, independently from acceptance filtering.
Value Description
0 Last received CAN FD message did not have its BRS flag set.
1 Last received CAN FD message had its BRS flag set.
Bit 11 – RESI ESI Flag of Last Received CAN FD Message (cleared on read)
This bit is set together with RFDF, independently from acceptance filtering.

[[page 1476]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1476
Value Description
0 Last received CAN FD message did not have its ESI flag set.
1 Last received CAN FD message had its ESI flag set.
Bits 10:8 – DLEC[2:0] Data Phase Last Error Code (set to 111 on read)
Type of last error that occurred in the data phase of a CAN FD format frame with its BRS flag set.
Coding is the same as for LEC. This field will be cleared to zero when a CAN FD format frame with its
BRS flag set has been transferred (reception or transmission) without error.
Bit 7 – BO Bus_Off Status
Value Description
0 The MCAN is not Bus_Off.
1 The MCAN is in Bus_Off state.
Bit 6 – EW Warning Status
Value Description
0 Both error counters are below the Error_Warning limit of 96.
1 At least one of error counter has reached the Error_Warning limit of 96.
Bit 5 – EP Error Passive
Value Description
0 The MCAN is in the Error_Active state. It normally takes part in bus communication and sends an active error
flag when an error has been detected.
1 The MCAN is in the Error_Passive state.
Bits 4:3 – ACT[1:0] Activity
Monitors the CAN communication state of the CAN module.
Value Na
