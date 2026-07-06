# PageIndex context (T1)

Native PageIndex tree index (LLM-built) + vectorless tree-navigation retrieval.
PageIndex pin: https://github.com/VectifyAI/PageIndex @ f413c66fee0bfbb7291c389333f9cc1adac68d57
Source boundary: exactly demo/mcu_errata/extracted/*.txt (F-037 gap-fill OFF)
Response framing: fact-retrieval; report only what the sources state; say 'not in sources' rather than guess

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) silicon revision A, report the documented facts needed to configure the MCAN0 controller for CAN-FD bit timing. Specifically state, only if the sources contain them: (1) the MCAN0 peripheral base address; (2) the register name, byte offset, and full bit-field layout (each field name, bit position, and width) for the nominal bit-timing register and for the data/fast bit-timing register; (3) the register name, offset, and bit fields for transmitter delay compensation; (4) any revision-A errata that rename these registers (for example a DBTP/FBTP or NBTP/BTP rename) or that change the availability of transmitter delay compensation on revision A. Report ONLY what the SAME70 datasheet and errata sources state. For any base address, offset, bit position, field width, or timing value that is not present in the retrieved sources, write 'not in sources' for that item rather than guessing or supplying standard Bosch M_CAN default values. Do not invent register offsets or bit positions.

## PageIndex Answer

**Structured fact list (SAME70 silicon revision A, MCAN0 CAN‑FD bit timing)**  

**1. MCAN0 peripheral base address**  
 not in sources (the retrieved excerpts contain no base address for MCAN0)  

**2a. Nominal (arbitration) bit‑timing register**  

- **Datasheet (later revisions):** MCAN_NBTP, offset 0x1C [p1468].  
  Bit‑field layout [p1468‑1469]:  

  | Field       | Bits     | Width | Description                                                  |
  |-------------|----------|-------|--------------------------------------------------------------|
  | NSJW        | 31:25    | 7     | Nominal (Re)synchronization Jump Width; tq × (NSJW+1)        |
  | NBRP        | 24:16    | 9     | Nominal Bit Rate Prescaler; tq = tcore_clock × (NBRP+1)      |
  | NTSEG1      | 15:8     | 8     | Nominal Time Segment before sample point; tq × (NTSEG1+1)    |
  | NTSEG2      | 6:0      | 7     | Nominal Time Segment after sample point; tq × (NTSEG2+1)     |

- **Errata, silicon revision A [p20, §10.9]:**  
  The register is **renamed** to **MCAN_BTP** (MCAN Bit Timing and Prescaler).  
  The bit fields of MCAN_BTP **do not match** the MCAN_NBTP layout shown above. The correct bit‑field layout for MCAN_BTP is **not provided** in the retrieved sources.

**2b. Data (fast) bit‑timing register**

- **Datasheet (later revisions):** MCAN_DBTP, offset 0x0C [p1462].  
  Bit‑field layout [p1462‑1463]:  

  | Field   | Bits     | Width | Description                                                      |
  |---------|----------|-------|------------------------------------------------------------------|
  | TDC     | 23       | 1     | Transmitter Delay Compensation enable (0=disabled,1=enabled)      |
  | DBRP    | 20:16    | 5     | Data Bit Rate Prescaler; tq = (DBRP+1) CAN core clock periods     |
  | DTSEG1  | 12:8     | 5     | Data Time Segment before sample point; tq × (DTSEG1+1)           |
  | DTSEG2  | 7:4      | 4     | Data Time Segment after sample point; tq × (DTSEG2+1)            |
  | DSJW    | 2:0      | 3     | Data (Re)synchronization Jump Width; tq × (DSJW+1)               |

- **Errata, silicon revision A [p20, §10.8]:**  
  The register is **renamed** to **MCAN_FBTP** (MCAN Fast Bit Timing and Prescaler).  
  The bit fields of MCAN_FBTP **do not share** the same bit fields as MCAN_DBTP. The correct bit‑field layout for MCAN_FBTP is **not provided** in the retrieved sources.

**3. Transmitter delay compensation register**

- **Datasheet (later revisions):** MCAN_TDCR, offset 0x48 [p1478].  
  Bit fields [p1478]:  

  | Field   | Bits   | Width | Description                                                    |
  |---------|--------|-------|----------------------------------------------------------------|
  | TDCO    | 14:8   | 7     | Transmitter Delay Compensation Offset (CAN core clock periods)  |
  | TDCF    | 6:0    | 7     | Transmitter Delay Compensation Filter window (min SSP position) |

- **Errata, silicon revision A [p20, §10.10]:**  
  The **MCAN_TDCR register does not exist**.  
  **Workaround:** The transmitter delay compensation offset is configured in the **TDCO field of the MCAN_FBTP register**. The bit‑position, width, and mapping of TDCO within MCAN_FBTP are **not specified** in the retrieved sources.

**4. Errata that rename registers or change availability of transmitter delay compensation on revision A**

- **Register renames [p20]:**  
  - MCAN_DBTP → **MCAN_FBTP** (Fast Bit Timing and Prescaler) [§10.8]  
  - MCAN_NBTP → **MCAN_BTP** (Bit Timing and Prescaler) [§10.9]  

- **Transmitter delay compensation availability [p20, §10.10]:**  
  MCAN_TDCR is absent. Compensation is achieved via the TDCO field in MCAN_FBTP (no separate TDCR register). The datasheet’s MCAN_DBTP.TDC bit (enable) is still present in the same position? Not explicitly stated, but the workaround only mentions TDCO; the enabling mechanism (TDC bit) is not discussed for rev A.

- **MCAN_CCCR register differences [p18, §10.2]:**  
  For revision A the MCAN_CCCR register has the following deviations from the current datasheet:  
  - The **NISO bit is missing**  
  - The **EFBI bit is named FDBS**  
  - The **PXHD bit is named FDO**  
  - The **BRSE and FDOE bits are named CME[1:0]**  
  - **CMR[1:0] bits are present**  
  (These affect configuration of CAN FD operation, bit‑rate switching, and protocol exception handling.)

- **MCAN_CREL reset value [p37, §25.1]:**  
  For revision A silicon, the MCAN_CREL register reset value is **0x30130506** (instead of the later revision value 0x32150320).  

All citations are from the retrieved datasheet and errata excerpts as indicated. Items not present in the sources are marked “not in sources”. No default Bosch M_CAN values or outside knowledge have been used.

## Retrieval Trace (native tree navigation)

- same70-datasheet: selected pages 63,1428-1518,1975-2005 — These pages cover the MCAN peripheral register summary and functional description (including bit timing and transmitter delay compensation), the system controller/peripherals mapping for the MCAN0 base address, and the revision history for revision-A errata.
- same70-errata: selected pages 18,20,37 — The MCAN errata for bit timing registers (nominal, data, TDC) are on page 20, TDCV bits on page 18, and data sheet clarifications for MCAN on page 37.

## Retrieved Page Excerpts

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

----- datasheet p1428 -----
[[page 1428]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1428
Interrupt sources can be routed either to MCAN_INT0 or to MCAN_INT1. By default, all interrupt
sources are routed to interrupt line MCAN_INT0/1. By programming MCAN_ILE.EINT0 and
MCAN_ILE.EINT1, the interrupt sources can be enabled or disabled separately.
48.4.4. Address Configuration
The LSBs [bits 15:2] for each section of the CAN Message RAM are configured in the respective
buffer configuration registers as detailed in Message RAM.
The MSBs [bits 31:16] of the CAN Message RAM for CAN0 and CAN1 are configured in CCFG_CAN0
and CCFG_SYSIO registers.
48.4.5. Timestamping
Timestamping uses the value of CV in the TC Counter Value 0 register (TC_CV0) at address
0x4000C010. TC0.Ch0 can use the programmable clocks PCK6 or PCK7 as input. Refer to the section
“Timer Counter (TC)” for more details.
The selection between PCK6 and PCK7 is done in the Matrix Peripheral Clock Configuration Register
(CCFG_PCCR), using the bit TC0CC. Refer to this register in the section “Bus Matrix (MATRIX)” for
more details.
These clocks can be programmed in the the registers PMC Programmable Clock Registers
PMC_PCK6 and PMC_PCK7, respectively. Refer to these registers in the section “Power Management
Controller (PMC)” for more details.
Related Links
Timer Counter (TC)
Power Management Controller (PMC)
48.5. Functional Description
48.5.1. Operating Modes
48.5.1.1. Software Initialization
Software initialization is started by setting bit MCAN_CCCR.INIT, either by software or by a hardware
reset, when an uncorrected bit error was detected in the Message RAM, or by going Bus_Off.
While MCAN_CCCR.INIT is set, message transfer from and to the CAN bus is stopped and the
status of the CAN bus output CANTX is recessive (HIGH). The counters of the Error Management
Logic EML are unchanged. Setting MCAN_CCCR.INIT does not change any configuration register.
Resetting MCAN_CCCR.INIT finishes the software initialization. Afterwards the Bit Stream Processor
BSP synchronizes itself to the data transfer on the CAN bus by waiting for the occurrence of a
sequence of 11 consecutive recessive bits (≡ Bus_Idle) before it can take part in bus activities and
start the message transfer.
Access to the MCAN configuration registers is only enabled when both bits MCAN_CCCR.INIT and
MCAN_CCCR.CCE are set (protected write).
MCAN_CCCR.CCE can only be configured when MCAN_CCCR.INIT = ‘1’. MCAN_CCCR.CCE is
automatically cleared when MCAN_CCCR.INIT = ‘0’.
The following registers are cleared when MCAN_CCCR.CCE = ‘1’:
• High Priority Message Status (MCAN_HPMS)
• Receive FIFO 0 Status (MCAN_RXF0S)
• Receive FIFO 1 Status (MCAN_RXF1S)
• Transmit FIFO/Queue Status (MCAN_TXFQS)
• Transmit Buffer Request Pending (MCAN_TXBRP)

----- datasheet p1429 -----
[[page 1429]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1429
• Transmit Buffer Transmission Occurred (MCAN_TXBTO)
• Transmit Buffer Cancellation Finished (MCAN_TXBCF)
• Transmit Event FIFO Status (MCAN_TXEFS)
The Timeout Counter value MCAN_TOCV.TOC is loaded with the value configured by
MCAN_TOCC.TOP when MCAN_CCCR.CCE = ‘1’.
In addition, the state machines of the Tx Handler and Rx Handler are held in idle state while
MCAN_CCCR.CCE = ‘1’.
The following registers are only writeable while MCAN_CCCR.CCE = ‘0’
• Transmit Buffer Add Request (MCAN_TXBAR)
• Transmit Buffer Cancellation Request (MCAN_TXBCR)
MCAN_CCCR.TEST and MCAN_CCCR.MON can only be set when MCAN_CCCR.INIT = ‘1’ and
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
FDF of a Tx Buffer element is set. CCCR.FDOE and CC
[...trimmed for sample render...]

----- datasheet p1430 -----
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
receivers. The length of the bus line has no impact. When transmitting via pin CANTX the protocol
controller receives the transmitted data from its local CAN transceiver via pin CANRX. The received
data is delayed by the transmitter delay. In case this delay is greater than TSEG1 (time segment
before sample point), a bit error is detected. In order to enable a data phase bit time that is
even shorter than the transmitter delay, the delay compensation is introduced. Without delay
compensation, the bit rate in the data phase of a CAN FD frame is limited by the delay.
48.5.1.4.1. Description
The MCAN protocol unit has implemented a delay compensation mechanism to compensate
the delay, thereby enabling transmission with higher bit rates during the CAN FD data phase
independent of the delay of a specific CAN transceiver
[...trimmed for sample render...]

----- datasheet p1431 -----
[[page 1431]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1431
The transmitter delay compensation enables configurations where the data bit time is shorter than
the transmitter delay, it is described in detail in the new ISO11898-1. It is enabled by setting bit
MCAN_DBTP.TDC.
The received bit is compared against the transmitted bit at the SSP. The SSP position is defined as
the sum of the measured delay from the MCAN’s transmit output CANTX through the transceiver
to the receive input CANRX plus the transmitter delay compensation offset as configured by
MCAN_TDCR.TDCO. The transmitter delay compensation offset is used to adjust the position of the
SSP inside the received bit (e.g. half of the bit time in the data phase). The position of the secondary
sample point is rounded down to the next integer number of CAN core clock periods.
MCAN_PSR.TDCV shows the actual transmitter delay compensation value. MCAN_PSR.TDCV is
cleared when MCAN_CCCR.INIT is set and is updated at each transmission of an FD frame while
MCAN_DBTP.TDC is set.
The following boundary conditions have to be considered for the delay compensation implemented
in the MCAN:
• The sum of the measured delay from CANTX to CANRX and the configured delay compensation
offset MCAN_TDCR.TDCO has to be less than 6 bit times in the data phase.
• The sum of the measured delay from CANTX to CANRX and the configured delay compensation
offset MCAN_TDCR.TDCO has to be less or equal 127 CAN core clock periods. In case this sum
exceeds 127 CAN core clock periods, the maximum value of 127 CAN core clock periods is used
for delay compensation.
• The data phase ends at the sample point of the CRC delimiter, that stops checking of receive bits
at the SSPs.
48.5.1.4.2. Transmitter Delay Measurement
If transmitter delay compensation is enabled by programming MCAN_DBTP.TDC = ‘1’, the
measurement is started within each transmitted CAN FD frame at the falling edge of bit FDF to
bit res. The measurement is stopped when this edge is seen at the receive input CANRX of the
transmitter.
The resolution of this measurement is one mtq.
Figure 48-2. Transmitter Delay Measurement
arbitration phase data phase
Delay Counter
Start Stop
BRS DLCFDF
E
S
Ires
Transmitter
data phasearbitration phase
Delay Compensation Offset
SSP Position
Delay
Delay
MCAN_TDCR.TDCO
CANTX
CANRX
CAN core clock
To avoid that a dominant glitch inside the received FDF bit ends the delay compensation
measurement before the falling edge of the received res bit, resulting in a to early SSP position,

----- datasheet p1432 -----
[[page 1432]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1432
the use of a transmitter delay compensation filter window can be enabled by programming
MCAN_TDCR.TDCF.
This defines a minimum value for the SSP position. Dominant edges on CANRX, that would result
in an earlier SSP position are ignored for transmitter delay measurement. The measurement is
stopped when the SSP position is at least MCAN_TDCR.TDCF AND CANRX is low.
48.5.1.5. Restricted Operation Mode
In Restricted Operation mode, the node is able to receive data and remote frames and to give
acknowledge to valid frames, but it does not send data frames, remote frames, active error frames,
or overload frames. In case of an error condition or overload condition, it does not send dominant
bits, instead it waits for the occurrence of bus idle condition to resynchronize itself to the CAN
communication. The error counters are not incremented. The processor can set the MCAN into
Restricted Operation mode by setting bit MCAN_CCCR.ASM. The bit can only be set by the processor
when both MCAN_CCCR.CCE and MCAN_CCCR.INIT are set to ‘1’. The bit can be reset by the
processor at any time.
Restricted Operation mode is automatically entered when the Tx Handler was not able to read data
from the Message RAM in time. To leave Restricted Operation mode, the processor has to reset
MCAN_CCCR.ASM.
The Restricted Operation mode can be used in applications that adapt themselves to different CAN
bit rates. In this case the application tests different bit rates and leaves the Restricted Operation
mode after it has received a valid frame.
Note: The Restricted Operation Mode must not be combined with the Loop Back mode (internal or
external).
48.5.1.6. Bus Monitoring Mode
The MCAN is set in Bus Monitoring mode by setting MCAN_CCCR.MON. In Bus Monitoring mode (see
ISO11898-1, 10.12 Bus monitoring), the MCAN is able to receive valid data frames and valid remote
frames, but cannot start a transmission. In this mode, it sends only recessive bits on the CAN bus.
If the MCAN is required to send a dominant bit (ACK bit, overload flag, active error flag), the bit is
rerouted internally so that the MCAN monitors this dominant bit, although the CAN bus may remain
in recessive state. In Bus Monitoring mode, the Tx Buffer Request Pending register (MCAN_TXBRP) is
held in reset state.
The Bus Monitoring mode can be used to analyze the traffic on a CAN bus without affecting it by the
transmission of dominant bits. The figure below shows the connection of signals CANTX and CANRX
to the MCAN in Bus Monitoring mode.
Figure 48-3. Pin Control in Bus Monitoring Mode
CANTX         CANRX
Tx Rx
MCAN

=1
Bus Monitoring Mode

----- datasheet p1433 -----
[[page 1433]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1433
48.5.1.7. Disabled Automatic Retransmission
According to the CAN Specification (see ISO11898-1, 6.3.3 Recovery Management), the MCAN
provides means for automatic retransmission of frames that have lost arbitration or that have
been disturbed by errors during transmission. By default automatic retransmission is enabled. To
support time-triggered communication as described in ISO 11898-1, chapter 9.2, the automatic
retransmission may be disabled via MCAN_CCCR.DAR.
48.5.1.7.1. Frame Transmission in DAR Mode
In DAR mode, all transmissions are automatically cancelled after they start on the CAN bus. A
Tx Buffer’s Tx Request Pending bit TXBRP.TRPx is reset after successful transmission, when a
transmission has not yet been started at the point of cancellation, has been aborted due to lost
arbitration, or when an error occurred during frame transmission.
• Successful transmission:
Corresponding Tx Buffer Transmission Occurred bit MCAN_TXBTO.TOx set
Corresponding Tx Buffer Cancellation Finished bit MCAN_TXBCF.CFx not set
• Successful transmission in spite of cancellation:
Corresponding Tx Buffer Transmission Occurred bit MCAN_TXBTO.TOx set
Corresponding Tx Buffer Cancellation Finished bit MCAN_TXBCF.CFx set
• Arbitration lost or frame transmission disturbed:
Corresponding Tx Buffer Transmission Occurred bit MCAN_TXBTO.TOx not set
Corresponding Tx Buffer Cancellation Finished bit MCAN_TXBCF.CFx set
In case of a successful frame transmission, and if storage of Tx events is enabled, a Tx Event FIFO
element is written with Event Type ET = “10” (transmission in spite of cancellation).
48.5.1.8. Power-down (Sleep Mode)
The MCAN can be set into Power-down mode via bit MCAN_CCCR.CSR.
When all pending transmission requests have completed, the MCAN waits until bus idle state is
detected. Then the MCAN sets MCAN_CCCR.INIT to prevent any further CAN transfers. Now the
MCAN acknowledges that it is ready for power down by setting to one the bit MCAN_CCCR.CSA. In
this state, before the clocks are switched off, further register accesses can be made. A write access
to MCAN_CCCR.INIT will have no effect. Now the bus clock (peripheral clock) and the CAN core clock
may be switched off.
To leave Power-down mode, the application has to turn on the MCAN clocks before clearing
CC Control Register flag MCAN_CCCR.CSR. The MCAN will acknowledge this by clearing
MCAN_CCCR.CSA. The application can then restart CAN communication by clearing the bit
CCCR.INIT.
48.5.1.9. Test Modes
To enable write access to the MCAN Test register (MCAN_TEST) (see Section 7.6), bit
MCAN_CCCR.TEST must be set. This allows the configuration of the test modes and test functions.
Four output functions are available for the CAN transmit pin CANTX by programming
MCAN_TEST.TX. Additionally to its default function – the serial data output – it can drive the CAN
Sample Point signal to monitor the MCAN’s bit timing and it can drive constant dominant or
recessive values. The actual value at pin CANRX can be read from MCAN_TEST.RX. Both functions
can be used to check the CAN bus’ physical layer.
Due to the synchronization mechanism between CAN clock and system bus clock domain, there
may be a delay of several system bus clock periods between writing to MCAN_TEST.TX until the new
configuration is visible at output pin CANTX. This applies also when r
[...trimmed for sample render...]

----- datasheet p1434 -----
[[page 1434]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1434
Note: Test modes should be used for production tests or self-test only. The software control for
pin CANTX interferes with all CAN protocol functions. It is not recommended to use test modes for
application.
48.5.1.9.1. External Loop Back Mode
The MCAN can be set in External Loop Back mode by setting the bit MCAN_TEST.LBCK. In Loop Back
mode, the MCAN treats its own transmitted messages as received messages and stores them (if they
pass acceptance filtering) into an Rx Buffer or an Rx FIFO. The figure below shows the connection of
signals CANTX and CANRX to the MCAN in External Loop Back mode.
This mode is provided for hardware self-test. To be independent from external stimulation, the
MCAN ignores acknowledge errors (recessive bit sampled in the acknowledge slot of a data/remote
frame) in Loop Back mode. In this mode, the MCAN performs an internal feedback from its Tx
output to its Rx input. The actual value of the CANRX input pin is disregarded by the MCAN. The
transmitted messages can be monitored at the CANTX pin.
48.5.1.9.2. Internal Loop Back Mode
Internal Loop Back mode is entered by setting bits MCAN_TEST.LBCK and MCAN_CCCR.MON. This
mode can be used for a “Hot Selftest”, meaning the MCAN can be tested without affecting a running
CAN system connected to the pins CANTX and CANRX. In this mode, pin CANRX is disconnected from
the MCAN, and pin CANTX is held recessive. The figure below shows the connection of CANTX and
CANRX to the MCAN when Internal Loop Back mode is enabled.
Figure 48-4. Pin Control in Loop Back Modes
External Loop Back Mode Internal Loop Back Mode
Tx Rx
MCAN

CANRXCANTX
Tx Rx
MCAN

=1
CANRXCANTX
48.5.2. Timestamp Generation
For timestamp generation the MCAN supplies a 16-bit wrap-around counter. A prescaler TSCC.TCP
can be configured to clock the counter in multiples of CAN bit times (1…16). The counter is readable
via MCAN_TSCV.TSC. A write access to the Timestamp Counter Value register (MCAN_TSCV) resets
the counter to zero. When the timestamp counter wraps around, interrupt flag MCAN_IR.TSW is set.
On start of frame reception / transmission the counter value is captured and stored into the
timestamp section of an Rx Buffer / Rx FIFO (RXTS[15:0]) or Tx Event FIFO (TXTS[15:0]) element.
By programming bit MCAN_TSCC.TSS an external 16-bit timestamp can be used. See Timestamping
for more details.
48.5.3. Timeout Counter
To signal timeout conditions for Rx FIFO 0, Rx FIFO 1, and the Tx Event FIFO, the MCAN supplies
a 16-bit Timeout Counter. It operates as down-counter and uses the same prescaler controlled by
TSCC.TCP as the Timestamp Counter. The Timeout Counter is configured via the Timeout Counter
Configuration register (MCAN_TOCC). The actual counter value can be read from MCAN_TOCV.TOC.
The Timeout Counter can only be started while MCAN_CCCR.INIT = ‘0’. It is stopped when
MCAN_CCCR.INIT = ‘1’, e.g. when the MCAN enters Bus_Off state.

----- datasheet p1435 -----
[[page 1435]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1435
The operating mode is selected by MCAN_TOCC.TOS. When operating in Continuous mode, the
counter starts when MCAN_CCCR.INIT is reset. A write to MCAN_TOCV presets the counter to the
value configured by MCAN_TOCC.TOP and continues down-counting.
When the Timeout Counter is controlled by one of the FIFOs, an empty FIFO presets the counter to
the value configured by MCAN_TOCC.TOP. Down-counting is started when the first FIFO element is
stored. Writing to MCAN_TOCV has no effect.
When the counter reaches zero, interrupt flag MCAN_IR.TOO is set. In Continuous mode, the counter
is immediately restarted at MCAN_TOCC.TOP.
Note: The clock signal for the Timeout Counter is derived from the CAN Core’s sample point signal.
Therefore the point in time where the Timeout Counter is decremented may vary due to the
synchronization / re-synchronization mechanism of the CAN Core. If the bit rate switch feature in
CAN FD is used, the timeout counter is clocked differently in arbitration and data field.
48.5.4. Rx Handling
The Rx Handler controls the acceptance filtering, the transfer of received messages to the Rx Buffers
or to one of the two Rx FIFOs, as well as the Rx FIFO’s Put and Get Indices.
48.5.4.1. Acceptance Filtering
The MCAN offers the possibility to configure two sets of acceptance filters, one for standard
identifiers and one for extended identifiers. These filters can be assigned to an Rx Buffer or to
Rx FIFO 0,1. For acceptance filtering each list of filters is executed from element #0 until the first
matching element. Acceptance filtering stops at the first matching element. The following filter
elements are not evaluated for this message.
The main features are:
• Each filter element can be configured as
– range filter (from - to)
– filter for one or two dedicated IDs
– classic bit mask filter
• Each filter element is configurable for acceptance or rejection filtering
• Each filter element can be enabled / disabled individually
• Filters are checked sequentially, execution stops with the first matching filter element
Related configuration registers are:
• Global Filter Configuration (MCAN_GFC)
• Standard ID Filter Configuration (MCAN_SIDFC)
• Extended ID Filter Configuration (MCAN_XIDFC)
• Extended ID and Mask (MCAN_XIDAM)
Depending on the configuration of the filter element (SFEC/EFEC) a match triggers one of the
following actions:
• Store received frame in FIFO 0 or FIFO 1
• Store received frame in Rx Buffer
• Store received frame in Rx Buffer and generate pulse at filter event pin
• Reject received frame
• Set High Priority Message interrupt flag (MCAN_IR.HPM)
• Set High Priority Message interrupt flag (MCAN_IR.HPM) and store received frame in FIFO 0 or
FIFO 1

----- datasheet p1436 -----
[[page 1436]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1436
Acceptance filtering is started after the complete identifier has been received. After acceptance
filtering has completed, and if a matching Rx Buffer or Rx FIFO has been found, the Message
Handler starts writing the received message data in portions of 32 bit to the matching Rx Buffer or
Rx FIFO. If the CAN protocol controller has detected an error condition (e.g. CRC error), this message
is discarded with the following impact on the effected Rx Buffer or Rx FIFO:
• Rx Buffer
New Data flag of matching Rx Buffer is not set, but Rx Buffer (partly) overwritten with received
data. For error type, see MCAN_PSR.LEC and MCAN_PSR.DLEC.
• Rx FIFO
Put index of matching Rx FIFO is not updated, but related Rx FIFO element (partly) overwritten
with received data. For error type, see MCAN_PSR.LEC and MCAN_PSR.DLEC. In case the matching
Rx FIFO is operated in Overwrite mode, the boundary conditions described in Rx FIFO Overwrite
Mode have to be considered.
Note: When an accepted message is written to one of the two Rx FIFOs, or into an Rx Buffer,
the unmodified received identifier is stored independent of the filter(s) used. The result of the
acceptance filter process is strongly depending on the sequence of configured filter elements.
48.5.4.1.1. Range Filter
The filter matches for all received frames with Message IDs in the range defined by SF1ID/SF2ID
resp. EF1ID/EF2ID.
There are two possibilities when range filtering is used together with extended frames:
• EFT = “00”: The Message ID of received frames is ANDed with MCAN_XIDAM before the range
filter is applied.
• EFT = “11”: MCAN_XIDAM is not used for range filtering.
48.5.4.1.2. Filter for Specific IDs
A filter element can be configured to filter for one or two specific Message IDs. To filter for one
specific Message ID, the filter element has to be configured with SF1ID = SF2ID resp. EF1ID = EF2ID.
48.5.4.1.3. Classic Bit Mask Filter
Classic bit mask filtering is intended to filter groups of Message IDs by masking single bits of a
received Message ID. With classic bit mask filtering SF1ID/EF1ID is used as Message ID filter, while
SF2ID/EF2ID is used as filter mask.
A zero bit at the filter mask will mask out the corresponding bit position of the configured ID filter,
e.g. the value of the received Message ID at that bit position is not relevant for acceptance filtering.
Only those bits of the received Message ID where the corresponding mask bits are one are relevant
for acceptance filtering.
In case all mask bits are one, a match occurs only when the received Message ID and the Message ID
filter are identical. If all mask bits are zero, all Message IDs match.
48.5.4.1.4. Standard Message ID Filtering
The figure below shows the flow for standard Message ID (11-bit Identifier) filtering. The Standard
Message ID Filter element is described in Standard Message ID Filter Element.
Controlled by MCAN_GFC and MCAN_SIDFC Message ID, Remote Transmission Request bit (RTR),
and the Identifier Extension bit (IDE) of received frames are compared against the list of configured
filter elements.

----- datasheet p1437 -----
[[page 1437]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1437
Figure 48-5. Standard Message ID Filter Path
receive filter list enabled
valid frame received
11 / 29 bit identifier
remote frame
11 bit
reject remote frames
discard frame
match filter element #0
match filter element #MCAN_SIDFC.LSS
yes
no
accept non-matching frames
acceptance / rejection
accept
reject
MCAN_SIDFC.LSS[7:0] > 0
MCAN_GFC.ANFS [1] = ‘0’
MCAN_GFC.RRFS = ‘1’
MCAN_GFC.RRFS = ‘0’
29 bit
MCAN_SIDFC.LSS[7:0] = 0
MCAN.GFC.ANFS[1] = ‘1’
no
yes
no
yes
yes
FIFO selected and 
target FIFO full (blocking)
no
store frame
Extended Message ID Filtering
The figure below shows the flow for extended Message ID (29-bit Identifier) filtering. The Extended
Message ID Filter element is described in Extended Message ID Filter Element.
Controlled by MCAN_GFC and MCAN_XIDFC Message ID, Remote Transmission Request bit (RTR),
and the Identifier Extension bit (IDE) of received frames are compared against the list of configured
filter elements.
MCAN_XIDAM is ANDed with the received identifier before the filter list is executed.

----- datasheet p1438 -----
[[page 1438]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1438
Figure 48-6. Extended Message ID Filter Path
valid frame received
11 / 29 bit identifier
remote frame
29 bit
reject remote frames
discard frame
match filter element #0
match filter element #MCAN_XIDFC.LSE
yes
no
accept non-matching frames
acceptance / rejection
accept
reject
receive filter list enabled
MCAN_XIDFC.LSE[6:0] > 0
MCAN_GFC.ANFE[1] = ‘0’
MCAN_GFC.RRFE = ‘1’
MCAN_GFC.RRFE = ‘0’
11 bit
MCAN_XIDFC.LSE[6:0] = 0
MCAN_GFC.ANFE[1] = ‘1’
no
yes
no
yes
yes
no
store frame
FIFO selected and
no target FIFO full (blocking)
48.5.4.2. Rx FIFOs
Rx FIFO 0 and Rx FIFO 1 can be configured to hold up to 64 elements each. Configuration of the
two Rx FIFOs is done via the Rx FIFO 0 Configuration register (MCAN_RXF0C) and the Rx FIFO 1
Configuration register (MCAN_RXF1C).
Received messages that passed acceptance filtering are transferred to the Rx FIFO as configured by
the matching filter element. For a description of the filter mechanisms available for Rx FIFO 0 and Rx
FIFO 1, see Acceptance Filtering. The Rx FIFO element is described in Rx Buffer and FIFO Element.
To avoid an Rx FIFO overflow, the Rx FIFO watermark can be used. When the Rx FIFO fill level
reaches the Rx FIFO watermark configured by MCAN_RXFnC.FnWM, interrupt flag MCAN_IR.RFnW is
set. When the Rx FIFO Put Index reaches the Rx FIFO Get Index, an Rx FIFO Full condition is signalled
by MCAN_RXFnS.FnF. In addition, the interrupt flag MCAN_IR.RFnF is set.

----- datasheet p1439 -----
[[page 1439]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1439
Figure 48-7. Rx FIFO Status
0
1
2
34
5
6
Fill Level
Get Index
Put Index
MCAN_RXFnS.FnFL
MCAN_RXFnS.FnGI
MCAN_RXFnS.FnPI
7
When reading from an Rx FIFO, Rx FIFO Get Index MCAN_RXFnS.FnGI × FIFO Element Size has to be
added to the corresponding Rx FIFO start address MCAN_RXFnC.FnSA.
Table 48-2. Rx Buffer / FIFO Element Size
MCAN_RXESC.RBDS[2:0]
MCAN_RXESC.FnDS[2:0]
Data Field
[bytes]
FIFO Element Size
[RAM words]
0 8 4
1 12 5
2 16 6
3 20 7
4 24 8
5 32 10
6 48 14
7 64 18
48.5.4.2.1. Rx FIFO Blocking Mode
The Rx FIFO Blocking mode is configured by MCAN_RXFnC.FnOM = ‘0’. This is the default operating
mode for the Rx FIFOs.
When an Rx FIFO full condition is reached (MCAN_RXFnS.FnPI = MCAN_RXFnS.FnGI), no further
messages are written to the corresponding Rx FIFO until at least one message has been read
out and the Rx FIFO Get Index has been incremented. An Rx FIFO full condition is signalled by
MCAN_RXFnS.FnF = ‘1’. In addition, the interrupt flag MCAN_IR.RFnF is set.
In case a message is received while the corresponding Rx FIFO is full, this message is discarded
and the message lost condition is signalled by MCAN_RXFnS.RFnL = ‘1’. In addition, the interrupt flag
MCAN_IR.RFnL is set.
48.5.4.2.2. Rx FIFO Overwrite Mode
The Rx FIFO Overwrite mode is configured by MCAN_RXFnC.FnOM = ‘1’.
When an Rx FIFO full condition (MCAN_RXFnS.FnPI = MCAN_RXFnS.FnGI) is signalled by
MCAN_RXFnS.FnF = ‘1’, the next message accepted for the FIFO will overwrite the oldest FIFO
message. Put and get index are both incremented by one.

----- datasheet p1440 -----
[[page 1440]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1440
When an Rx FIFO is operated in Overwrite mode and an Rx FIFO full condition is signalled, reading
of the Rx FIFO elements should start at least at get index + 1. The reason for that is, that it might
happen, that a received message is written to the Message RAM (put index) while the processor
is reading from the Message RAM (get index). In this case inconsistent data may be read from the
respective Rx FIFO element. Adding an offset to the get index when reading from the Rx FIFO avoids
this problem. The offset depends on how fast the processor accesses the Rx FIFO. The figure below
shows an offset of two with respect to the get index when reading the Rx FIFO. In this case the two
messages stored in element 1 and 2 are lost.
Figure 48-8. Rx FIFO Overflow Handling
0
1
2
34
5
6
Rx FIFO Full
MCAN_RXFnS.FnPI
7
= MCAN_RXFnS.FnGI
0
1
2
34
5
6
Rx FIFO Overwrite
MCAN_RXFnS.FnPI7
= MCAN_RXFnS.FnGI
element 0 overwritten
read Get Index + 2
(MCAN_RXFnS.FnF = ‘1’) (MCAN_RXFnS.FnF = ‘1’)
After reading from the Rx FIFO, the number of the last element read has to be written to the Rx
FIFO Acknowledge Index MCAN_RXFnA.FnA. This increments the get index to that element number.
In case the put index has not been incremented to this Rx FIFO element, the Rx FIFO full condition is
reset (MCAN_RXFnS.FnF = ‘0’).
48.5.4.3. Dedicated Rx Buffers
The MCAN supports up to 64 dedicated Rx Buffers. The start address of the dedicated Rx Buffer
section is configured via MCAN_RXBC.RBSA.
For each Rx Buffer, a Standard or Extended Message ID Filter Element with SFEC / EFEC = 7 and
SFID2 / EFID2[10:9] = 0 has to be configured.
After a received message has been accepted by a filter element, the message is stored into the
Rx Buffer in the Message RAM referenced by the filter element. The format is the same as for
an Rx FIFO element. In addition, the flag MCAN_IR.DRX (Message stored in dedicated Rx Buffer) in
MCAN_IR is set.
Table 48-3. Example Filter Configuration for Rx Buffers
Filter
Element
SFID1[10:0]
EFID1[28:0]
SFID2[10:9]
EFID2[10:9]
SFID2[5:0]
EFID2[5:0]
0 ID message 1 0 0
1 ID message 2 0 1
2 ID message 3 0 2

----- datasheet p1441 -----
[[page 1441]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1441
After the last word of a matching received message has been written to the Message RAM, the
respective New Data flag in the New Data 1 register (MCAN_NDAT1) and New Data 2 register
(MCAN_NDAT2) is set. As long as the New Data flag is set, the respective Rx Buffer is locked against
updates from received matching frames. The New Data flags have to be reset by the processor by
writing a ‘1’ to the respective bit position.
While an Rx Buffer’s New Data flag is set, a Message ID Filter Element referencing this specific
Rx Buffer will not match, causing the acceptance filtering to continue. Following Message ID Filter
Elements may cause the received message to be stored into another Rx Buffer, or into an Rx FIFO, or
the message may be rejected, depending on filter configuration.
48.5.4.3.1. Rx Buffer Handling
• Reset interrupt flag IR.DRX
• Read New Data registers
• Read messages from Message RAM
• Reset New Data flags of processed messages
48.5.4.4. Debug on CAN Support
Debug messages are stored into Rx Buffers. For debug handling three consecutive Rx buffers (e.g.
#61, #62, #63) have to be used for storage of debug messages A, B, and C. The format is the same
as for an Rx Buffer or an Rx FIFO element (see Rx Buffer and FIFO Element).
Advantage: Fixed start address for the DMA transfers (relative to MCAN_RXBC.RBSA), no additional
configuration required.
For filtering of debug messages Standard / Extended Filter Elements with SFEC / EFEC = ‘111’ have
to be set up. Messages matching these filter elements are stored into the Rx Buffers addressed by
SFID2 / EFID2[5:0].
After message C has been stored, the DMA request output m_can_dma_req is activated and the
three messages can be read from the Message RAM under DMA control. The RAM words holding the
debug messages will not be changed by the MCAN while m_can_dma_req is activated. The behavior
is similar to that of an Rx Buffer with its New Data flag set.
After the DMA has completed, the MCAN is prepared to receive the next set of debug messages.
48.5.4.4.1. Filtering for Debug Messages
Filtering for debug messages is done by configuring one Standard / Extended Message ID Filter
Element for each of the three debug messages. To enable a filter element to filter for debug
messages SFEC / EFEC has to be programmed to “111”. In this case fields SFID1 / SFID2 and EFID1 /
EFID2 have a different meaning. While SFID2 / EFID2[10:9] controls the debug message handling
state machine, SFID2 / EFID2[5:0] controls the location for storage of a received debug message.
When a debug message is stored, neither the respective New Data flag nor MCAN_IR.DRX are set.
The reception of debug messages can be monitored via RXF1S.DMS.
Table 48-4. Example Filter Configuration for Debug Messages
Filter
Element
SFID1[10:0]
EFID1[28:0]
SFID2[10:9]
EFID2[10:9]
SFID2[5:0]
EFID2[5:0]
0 ID debug message A 1 11 1101
1 ID debug message B 2 11 1110
2 ID debug message C 3 11 1111
48.5.4.4.2. Debug Message Handling
The debug message handling state machine ensures that debug messages are stored to three
consecutive Rx Buffers in the correct order. If some messages are missing, the process is restarted.
The DMA request is activated only when all three debug messages A, B, C have been received in the
correct order.

----- datasheet p1442 -----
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
MCAN_CCCR Tx Buffer Element Frame Transmission
BRSE FDOE FDF BRS
ignored 0 ignored ignored Classic CAN
0 1 0 ignored Classic CAN
0 1 1 ignored FD without bit rate switching
1 1 0 ignored Classic CAN
1 1 1 0 FD without bit rate switching
1 1 1 1 FD with bit rate switching
Note: AUTOSAR requires at least three Tx Queue Buffers and support of transmit cancellation.

----- datasheet p1443 -----
[[page 1443]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1443
The Tx Handler starts a Tx scan to check for the highest priority pending Tx request (Tx Buffer with
lowest Message ID) when MCAN_TXBRP is updated, or when a transmission has been started.
48.5.5.1. Transmit Pause
The transmit pause feature is intended for use in CAN systems where the CAN message identifiers
are (permanently) specified to specific values and cannot easily be changed. These message
identifiers may have a higher CAN arbitration priority than other defined messages, while in a
specific application their relative arbitration priority should be inverse. This may lead to a case
where one ECU sends a burst of CAN messages that cause another ECU’s CAN messages to be
delayed because that other messages have a lower CAN arbitration priority.
If e.g. CAN ECU-1 has the transmit pause feature enabled and is requested by its application
software to transmit four messages, it will, after the first successful message transmission, wait
for two CAN bit times of bus idle before it is allowed to start the next requested message. If there
are other ECUs with pending messages, those messages are started in the idle time, they would not
need to arbitrate with the next message of ECU-1. After having received a message, ECU-1 is allowed
to start its next transmission as soon as the received message releases the CAN bus.
The transmit pause feature is controlled by bit MCAN_CCCR.TXP. If the bit is set, the MCAN will,
each time it has successfully transmitted a message, pause for two CAN bit times before starting the
next transmission. This enables other CAN nodes in the network to transmit messages even if their
messages have lower prior identifiers. Default is transmit pause disabled (MCAN_CCCR.TXP = ‘0’).
This feature looses up burst transmissions coming from a single node and it protects against
“babbling idiot” scenarios where the application program erroneously requests too many
transmissions.
48.5.5.2. Dedicated Tx Buffers
Dedicated Tx Buffers are intended for message transmission under complete control of the
processor. Each dedicated Tx Buffer is configured with a specific Message ID. In case that multiple
Tx Buffers are configured with the same Message ID, the Tx Buffer with the lowest buffer number is
transmitted first.
If the data section has been updated, a transmission is requested by an Add Request via
MCAN_TXBAR.ARn. The requested messages arbitrate internally with messages from an optional
Tx FIFO or Tx Queue and externally with messages on the CAN bus, and are sent out according to
their Message ID.
A dedicated Tx Buffer allocates Element Size 32-bit words in the Message RAM (see the table below).
Therefore the start address of a dedicated Tx Buffer in the Message RAM is calculated by adding
transmit buffer index (0…31) × Element Size to the Tx Buffer Start Address TXBC.TBSA.
Table 48-6. Tx Buffer / FIFO / Queue Element Size
TXESC.TBDS[2:0] Data Field
[bytes]
Element Size
[RAM words]
0 8 4
1 12 5
2 16 6
3 20 7
4 24 8
5 32 10
6 48 14
7 64 18
48.5.5.3. Tx FIFO
Tx FIFO operation is configured by programming MCAN_TXBC.TFQM to ‘0’. Messages stored in the
Tx FIFO are transmitted starting with the message referenced by the Get Index MCAN_TXFQS.TFGI.

----- datasheet p1444 -----
[[page 1444]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1444
After each transmission the Get Index is incremented cyclically until the Tx FIFO is empty. The Tx
FIFO enables transmission of messages with the same Message ID from different Tx Buffers in the
order these messages have been written to the Tx FIFO. The MCAN calculates the Tx FIFO Free Level
MCAN_TXFQS.TFFL as difference between Get and Put Index. It indicates the number of available
(free) Tx FIFO elements.
New transmit messages have to be written to the Tx FIFO starting with the Tx Buffer referenced by
the Put Index MCAN_TXFQS.TFQPI. An Add Request increments the Put Index to the next free Tx
FIFO element. When the Put Index reaches the Get Index, Tx FIFO Full (MCAN_TXFQS.TFQF = ‘1’) is
signalled. In this case no further messages should be written to the Tx FIFO until the next message
has been transmitted and the Get Index has been incremented.
When a single message is added to the Tx FIFO, the transmission is requested by writing a ‘1’ to the
TXBAR bit related to the Tx Buffer referenced by the Tx FIFO’s Put Index.
When multiple (n) messages are added to the Tx FIFO, they are written to n consecutive Tx Buffers
starting with the Put Index. The transmissions are then requested via MCAN_TXBAR. The Put Index
is then cyclically incremented by n. The number of requested Tx buffers should not exceed the
number of free Tx Buffers as indicated by the Tx FIFO Free Level.
When a transmission request for the Tx Buffer referenced by the Get Index is cancelled, the Get
Index is incremented to the next Tx Buffer with pending transmission request and the Tx FIFO Free
Level is recalculated. When transmission cancellation is applied to any other Tx Buffer, the Get Index
and the FIFO Free Level remain unchanged.
A Tx FIFO element allocates Element Size 32-bit words in the Message RAM (see the table Table
48-6). Therefore the start address of the next available (free) Tx FIFO Buffer is calculated by adding
Tx FIFO/Queue Put Index MCAN_TXFQS.TFQPI (0…31) × Element Size to the Tx Buffer Start Address
MCAN_TXBC.TBSA.
48.5.5.4. Tx Queue
Tx Queue operation is configured by programming MCAN_TXBC.TFQM to ‘1’. Messages stored in the
Tx Queue are transmitted starting with the message with the lowest Message ID (highest priority). In
case that multiple Queue Buffers are configured with the same Message ID, the Queue Buffer with
the lowest buffer number is transmitted first.
New messages have to be written to the Tx Buffer referenced by the Put Index MCAN_TXFQS.TFQPI.
An Add Request cyclically increments the Put Index to the next free Tx Buffer. In case that the Tx
Queue is full (MCAN_TXFQS.TFQF = ‘1’), the Put Index is not valid and no further message should be
written to the Tx Queue until at least one of the requested messages has been sent out or a pending
transmission request has been cancelled.
The application may use register MCAN_TXBRP instead of the Put Index and may place messages to
any Tx Buffer without pending transmission request.
A Tx Queue Buffer allocates Element Size 32-bit words in the Message RAM (see the table Tx Buffer /
FIFO / Queue Element Size). Therefore the start address of the next available (free) Tx Queue Buffer
is calculated by adding Tx FIFO/Queue Put Index MCAN_TXFQS.TFQPI (0…31) × Element Size to the Tx
Buffer Start Address MCAN_TXBC.TBSA.
48.5.5.5. Mixed Dedicated Tx Buff
[...trimmed for sample render...]

----- datasheet p1445 -----
[[page 1445]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1445
Figure 48-10. Example of Mixed Configuration Dedicated Tx Buffers / Tx FIFO
ID3 ID15 ID8 ID24 ID4 ID2
01 23456789
Dedicated Tx Buffers Tx FIFO 
.3.2.14 . . 6.5
Get Index Put Index
Buffer Index
Tx Sequence
Tx prioritization:
• Scan dedicated Tx Buffers and oldest pending Tx FIFO Buffer (referenced by MCAN_TXFS.TFGI)
• Buffer with lowest Message ID gets highest priority and is transmitted next
48.5.5.6. Mixed Dedicated Tx Buffers / Tx Queue
In this case the Tx Buffers section in the Message RAM is subdivided into a set of dedicated Tx
Buffers and a Tx Queue. The number of dedicated Tx Buffers is configured by MCAN_TXBC.NDTB.
The number of Tx Queue Buffers is configured by MCAN_TXBC.TFQS. In case MCAN_TXBC.TFQS is
programmed to zero, only dedicated Tx Buffers are used.
Figure 48-11. Example of Mixed Configuration Dedicated Tx Buffers / Tx Queue
ID3 ID15 ID8 ID24 ID4 ID2
01 23456789
Dedicated Tx Buffers Tx Queue 
.1.3.2 4.. 6.5
Put Index
Buffer Index
Tx Sequence
Tx prioritization:
• Scan all Tx Buffers with activated transmission request
• Tx Buffer with lowest Message ID gets highest priority and is transmitted next
48.5.5.7. Transmit Cancellation
The MCAN supports transmit cancellation. This feature is especially intended for gateway
applications and AUTOSAR-based applications. To cancel a requested transmission from a dedicated
Tx Buffer or a Tx Queue Buffer, the processor has to write a ‘1’ to the corresponding bit position
(=number of Tx Buffer) of register MCAN_TXBCR. Transmit cancellation is not intended for Tx FIFO
operation.
Successful cancellation is signalled by setting the corresponding bit of register MCAN_TXBCF to ‘1’.
In case a transmit cancellation is requested while a transmission from a Tx Buffer is already
ongoing, the corresponding TXBRP bit remains set as long as the transmission is in progress. If
the transmission was successful, the corresponding MCAN_TXBTO and MCAN_TXBCF bits are set. If
the transmission was not successful, it is not repeated and only the corresponding MCAN_TXBCF bit
is set.

----- datasheet p1446 -----
[[page 1446]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1446
Note: In case a pending transmission is cancelled immediately before this transmission could have
been started, there follows a short time window where no transmission is started even if another
message is also pending in this node. This may enable another node to transmit a message which
may have a lower priority than the second message in this node.
48.5.5.8. Tx Event Handling
To support Tx event handling the MCAN has implemented a Tx Event FIFO. After the MCAN has
transmitted a message on the CAN bus, Message ID and timestamp are stored in a Tx Event FIFO
element. To link a Tx event to a Tx Event FIFO element, the Message Marker from the transmitted Tx
Buffer is copied into the Tx Event FIFO element.
The Tx Event FIFO can be configured to a maximum of 32 elements. The Tx Event FIFO element is
described in Debug on CAN Support.
When a Tx Event FIFO full condition is signalled by IR.TEFF, no further elements are written to the Tx
Event FIFO until at least one element has been read out and the Tx Event FIFO Get Index has been
incremented. In case a Tx event occurs while the Tx Event FIFO is full, this event is discarded and
interrupt flag MCAN_IR.TEFL is set.
To avoid a Tx Event FIFO overflow, the Tx Event FIFO watermark can be used. When the Tx Event
FIFO fill level reaches the Tx Event FIFO watermark configured by MCAN_TXEFC.EFWM, interrupt flag
MCAN_IR.TEFW is set.
When reading from the Tx Event FIFO, two times the Tx Event FIFO Get Index MCAN_TXEFS.EFGI has
to be added to the Tx Event FIFO start address MCAN_TXEFC.EFSA.
48.5.6. FIFO Acknowledge Handling
The Get Indices of Rx FIFO 0, Rx FIFO 1, and the Tx Event FIFO are controlled by writing
to the corresponding FIFO Acknowledge Index in the registers MCAN_RXF0A, MCAN_RXF1A and
MCAN_TXEFA. Writing to the FIFO Acknowledge Index will set the FIFO Get Index to the FIFO
Acknowledge Index plus one and thereby updates the FIFO Fill Level. There are two use cases:
When only a single element has been read from the FIFO (the one being pointed to by the Get
Index), this Get Index value is written to the FIFO Acknowledge Index.
When a sequence of elements has been read from the FIFO, it is sufficient to write the FIFO
Acknowledge Index only once at the end of that read sequence (value: Index of the last element
read), to update the FIFO’s Get Index.
Due to the fact that the processor has free access to the MCAN’s Message RAM, special care has to
be taken when reading FIFO elements in an arbitrary order (Get Index not considered). This might
be useful when reading a High Priority Message from one of the two Rx FIFOs. In this case the FIFO’s
Acknowledge Index should not be written because this would set the Get Index to a wrong position
and also alters the FIFO’s Fill Level. In this case some of the older FIFO elements would be lost.
Note: The application has to ensure that a valid value is written to the FIFO Acknowledge Index. The
MCAN does not check for erroneous values.
48.5.7. Message RAM
48.5.7.1. Message RAM Configuration
The Message RAM has a width of 32 bits. The MCAN module can be configured to allocate up to
4352 words in the Message RAM. It is not necessary to configure each of the sections listed in the
figure below, nor is there any restriction with respect to the sequence of the sections.
When operated in CAN FD mode, the re
[...trimmed for sample render...]

----- datasheet p1447 -----
[[page 1447]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1447
Figure 48-12. Message RAM Configuration
Rx FIFO 0
Rx FIFO 1
Tx Buffers
Tx Event FIFO
11-bit Filter
29-bit Filter
max. 4352 words
0 to 64 elements / 0 to 1152 words
0 to 64 elements / 0 to 1152 words
0 to 32 elements / 0 to 576 words
0 to 32 elements / 0 to 64 words
0 to 128 elements / 0 to 128 words
0 to 64 elements / 0 to 128 words
32 bits
MCAN_RXF0C.F0SA
MCAN_RXF1C.F1SA
MCAN_TXBC.TBSA
MCAN_TXEFC.EFSA
MCAN_SIDFC.FLSSA
MCAN_XIDFC.FLESA
Start Address
Rx Buffers 0 to 64 elements / 0 to 1152 words
MCAN_RXBC.RBSA
When the MCAN addresses the Message RAM, it addresses 32-bit words, not single bytes. The
configurable start addresses are 32-bit word addresses; i.e., only bits 15 to 2 are evaluated, the two
least significant bits are ignored.
Note: The MCAN does not check for erroneous configuration of the Message RAM. The
configuration of the start addresses of the different sections and the number of elements of each
section must be checked carefully to avoid falsification or loss of data.
48.5.7.2. Rx Buffer and FIFO Element
Up to 64 Rx Buffers and two Rx FIFOs can be configured in the Message RAM. Each Rx FIFO section
can be configured to store up to 64 received messages. The structure of a Rx Buffer / FIFO element
is shown in the table below. The element size can be configured for storage of CAN FD messages
with up to 64 bytes data field via register MCAN_RXESC.
Table 48-7. Rx Buffer and FIFO Element
31 24 23 16 15 8 7 0
R0 ESI XTD RTR ID[28:0]
R1 ANMF FIDX[6:0] – FDF BRS DLC[3:0] RXTS[15:0]
R2 DB3[7:0] DB2[7:0] DB1[7:0] DB0[7:0]
R3 DB7[7:0] DB6[7:0] DB5[7:0] DB4[7:0]
... ... ... ... ...
Rn DBm[7:0] DBm-1[7:0] DBm-2[7:0] DBm-3[7:0]
• R0 Bit 31 ESI: Error State Indicator
0: Transmitting node is error active.
1: Transmitting node is error passive.
• R0 Bit 30 XTD: Extended Identifier
Signals to the processor whether the received frame has a standard or extended identifier.
0: 11-bit standard identifier.
1: 29-bit extended identifier.

----- datasheet p1448 -----
[[page 1448]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1448
• R0 Bit 29 RTR: Remote Transmission Request
Signals to the processor whether the received frame is a data frame or a remote frame.
0: Received frame is a data frame.
1: Received frame is a remote frame.
Note: There are no remote frames in CAN FD format. In case a CAN FD frame was received (FDF =
1), bit RTR reflects the state of the reserved bit r1.
• R0 Bits 28:0 ID[28:0]: Identifier
Standard or extended identifier depending on bit XTD. A standard identifier is stored into ID[28:18].
• R1 Bit 31 ANMF: Accepted Non-matching Frame
Acceptance of non-matching frames may be enabled via MCAN_GFC.ANFS and MCAN_GFC.ANFE.
0: Received frame matching filter index FIDX.
1: Received frame did not match any Rx filter element.
• R1 Bits 30:24 FIDX[6:0]: Filter Index
0-127: Index of matching Rx acceptance filter element (invalid if ANMF = ‘1’).
Range is 0 to MCAN_SIDFC.LSS - 1 resp. MCAN_XIDFC.LSE - 1.
• R1 Bit 21 FDF: FD Format
0: Standard frame format.
1: CAN FD frame format (new DLC-coding and CRC).
• R1 Bit 20 BRS: Bit Rate Switch
0: Frame received without bit rate switching.
1: Frame received with bit rate switching.
Note: 
Bits ESI, FDF, and BRS are only evaluated when CAN FD operation is enabled (MCAN_CCCR.FDOE =
1). Bit BRS is only evaluated when in addition MCAN_CCCR.BRSE = 1.
• R1 Bits 19:16 DLC[3:0]: Data Length Code
0-8: CAN + CAN FD: received frame has 0-8 data bytes.
9-15: CAN: received frame has 8 data bytes.
9-15: CAN FD: received frame has 12/16/20/24/32/48/64 data bytes.
• R1 Bits 15:0 RXTS[15:0]: Rx Timestamp
Timestamp Counter value captured on start of frame reception. Resolution depending on
configuration of the Timestamp Counter Prescaler MCAN_TSCC.TCP.
• R2 Bits 31:24 DB3[7:0]: Data Byte 3
• R2 Bits 23:16 DB2[7:0]: Data Byte 2
• R2 Bits 15:8 DB1[7:0]: Data Byte 1
• R2 Bits 7:0 DB0[7:0]: Data Byte 0
• R3 Bits 31:24 DB7[7:0]: Data Byte 7
• R3 Bits 23:16 DB6[7:0]: Data Byte 6
• R3 Bits 15:8 DB5[7:0]: Data Byte 5

----- datasheet p1449 -----
[[page 1449]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1449
• R3 Bits 7:0 DB4[7:0]: Data Byte 4
... ... ...
• Rn Bits 31:24 DBm[7:0]: Data Byte m
• Rn Bits 23:16 DBm-1[7:0]: Data Byte m-1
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
node may optionally transmit the ESI bit recessive, but an error passive node will always transmit
the ESI bit recessive. This feature can be used in gateway applications when a message from an
error passive node is routed to another CAN network.
• T0 Bit 30 XTD: Extended Identifier
0: 11-bit standard identifier.
1: 29-bit extended identifier.
• T0 Bit 29 RTR: Remote Transmission Request
0: Transmit data frame.
1: Transmit remote frame.
Note: When RTR = 1, the MCAN transmits a remote frame according to ISO11898-1, even if
MCAN_CCCR.FDOE enables the transmission in CAN FD format.
• T0 Bits 28:0 ID[28:0]: Identifier

----- datasheet p1450 -----
[[page 1450]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1450
Standard or extended identifier depending on bit XTD. A standard identifier has to be written to
ID[28:18].
• T1 Bits 31:24 MM[7:0]: Message Marker
Written by processor during Tx Buffer configuration. Copied into Tx Event FIFO element for
identification of Tx message status.
• T1 Bit 23 EFC: Event FIFO Control
0: Do not store Tx events.
1: Store Tx events.
• T1 Bit 21 FDF: FD Format
0: Frame transmitted in Classic CAN format
1: Frame transmitted in CAN FD format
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

----- datasheet p1451 -----
[[page 1451]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1451
48.5.7.4. Tx Event FIFO Element
Each element stores information about transmitted messages. By reading the Tx Event FIFO the
processor gets this information in the order the messages were transmitted. Status information
about the Tx Event FIFO can be obtained from register TXEFS.
Table 48-9. Tx Event FIFO Element
31 24 23 16 15 8 7 0
E0 ESI XTD RTR ID[28:0]
E1 MM[7:0] ET
[1:0]
FDF BRS DLC[3:0] TXTS[15:0]
• E0 Bit 31 ESI: Error State Indicator
0: Transmitting node is error active.
1: Transmitting node is error passive.
• E0 Bit 30 XTD: Extended Identifier
0: 11-bit standard identifier.
1: 29-bit extended identifier.
• E0 Bit 29 RTR: Remote Transmission Request
0: Data frame transmitted.
1: Remote frame transmitted.
• E0 Bits 28:0 ID[28:0]: Identifier
Standard or extended identifier depending on bit XTD. A standard identifier is stored into ID[28:18].
• E1 Bits 31:24 MM[7:0]: Message Marker
Copied from Tx Buffer into Tx Event FIFO element for identification of Tx message status.
• E1 Bit 23:22 ET[1:0]: Event Type
0: Reserved
1: Tx event
2: Transmission in spite of cancellation (always set for transmissions in DAR mode)
3: Reserved
• E1 Bit 21 FDF: FD Format
0: Standard frame format.
1: CAN FD frame format (new DLC-coding and CRC).
• E1 Bit 20 BRS: Bit Rate Switch
0: Frame transmitted without bit rate switching.
1: Frame transmitted with bit rate switching.
• E1 Bits 19:16 DLC[3:0]: Data Length Code
0-8: CAN + CAN FD: frame with 0-8 data bytes transmitted.
9-15: CAN: frame with 8 data bytes transmitted.
9-15: CAN FD: frame with 12/16/20/24/32/48/64 data bytes transmitted
• E1 Bits 15:0 TXTS[15:0]: Tx Timestamp

----- datasheet p1452 -----
[[page 1452]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1452
Timestamp Counter value captured on start of frame transmission. Resolution depending on
configuration of the Timestamp Counter Prescaler MCAN_TSCC.TCP.
48.5.7.5. Standard Message ID Filter Element
Up to 128 filter elements can be configured for 11-bit standard IDs. When accessing a Standard
Message ID Filter element, its address is the Filter List Standard Start Address MCAN_SIDFC.FLSSA
plus the index of the filter element (0…127).
Table 48-10. Standard Message ID Filter Element
31 24 23 16 15 8 7 0
S0 SFT[1:0] SFEC
[2:0]
SFID1[10:0] – SFID2[10:0]
• Bits 31:30 SFT[1:0]: Standard Filter Type
0: Range filter from SF1ID to SF2ID (SF2ID ≥ SF1ID)
1: Dual ID filter for SF1ID or SF2ID
2: Classic filter: SF1ID = filter, SF2ID = mask
3: Reserved
• Bit 29:27 SFEC[2:0]: Standard Filter Element Configuration
All enabled filter elements are used for acceptance filtering of standard frames. Acceptance filtering
stops at the first matching enabled filter element or when the end of the filter list is reached. If SFEC
= “100”, “101”, or “110” a match sets interrupt flag MCAN_IR.HPM and, if enabled, an interrupt is
generated. In this case register HPMS is updated with the status of the priority match.
0: Disable filter element
1: Store in Rx FIFO 0 if filter matches
2: Store in Rx FIFO 1 if filter matches
3: Reject ID if filter matches
4: Set priority if filter matches
5: Set priority and store in FIFO 0 if filter matches
6: Set priority and store in FIFO 1 if filter matches
7: Store into Rx Buffer or as debug message, configuration of SFT[1:0] ignored
• Bits 26:16 SFID1[10:0]: Standard Filter ID 1
First ID of standard ID filter element.
When filtering for Rx Buffers or for debug messages this field defines the ID of a standard message
to be stored. The received identifiers must match exactly, no masking mechanism is used.
• Bits 10:0 SFID2[10:0]: Standard Filter ID 2
This field has a different meaning depending on the configuration of SFEC:
• SFEC = “001”...“110”–Second ID of standard ID filter element
• SFEC = “111”–Filter for Rx Buffers or for debug messages
SFID2[10:9] decides whether the received message is stored into an Rx Buffer or treated as message
A, B, or C of the debug message sequence.
0: Store message in a Rx buffer
1: Debug Message A

----- datasheet p1453 -----
[[page 1453]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1453
2: Debug Message B
3: Debug Message C
SFID2[5:0] defines the index of the dedicated Rx Buffer element to which a matching message is
stored.
48.5.7.6. Extended Message ID Filter Element
Up to 64 filter elements can be configured for 29-bit extended IDs. When accessing an Extended
Message ID Filter element, its address is the Filter List Extended Start Address MCAN_XIDFC.FLESA
plus two times the index of the filter element (0…63).
Table 48-11. Extended Message ID Filter Element
31 24 23 16 15 8 7 0
F0 EFEC
[2:0]
EFID1[28:0]
F1 EFT[1:0] – EFID2[28:0]
• F0 Bit 31:29 EFEC[2:0]: Extended Filter Element Configuration
All enabled filter elements are used for acceptance filtering of extended frames. Acceptance filtering
stops at the first matching enabled filter element or when the end of the filter list is reached. If EFEC
= “100”, “101”, or “110”, a match sets the interrupt flag MCAN_IR.HPM and, if enabled, an interrupt is
generated. In this case, register MCAN_HPMS is updated with the status of the priority match.
0: Disable filter element
1: Store in Rx FIFO 0 if filter matches
2: Store in Rx FIFO 1 if filter matches
3: Reject ID if filter matches
4: Set priority if filter matches
5: Set priority and store in FIFO 0 if filter matches
6: Set priority and store in FIFO 1 if filter matches
7: Store into Rx Buffer or as debug message, configuration of EFT[1:0] ignored
• F0 Bits 28:0 EFID1[28:0]: Extended Filter ID 1
First ID of extended ID filter element.
When filtering for Rx Buffers or for debug messages this field defines the ID of an extended
message to be stored. The received identifiers must match exactly, only MCAN_XIDAM masking
mechanism (see Extended Message ID Filtering) is used.
• F1 Bits 31:30 EFT[1:0]: Extended Filter Type
0: Range filter from EF1ID to EF2ID (EF2ID ≥ EF1ID)
1: Dual ID filter for EF1ID or EF2ID
2: Classic filter: EF1ID = filter, EF2ID = mask
3: Range filter from EF1ID to EF2ID (EF2ID ≥ EF1ID), MCAN_XIDAM mask not applied
• F1 Bits 28:0 EFID2[28:0]: Extended Filter ID 2
This field has a different meaning depending on the configuration of EFEC:
• EFEC = “001”...“110”–Second ID of extended ID filter element
• EFEC = “111”–Filter for Rx Buffers or for debug messages

----- datasheet p1454 -----
[[page 1454]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1454
EFID2[10:9] decides whether the received message is stored into an Rx Buffer or treated as message
A, B, or C of the debug message sequence.
0: Store message in an Rx buffer
1: Debug Message A
2: Debug Message B
3: Debug Message C
EFID2[5:0] defines the index of the dedicated Rx Buffer element to which a matching message is
stored.
48.5.8. Hardware Reset Description
After hardware reset, the registers of the MCAN hold the reset values listed in the register
descriptions. Additionally the Bus_Off state is reset and the output CANTX is set to recessive (HIGH).
The value 0x0001 (MCAN_CCCR.INIT = ‘1’) in the CC Control register enables software initialization.
The MCAN does not influence the CAN bus until the processor resets MCAN_CCCR.INIT to ‘0’.
48.5.9. Access to Reserved Register Addresses
In case the application software accesses one of the reserved addresses in the MCAN register map
(read or write access), interrupt flag MCAN_IR.ARA is set and, if enabled, the selected interrupt line is
risen.

----- datasheet p1455 -----
[[page 1455]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1455
48.6. Register Summary
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x00 MCAN_CREL
7:0 DAY[7:0]
15:8 MON[7:0]
23:16 SUBSTEP[3:0] YEAR[3:0]
31:24 REL[3:0] STEP[3:0]
0x04 MCAN_ENDN
7:0 ETV[7:0]
15:8 ETV[15:8]
23:16 ETV[23:16]
31:24 ETV[31:24]
0x08 MCAN_CUST
7:0 CSV[7:0]
15:8 CSV[15:8]
23:16 CSV[23:16]
31:24 CSV[31:24]
0x0C MCAN_DBTP
7:0 DTSEG2[3:0]   DSJW[2:0]
15:8       DTSEG1[4:0]
23:16 TDC     DBRP[4:0]
31:24                
0x10 MCAN_TEST
7:0 RX TX[1:0] LBCK        
15:8                
23:16                
31:24                
0x14 MCAN_RWD
7:0 WDC[7:0]
15:8 WDV[7:0]
23:16                
31:24                
0x18 MCAN_CCCR
7:0 TEST DAR MON CSR CSA ASM CCE INIT
15:8 NISO TXP EFBI PXHD     BRSE FDOE
23:16                
31:24                
0x1C MCAN_NBTP
7:0   NTSEG2[6:0]
15:8 NTSEG1[7:0]
23:16 NBRP[7:0]
31:24 NSJW[6:0] NBRP[8]
0x20 MCAN_TSCC
7:0             TSS[1:0]
15:8                
23:16         TCP[3:0]
31:24                
0x24 MCAN_TSCV
7:0 TSC[7:0]
15:8 TSC[15:8]
23:16                
31:24                
0x28 MCAN_TOCC
7:0           TOS[1:0] ETOC
15:8                
23:16 TOP[7:0]
31:24 TOP[15:8]
0x2C MCAN_TOCV
7:0 TOC[7:0]
15:8 TOC[15:8]
23:16                
31:24                
0x30
...
0x3F
Reserved                  
0x40 MCAN_ECR
7:0 TEC[7:0]
15:8 RP REC[6:0]
23:16 CEL[7:0]
31:24                
0x44 MCAN_PSR
7:0 BO EW EP ACT[1:0] LEC[2:0]
15:8   PXE RFDF RBRS RESI DLEC[2:0]
23:16   TDCV[6:0]
31:24

----- datasheet p1456 -----
[[page 1456]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1456
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x48 MCAN_TDCR
7:0   TDCF[6:0]
15:8   TDCO[6:0]
23:16                
31:24                
0x4C
...
0x4F
Reserved                  
0x50 MCAN_IR
7:0 RF1L RF1F RF1W RF1N RF0L RF0F RF0W RF0N
15:8 TEFL TEFF TEFW TEFN TFE TCF TC HPM
23:16 EP ELO     DRX TOO MRAF TSW
31:24     ARA PED PEA WDI BO EW
0x54 MCAN_IE
7:0 RF1LE RF1FE RF1WE RF1NE RF0LE RF0FE RF0WE RF0NE
15:8 TEFLE TEFFE TEFWE TEFNE TFEE TCFE TCE HPME
23:16 EPE ELOE     DRXE TOOE MRAFE TSWE
31:24     ARAE PEDE PEAE WDIE BOE EWE
0x58 MCAN_ILS
7:0 RF1LL RF1FL RF1WL RF1NL RF0LL RF0FL RF0WL RF0NL
15:8 TEFLL TEFFL TEFWL TEFNL TFEL TCFL TCL HPML
23:16 EPL ELOL     DRXL TOOL MRAFL TSWL
31:24     ARAL PEDL PEAL WDIL BOL EWL
0x5C MCAN_ILE
7:0             EINT1 EINT0
15:8                
23:16                
31:24                
0x60
...
0x7F
Reserved                  
0x80 MCAN_GFC
7:0     ANFS[1:0] ANFE[1:0] RRFS RRFE
15:8                
23:16                
31:24                
0x84 MCAN_SIDFC
7:0 FLSSA[5:0]    
15:8 FLSSA[13:6]
23:16 LSS[7:0]
31:24                
0x88 MCAN_XIDFC
7:0 FLESA[5:0]    
15:8 FLESA[13:6]
23:16   LSE[6:0]
31:24                
0x8C
...
0x8F
Reserved                  
0x90 MCAN_XIDAM
7:0 EIDM[7:0]
15:8 EIDM[15:8]
23:16 EIDM[23:16]
31:24       EIDM[28:24]
0x94 MCAN_HPMS
7:0 MSI[1:0] BIDX[5:0]
15:8 FLST FIDX[6:0]
23:16                
31:24                
0x98 MCAN_NDAT1
7:0 ND7 ND6 ND5 ND4 ND3 ND2 ND1 ND0
15:8 ND15 ND14 ND13 ND12 ND11 ND10 ND9 ND8
23:16 ND23 ND22 ND21 ND20 ND19 ND18 ND17 ND16
31:24 ND31 ND30 ND29 ND28 ND27 ND26 ND25 ND24
0x9C MCAN_NDAT2
7:0 ND39 ND38 ND37 ND36 ND35 ND34 ND33 ND32
15:8 ND47 ND46 ND45 ND44 ND43 ND42 ND41 ND40
23:16 ND55 ND54 ND53 ND52 ND51 ND50 ND49 ND48
31:24 ND63 ND62 ND61 ND60 ND59 ND58 ND57 ND56

----- datasheet p1457 -----
[[page 1457]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1457
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0xA0 MCAN_RXF0C
7:0 F0SA[5:0]    
15:8 F0SA[13:6]
23:16   F0S[6:0]
31:24 F0OM F0WM[6:0]
0xA4 MCAN_RXF0S
7:0   F0FL[6:0]
15:8     F0GI[5:0]
23:16     F0PI[5:0]
31:24             RF0L F0F
0xA8 MCAN_RXF0A
7:0     F0AI[5:0]
15:8                
23:16                
31:24                
0xAC MCAN_RXBC
7:0 RBSA[5:0]    
15:8 RBSA[13:6]
23:16                
31:24                
0xB0 MCAN_RXF1C
7:0 F1SA[5:0]    
15:8 F1SA[13:6]
23:16   F1S[6:0]
31:24 F1OM F1WM[6:0]
0xB4 MCAN_RXF1S
7:0   F1FL[6:0]
15:8     F1GI[5:0]
23:16     F1PI[5:0]
31:24 DMS[1:0]         RF1L F1F
0xB8 MCAN_RXF1A
7:0     F1AI[5:0]
15:8                
23:16                
31:24                
0xBC MCAN_RXESC
7:0   F1DS[2:0]   F0DS[2:0]
15:8           RBDS[2:0]
23:16                
31:24                
0xC0 MCAN_TXBC
7:0 TBSA[5:0]    
15:8 TBSA[13:6]
23:16     NDTB[5:0]
31:24   TFQM TFQS[5:0]
0xC4 MCAN_TXFQS
7:0     TFFL[5:0]
15:8       TFGI[4:0]
23:16     TFQF TFQPI[4:0]
31:24                
0xC8 MCAN_TXESC
7:0           TBDS[2:0]
15:8                
23:16                
31:24                
0xCC MCAN_TXBRP
7:0 TRP7 TRP6 TRP5 TRP4 TRP3 TRP2 TRP1 TRP0
15:8 TRP15 TRP14 TRP13 TRP12 TRP11 TRP10 TRP9 TRP8
23:16 TRP23 TRP22 TRP21 TRP20 TRP19 TRP18 TRP17 TRP16
31:24 TRP31 TRP30 TRP29 TRP28 TRP27 TRP26 TRP25 TRP24
0xD0 MCAN_TXBAR
7:0 AR7 AR6 AR5 AR4 AR3 AR2 AR1 AR0
15:8 AR15 AR14 AR13 AR12 AR11 AR10 AR9 AR8
23:16 AR23 AR22 AR21 AR20 AR19 AR18 AR17 AR16
31:24 AR31 AR30 AR29 AR28 AR27 AR26 AR25 AR24
0xD4 MCAN_TXBCR
7:0 CR7 CR6 CR5 CR4 CR3 CR2 CR1 CR0
15:8 CR15 CR14 CR13 CR12 CR11 CR10 CR9 CR8
23:16 CR23 CR22 CR21 CR20 CR19 CR18 CR17 CR16
31:24 CR31 CR30 CR29 CR28 CR27 CR26 CR25 CR24
0xD8 MCAN_TXBTO
7:0 TO7 TO6 TO5 TO4 TO3 TO2 TO1 TO0
15:8 TO15 TO14 TO13 TO12 TO11 TO10 TO9 TO8
23:16 TO23 TO22 TO21 TO20 TO19 TO18 TO17 TO16
31:24 TO31 TO30 TO29 TO28 TO27 TO26 TO25 TO24

----- datasheet p1458 -----
[[page 1458]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1458
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0xDC MCAN_TXBCF
7:0 CF7 CF6 CF5 CF4 CF3 CF2 CF1 CF0
15:8 CF15 CF14 CF13 CF12 CF11 CF10 CF9 CF8
23:16 CF23 CF22 CF21 CF20 CF19 CF18 CF17 CF16
31:24 CF31 CF30 CF29 CF28 CF27 CF26 CF25 CF24
0xE0 MCAN_TXBTIE
7:0 TIE7 TIE6 TIE5 TIE4 TIE3 TIE2 TIE1 TIE0
15:8 TIE15 TIE14 TIE13 TIE12 TIE11 TIE10 TIE9 TIE8
23:16 TIE23 TIE22 TIE21 TIE20 TIE19 TIE18 TIE17 TIE16
31:24 TIE31 TIE30 TIE29 TIE28 TIE27 TIE26 TIE25 TIE24
0xE4 MCAN_TXBCIE
7:0 CFIE7 CFIE6 CFIE5 CFIE4 CFIE3 CFIE2 CFIE1 CFIE0
15:8 CFIE15 CFIE14 CFIE13 CFIE12 CFIE11 CFIE10 CFIE9 CFIE8
23:16 CFIE23 CFIE22 CFIE21 CFIE20 CFIE19 CFIE18 CFIE17 CFIE16
31:24 CFIE31 CFIE30 CFIE29 CFIE28 CFIE27 CFIE26 CFIE25 CFIE24
0xE8
...
0xEF
Reserved                  
0xF0 MCAN_TXEFC
7:0 EFSA[5:0]    
15:8 EFSA[13:6]
23:16     EFS[5:0]
31:24     EFWM[5:0]
0xF4 MCAN_TXEFS
7:0     EFFL[5:0]
15:8       EFGI[4:0]
23:16       EFPI[4:0]
31:24             TEFL EFF
0xF8 MCAN_TXEFA
7:0       EFAI[4:0]
15:8                
23:16                
31:24

----- datasheet p1459 -----
[[page 1459]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1459
48.6.1. MCAN Core Release Register
Name:  MCAN_CREL
Offset:  0x00
Reset:  0x32150320
Property:  Read-only
Due to clock domain crossing, there is a delay between when a register bit or field is written and
when the related status register bits are updated.
Note: For revision A silicon the reset value is 0x30130506.
Bit  31 30 29 28 27 26 25 24  
  REL[3:0] STEP[3:0]  
Access  R R R R R R R R  
Reset  x x x x x x x x  
Bit  23 22 21 20 19 18 17 16  
  SUBSTEP[3:0] YEAR[3:0]  
Access  R R R R R R R R  
Reset  x x x x x x x x  
Bit  15 14 13 12 11 10 9 8  
  MON[7:0]  
Access  R R R R R R R R  
Reset  x x x x x x x x  
Bit  7 6 5 4 3 2 1 0  
  DAY[7:0]  
Access  R R R R R R R R  
Reset  x x x x x x x x  
Bits 31:28 – REL[3:0] Core Release
One digit, BCD-coded.
Bits 27:24 – STEP[3:0] Step of Core Release
One digit, BCD-coded.
Bits 23:20 – SUBSTEP[3:0] Sub-step of Core Release
One digit, BCD-coded.
Bits 19:16 – YEAR[3:0] Timestamp Year
One digit, BCD-coded. This field is set by generic parameter on MCAN synthesis.
Bits 15:8 – MON[7:0] Timestamp Month
Two digits, BCD-coded. This field is set by generic parameter on MCAN synthesis.
Bits 7:0 – DAY[7:0] Timestamp Day
Two digits, BCD-coded. This field is set by generic parameter on MCAN synthesis.

----- datasheet p1460 -----
[[page 1460]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1460
48.6.2. MCAN Endian Register
Name:  MCAN_ENDN
Offset:  0x04
Reset:  0x87654321
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  ETV[31:24]  
Access  R R R R R R R R  
Reset  1 0 0 0 0 1 1 1  
Bit  23 22 21 20 19 18 17 16  
  ETV[23:16]  
Access  R R R R R R R R  
Reset  0 1 1 0 0 1 0 1  
Bit  15 14 13 12 11 10 9 8  
  ETV[15:8]  
Access  R R R R R R R R  
Reset  0 1 0 0 0 0 1 1  
Bit  7 6 5 4 3 2 1 0  
  ETV[7:0]  
Access  R R R R R R R R  
Reset  0 0 1 0 0 0 0 1  
Bits 31:0 – ETV[31:0] Endianness Test Value
The endianness test value is 0x87654321.

----- datasheet p1461 -----
[[page 1461]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1461
48.6.3. MCAN Customer Register
Name:  MCAN_CUST
Offset:  0x08
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  CSV[31:24]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  CSV[23:16]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  CSV[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  CSV[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 31:0 – CSV[31:0] Customer-specific Value
Customer-specific value.

----- datasheet p1462 -----
[[page 1462]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1462
48.6.4. MCAN Data Bit Timing and Prescaler Register
Name:  MCAN_DBTP
Offset:  0x0C
Reset:  0x00000A33
Property:  Read/Write
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
The CAN bit time may be programmed in the range of 4 to 25 time quanta. The CAN time quantum
may be programmed in the range of 1 to 32 CAN core clock periods. tq = (DBRP + 1) CAN core clock
periods.
DTSEG1 is the sum of Prop_Seg and Phase_Seg1. DTSEG2 is Phase_Seg2.
Therefore the length of the bit time is (programmed values) [DTSEG1 + DTSEG2 + 3] tq
or (functional values) [Sync_Seg + Prop_Seg + Phase_Seg1 + Phase_Seg2] tq.
The Information Processing Time (IPT) is zero, meaning the data for the next bit is available at the
first clock edge after the sample point.
With a CAN core clock frequency of 8 MHz, the reset value of 0x00000A33 configures the MCAN for a
fast bit rate of 500 kbit/s.
The bit rate configured for the CAN FD data phase via MCAN_DBTP must be higher than or equal to
the bit rate configured for the arbitration phase via MCAN_NBTP.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  TDC     DBRP[4:0]  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
        DTSEG1[4:0]  
Access  R/W R/W R/W R/W R/W  
Reset  0 1 0 1 0  
Bit  7 6 5 4 3 2 1 0  
  DTSEG2[3:0]   DSJW[2:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 1 1 0 1 1  
Bit 23 – TDC Transmitter Delay Compensation
0 (DISABLED): Transmitter Delay Compensation disabled.
1 (ENABLED): Transmitter Delay Compensation enabled.
Bits 20:16 – DBRP[4:0] Data Bit Rate Prescaler
The value by which the peripheral clock is divided for generating the bit time quanta. The bit time is
built up from a multiple of this quanta. Valid values for the Bit Rate Prescaler are  0 to 31. The actual
interpretation by the hardware of this value is such that one more than the value programmed here
is used.

----- datasheet p1463 -----
[[page 1463]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1463
Bits 12:8 – DTSEG1[4:0] Data Time Segment Before Sample Point
0: Forbidden.
1 to 31: The duration of time segment is tq x (DTSEG1 + 1).
Bits 7:4 – DTSEG2[3:0] Data Time Segment After Sample Point
The duration of time segment is tq x (DTSEG2 + 1).
Bits 2:0 – DSJW[2:0] Data (Re) Synchronization Jump Width
The duration of a synchronization jump is tq x (DSJW + 1).

----- datasheet p1464 -----
[[page 1464]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1464
48.6.5. MCAN Test Register
Name:  MCAN_TEST
Offset:  0x10
Reset:  0x00000000
Property:  Read/Write
Write access to the Test Register has to be enabled by setting bit MCAN_CCCR.TEST to ‘1’.
All MCAN Test Register functions are set to their reset values when bit MCAN_CCCR.TEST is cleared.
Loop Back mode and software control of pin CANTX are hardware test modes. Programming of TX ≠
0 disturbs the message transfer on the CAN bus.
The reset value for MCAN_TEST.RX is undefined.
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
  RX TX[1:0] LBCK          
Access  R R/W R/W R/W  
Reset  x 0 0 0  
Bit 7 – RX Receive Pin (read-only)
Monitors the actual value of pin CANRX.
The reset value for this bit is undefined.
Value Description
0 The CAN bus is dominant (CANRX = ‘0’).
1 The CAN bus is recessive (CANRX = ‘1’).
Bits 6:5 – TX[1:0] Control of Transmit Pin (read/write)
Value Name Description
0 RESET Reset value, CANTX controlled by the CAN Core, updated at the end of the CAN
bit time.
1 SAMPLE_POINT_MONITORING Sample Point can be monitored at pin CANTX.
2 DOMINANT Dominant (‘0’) level at pin CANTX.
3 RECESSIVE Recessive (‘1’) at pin CANTX.
Bit 4 – LBCK Loop Back Mode (read/write)
0 (DISABLED): Reset value. Loop Back mode is disabled.
1 (ENABLED): Loop Back mode is enabled (see Test Modes).

----- datasheet p1465 -----
[[page 1465]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1465
48.6.6. MCAN RAM Watchdog Register
Name:  MCAN_RWD
Offset:  0x14
Reset:  0x00000000
Property:  Read/Write
The RAM Watchdog monitors the Message RAM response time. A Message RAM access via
the MCAN’s Generic Host Interface starts the Message RAM Watchdog Counter with the value
configured by MCAN_RWD.WDC. The counter is reloaded with MCAN_RWD.WDC when the Message
RAM signals successful completion by activating its READY output. In case there is no response from
the Message RAM until the counter has counted down to zero, the counter stops and interrupt flag
MCAN_IR.WDI is set. The RAM Watchdog Counter is clocked by the system bus clock (peripheral
clock).
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
  WDV[7:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  WDC[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 15:8 – WDV[7:0] Watchdog Value (read-only)
Watchdog Counter Value for the current message located in RAM.
Bits 7:0 – WDC[7:0] Watchdog Configuration (read/write)
Start value of the Message RAM Watchdog Counter. The counter is disabled when WDC is cleared.

----- datasheet p1466 -----
[[page 1466]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1466
48.6.7. MCAN CC Control Register
Name:  MCAN_CCCR
Offset:  0x18
Reset:  0x00000001
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
  NISO TXP EFBI PXHD     BRSE FDOE  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  TEST DAR MON CSR CSA ASM CCE INIT  
Access  R/W R/W R/W R/W R R/W R/W R/W  
Reset  0 0 0 0 0 0 0 1  
Bit 15 – NISO Non-ISO Operation
If this bit is set, the MCAN uses the CAN FD frame format as specified by the Bosch CAN FD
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

----- datasheet p1467 -----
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
1 (ENABLED): Test mode, write access to MCAN_TEST register enabled.
Bit 6 – DAR Disable Automatic Retransmission (read/write, write protection)
0 (AUTO_RETX): Automatic retransmission of messages not transmitted successfully enabled.
1 (NO_AUTO_RETX): Automatic retransmission disabled.
Bit 5 – MON Bus Monitoring Mode (read/write, write protection against ‘1’)
0 (DISABLED): Bus Monitoring mode is disabled.
1 (ENABLED): Bus Monitoring mode is enabled.
Bit 4 – CSR Clock Stop Request (read/write)
0 (NO_CLOCK_STOP): No clock stop is requested.
1 (CLOCK_STOP): Clock stop requested. When clock stop is requested, first INIT and then CSA will be
set after all pending transfer requests have been completed and the CAN bus reached idle.
Bit 3 – CSA Clock Stop Acknowledge (read-only)
Value Description
0 No clock stop acknowledged.
1 MCAN may be set in power down by stopping the peripheral clock and the CAN core clock.
Bit 2 – ASM Restricted Operation Mode (read/write, write protection against ‘1’)
For a description of the Restricted Operation mode see Restricted Operation Mode.
0 (NORMAL): Normal CAN operation.
1 (RESTRICTED): Restricted Operation mode active.
Bit 1 – CCE Configuration Change Enable (read/write, write protection)
0 (PROTECTED): The processor has no write access to the protected configuration registers.
1 (CONFIGURABLE): The processor has write access to the protected configuration registers (while
MCAN_CCCR.INIT = ‘1’).
Bit 0 – INIT Initialization (read/write)
Due to the synchronization mechanism between the two clock domains, there may be a delay until
the value written to INIT can be read back. Therefore the programmer has to ensure that the
previous value written to INIT has been accepted by reading INIT before setting INIT to a new value.
0 (DISABLED): Normal operation.
1 (ENABLED): Initialization is started.

----- datasheet p1468 -----
[[page 1468]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1468
48.6.8. MCAN Nominal Bit Timing and Prescaler Register
Name:  MCAN_NBTP
Offset:  0x1C
Reset:  0x06000A03
Property:  Read/Write
This register can only be written if the bits CCE and INIT are set in MCAN_CCCR.
The CAN bit time may be programmed in the range of 4 to 385 time quanta. The CAN time quantum
may be programmed in the range of 1 to 512 CAN core clock periods. tq = tcore clock x (NBRP + 1).
NTSEG1 is the sum of Prop_Seg and Phase_Seg1. NTSEG2 is Phase_Seg2.
Therefore the length of the bit time is (programmed values) [NTSEG1 + NTSEG2 + 3] tq
or (functional values) [Sync_Seg + Prop_Seg + Phase_Seg1 + Phase_Seg2] tq.
The Information Processing Time (IPT) is zero, meaning the data for the next bit is available at the
first clock edge after the sample point.
With a CAN core clock frequency of 8 MHz, the reset value of 0x06000A03 configures the MCAN for a
bit rate of 500 kbit/s.
Bit  31 30 29 28 27 26 25 24  
  NSJW[6:0] NBRP[8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 1 1 0  
Bit  23 22 21 20 19 18 17 16  
  NBRP[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  NTSEG1[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 1 0 1 0  
Bit  7 6 5 4 3 2 1 0  
    NTSEG2[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 1 1  
Bits 31:25 – NSJW[6:0] Nominal (Re) Synchronization Jump Width
0 to 127: The duration of a synchronization jump is tq x (NSJW + 1).
Bits 24:16 – NBRP[8:0] Nominal Bit Rate Prescaler
0 to 511: The value by which the oscillator frequency is divided for generating the CAN time quanta.
The CAN time is built up from a multiple of this quanta. CAN time quantum (tq) = tcore clock x (NBRP +
1)
Bits 15:8 – NTSEG1[7:0] Nominal Time Segment Before Sample Point
Value Description
0 Reserved; do not use.
1 to 255 The duration of time segment is tq x (NTSEG1 + 1).

----- datasheet p1469 -----
[[page 1469]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1469
Bits 6:0 – NTSEG2[6:0] Nominal Time Segment After Sample Point
Value Description
0 Reserved; do not use.
1 to 127 The duration of time segment is tq x (NTSEG2 + 1).

----- datasheet p1470 -----
[[page 1470]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1470
48.6.9. MCAN Timestamp Counter Configuration Register
Name:  MCAN_TSCC
Offset:  0x20
Reset:  0x00000000
Property:  Read/Write
For a description of the Timestamp Counter see Timestamp Generation.
With CAN FD, an external counter is required for timestamp generation (TSS = 2).
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
          TCP[3:0]  
Access  R/W R/W R/W R/W  
Reset  0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
                   
Access   
Reset   
Bit  7 6 5 4 3 2 1 0  
              TSS[1:0]  
Access  R/W R/W  
Reset  0 0  
Bits 19:16 – TCP[3:0] Timestamp Counter Prescaler
Configures the timestamp and timeout counters time unit in multiples of CAN bit times [ 1…16 ].
The actual interpretation by the hardware of this value is such that one more than the value
programmed here is used.
Bits 1:0 – TSS[1:0] Timestamp Select
Value Name Description
0 ALWAYS_0 Timestamp counter value always 0x0000
1 TCP_INC Timestamp counter value incremented according to TCP
2 EXT_TIMESTAMP External timestamp counter value used
3 ALWAYS_0 Timestamp counter value always 0x0000

----- datasheet p1471 -----
[[page 1471]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1471
48.6.10. MCAN Timestamp Counter Value Register
Name:  MCAN_TSCV
Offset:  0x24
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
  TSC[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  TSC[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 15:0 – TSC[15:0] Timestamp Counter (cleared on write)
The internal/external Timestamp Counter value is captured on start of frame (both Receive and
Transmit). When MCAN_TSCC.TSS = 1, the Timestamp Counter is incremented in multiples of CAN bit
times [ 1…16 ] depending on the configuration of MCAN_TSCC.TCP. A wrap around sets interrupt flag
MCAN_IR.TSW. Write access resets the counter to zero.
When MCAN_TSCC.TSS = 2, TSC reflects the external Timestamp Counter value. Thus a write access
has no impact.
Note: A “wrap around” is a change of the Timestamp Counter value from non-zero to zero not
caused by write access to MCAN_TSCV.

----- datasheet p1472 -----
[[page 1472]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1472
48.6.11. MCAN Timeout Counter Configuration Register
Name:  MCAN_TOCC
Offset:  0x28
Reset:  0xFFFF0000
Property:  Read/Write
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
For a description of the Timeout Counter, see Timeout Counter.
Bit  31 30 29 28 27 26 25 24  
  TOP[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1 1 1 1  
Bit  23 22 21 20 19 18 17 16  
  TOP[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1 1 1 1  
Bit  15 14 13 12 11 10 9 8  
                   
Access   
Reset   
Bit  7 6 5 4 3 2 1 0  
            TOS[1:0] ETOC  
Access  R/W R/W R/W  
Reset  0 0 0  
Bits 31:16 – TOP[15:0] Timeout Period
Start value of the Timeout Counter (down-counter). Configures the Timeout Period.
Bits 2:1 – TOS[1:0] Timeout Select
When operating in Continuous mode, a write to MCAN_TOCV presets the counter to the value
configured by MCAN_TOCC.TOP and continues down-counting. When the Timeout Counter is
controlled by one of the FIFOs, an empty FIFO presets the counter to the value configured by
MCAN_TOCC.TOP. Down-counting is started when the first FIFO element is stored.
Value Name Description
0 CONTINUOUS Continuous operation.
1 TX_EV_TIMEOUT Timeout controlled by Tx Event FIFO.
2 RX0_EV_TIMEOUT Timeout controlled by Receive FIFO 0.
3 RX1_EV_TIMEOUT Timeout controlled by Receive FIFO 1.
Bit 0 – ETOC Enable Timeout Counter
0 (NO_TIMEOUT): Timeout Counter disabled.
1 (TOS_CONTROLLED): Timeout Counter enabled.
For use of timeout function with CAN FD, see Timeout Counter.

----- datasheet p1473 -----
[[page 1473]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1473
48.6.12. MCAN Timeout Counter Value Register
Name:  MCAN_TOCV
Offset:  0x2C
Reset:  0x0000FFFF
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
  TOC[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1 1 1 1  
Bit  7 6 5 4 3 2 1 0  
  TOC[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1 1 1 1  
Bits 15:0 – TOC[15:0] Timeout Counter (cleared on write)
The Timeout Counter is decremented in multiples of CAN bit times [ 1…16 ] depending on the
configuration of MCAN_TSCC.TCP. When decremented to zero, interrupt flag MCAN_IR.TOO is
set and the Timeout Counter is stopped. Start and reset/restart conditions are configured via
MCAN_TOCC.TOS.

----- datasheet p1474 -----
[[page 1474]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1474
48.6.13. MCAN Error Counter Register
Name:  MCAN_ECR
Offset:  0x40
Reset:  0x00000000
Property:  Read-only
When MCAN_CCCR.ASM is set, the CAN protocol controller does not increment TEC and REC when a
CAN protocol error is detected, but CEL is still incremented.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  CEL[7:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  RP REC[6:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  TEC[7:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 23:16 – CEL[7:0] CAN Error Logging (cleared on read)
The counter is incremented each time when a CAN protocol error causes the Transmit Error Counter
or the Receive Error Counter to be incremented. It is reset by read access to CEL. The counter stops
at 0xFF; the next increment of TEC or REC sets interrupt flag IR.ELO.
Bit 15 – RP Receive Error Passive
Value Description
0 The Receive Error Counter is below the error passive level of 128.
1 The Receive Error Counter has reached the error passive level of 128.
Bits 14:8 – REC[6:0] Receive Error Counter
Actual state of the Receive Error Counter, values between 0 and 127.
Bits 7:0 – TEC[7:0] Transmit Error Counter
Actual state of the Transmit Error Counter, values between 0 and 255.

----- datasheet p1475 -----
[[page 1475]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1475
48.6.14. MCAN Protocol Status Register
Name:  MCAN_PSR
Offset:  0x44
Reset:  0x00000707
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
    TDCV[6:0]  
Access  R R R R R R R  
Reset  0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
    PXE RFDF RBRS RESI DLEC[2:0]  
Access  R R R R R R R  
Reset  0 0 0 0 1 1 1  
Bit  7 6 5 4 3 2 1 0  
  BO EW EP ACT[1:0] LEC[2:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 1 1 1  
Bits 22:16 – TDCV[6:0] Transmitter Delay Compensation Value
0 to 127: Position of the secondary sample point, in CAN core clock periods, defined by the sum of
the measured delay from CANTX to CANRX and MCAN_TDCR.TDCO.
Bit 14 – PXE Protocol Exception Event (cleared on read)
Value Description
0 No protocol exception event occurred since last read access
1 Protocol exception event occurred
Bit 13 – RFDF Received a CAN FD Message (cleared on read)
This bit is set independently from acceptance filtering.
Value Description
0 Since this bit was reset by the CPU, no CAN FD message has been received
1 Message in CAN FD format with FDF flag set has been received
Bit 12 – RBRS BRS Flag of Last Received CAN FD Message (cleared on read)
This bit is set together with RFDF, independently from acceptance filtering.
Value Description
0 Last received CAN FD message did not have its BRS flag set.
1 Last received CAN FD message had its BRS flag set.
Bit 11 – RESI ESI Flag of Last Received CAN FD Message (cleared on read)
This bit is set together with RFDF, independently from acceptance filtering.

----- datasheet p1476 -----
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
Value Name Description
0 SYNCHRONIZING Node is synchronizing on CAN communication
1 IDLE Node is neither receiver nor transmitter
2 RECEIVER Node is operating as receiver
3 TRANSMITTER Node is operating as transmitter
Bits 2:0 – LEC[2:0] Last Error Code (set to 111 on read)
The LEC indicates the type of the last error to occur on the CAN bus. This field is cleared when a
message has been transferred (reception or transmission) without error.
Value Name Description
0 NO_ERROR No error occurred since LEC has been reset by successful reception or transmission.
1 STUFF_ERROR More than 5 equal bits in a sequence have occurred in a part of a received message where this
is not allowed.
2 FORM_ERROR A fixed format part of a received frame has the wrong format.
3 ACK_ERROR The message transmitted by the MCAN was not acknowledged by another node.
4 BIT1_ERROR During transmission of a message (with the exception of the arbitration field), the device tried
to send a recessive level (bit of logical value ‘1’), but the monitored bus value was dominant.
5 BIT0_ERROR During transmission of a message (or acknowledge bit, or active error flag, or overload flag), the
device tried to send a dominant level (data or identifier bit logical value ‘0’), but the monitored
bus value was recessive. During Bus_Off recovery, this status is set each time a sequence of
11 recessive bits has been monitored. This enables the processor to monitor the proceeding
of the Bus_Off recovery sequence (indicating the bus is not stuck at dominant or continuously
disturbed).
6 CRC_ERROR The CRC check sum of a received message was incorrect. The CRC of an incoming message
does not match the CRC calculated from the received data.

----- datasheet p1477 -----
[[page 1477]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1477
Value Name Description
7 NO_CHANGE Any read access to the Protocol Status Register re-initializes the LEC to ‘7’. When the LEC shows
value ‘7’, no CAN bus event was detected since the last processor read access to the Protocol
Status Register.

----- datasheet p1478 -----
[[page 1478]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1478
48.6.15. MCAN Transmitter Delay Compensation Register
Name:  MCAN_TDCR
Offset:  0x48
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
    TDCO[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
    TDCF[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bits 14:8 – TDCO[6:0] Transmitter Delay Compensation Offset
0 to 127: Offset value, in CAN core clock periods, defining the distance between the measured delay
from CANTX to CANRX and the secondary sample point.
Bits 6:0 – TDCF[6:0] Transmitter Delay Compensation Filter
0 to 127: defines the minimum value for the SSP position, in CAN core clock periods. Dominant
edges on CANRX that would result in an earlier SSP position are ignored for transmitter delay
measurement. The feature is enabled when TDCF is configured to a value greater than TDCO.

----- datasheet p1479 -----
[[page 1479]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1479
48.6.16. MCAN Interrupt Register
Name:  MCAN_IR
Offset:  0x50
Reset:  0x00000000
Property:  Read/Write
The flags are set when one of the listed conditions is detected (edge-sensitive). The flags remain set
until the processor clears them. A flag is cleared by writing a ‘1’ to the corresponding bit position.
Writing a ‘0’ has no effect. A hard reset will clear the register. The configuration of IE controls
whether an interrupt is generated. The configuration of ILS controls on which interrupt line an
interrupt is signalled.
Bit  31 30 29 28 27 26 25 24  
      ARA PED PEA WDI BO EW  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  EP ELO     DRX TOO MRAF TSW  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  TEFL TEFF TEFW TEFN TFE TCF TC HPM  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  RF1L RF1F RF1W RF1N RF0L RF0F RF0W RF0N  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit 29 – ARA Access to Reserved Address
Value Description
0 No access to reserved address occurred
1 Access to reserved address occurred
Bit 28 – PED Protocol Error in Data Phase
Value Description
0 No protocol error in data phase
1 Protocol error in data phase detected (MCAN_PSR.DLEC differs from 0 or 7)
Bit 27 – PEA Protocol Error in Arbitration Phase
Value Description
0 No protocol error in arbitration phase
1 Protocol error in arbitration phase detected (MCAN_PSR.LEC differs from 0 or 7)
Bit 26 – WDI Watchdog Interrupt
Value Description
0 No Message RAM Watchdog event occurred.
1 Message RAM Watchdog event due to missing READY.

----- datasheet p1480 -----
[[page 1480]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1480
Bit 25 – BO Bus_Off Status
Value Description
0 Bus_Off status unchanged.
1 Bus_Off status changed.
Bit 24 – EW Warning Status
Value Description
0 Error_Warning status unchanged.
1 Error_Warning status changed.
Bit 23 – EP Error Passive
Value Description
0 Error_Passive status unchanged.
1 Error_Passive status changed.
Bit 22 – ELO Error Logging Overflow
Value Description
0 CAN Error Logging Counter did not overflow.
1 Overflow of CAN Error Logging Counter occurred.
Bit 19 – DRX Message stored to Dedicated Receive Buffer
The flag is set whenever a received message has been stored into a dedicated Receive Buffer.
Value Description
0 No Receive Buffer updated.
1 At least one received message stored into a Receive Buffer.
Bit 18 – TOO Timeout Occurred
Value Description
0 No timeout.
1 Timeout reached.
Bit 17 – MRAF Message RAM Access Failure
The flag is set, when the Rx Handler
• has not completed acceptance filtering or storage of an accepted message until the arbitration
field of the following message has been received. In this case acceptance filtering or message
storage is aborted and the Rx Handler starts processing of the following message.
• was not able to write a message to the Message RAM. In this case message storage is aborted.
In both cases the FIFO put index is not updated resp. the New Data flag for a dedicated Receive
Buffer is not set, a partly stored message is overwritten when the next message is stored to this
location.
The flag is also set when the Tx Handler was not able to read a message from the Message RAM in
time. In this case message transmission is aborted. In case of a Tx Handler access failure the MCAN
is switched into Restricted Operation mode (see Restricted Operation Mode). To leave Restricted
Operation mode, the processor has to reset MCAN_CCCR.ASM.
Value Description
0 No Message RAM access failure occurred.
1 Message RAM access failure occurred.
Bit 16 – TSW Timestamp Wraparound

----- datasheet p1481 -----
[[page 1481]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1481
Value Description
0 No timestamp counter wrap-around.
1 Timestamp counter wrapped around.
Bit 15 – TEFL Tx Event FIFO Element Lost
Value Description
0 No Tx Event FIFO element lost.
1 Tx Event FIFO element lost, also set after write attempt to Tx Event FIFO of size zero.
Bit 14 – TEFF Tx Event FIFO Full
Value Description
0 Tx Event FIFO not full.
1 Tx Event FIFO full.
Bit 13 – TEFW Tx Event FIFO Watermark Reached
Value Description
0 Tx Event FIFO fill level below watermark.
1 Tx Event FIFO fill level reached watermark.
Bit 12 – TEFN Tx Event FIFO New Entry
Value Description
0 Tx Event FIFO unchanged.
1 Tx Handler wrote Tx Event FIFO element.
Bit 11 – TFE Tx FIFO Empty
Value Description
0 Tx FIFO non-empty.
1 Tx FIFO empty.
Bit 10 – TCF Transmission Cancellation Finished
Value Description
0 No transmission cancellation finished.
1 Transmission cancellation finished.
Bit 9 – TC Transmission Completed
Value Description
0 No transmission completed.
1 Transmission completed.
Bit 8 – HPM High Priority Message
Value Description
0 No high priority message received.
1 High priority message received.
Bit 7 – RF1L Receive FIFO 1 Message Lost
Value Description
0 No Receive FIFO 1 message lost.
1 Receive FIFO 1 message lost, also set after write attempt to Receive FIFO 1 of size zero.
Bit 6 – RF1F Receive FIFO 1 Full

----- datasheet p1482 -----
[[page 1482]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1482
Value Description
0 Receive FIFO 1 not full.
1 Receive FIFO 1 full.
Bit 5 – RF1W Receive FIFO 1 Watermark Reached
Value Description
0 Receive FIFO 1 fill level below watermark.
1 Receive FIFO 1 fill level reached watermark.
Bit 4 – RF1N Receive FIFO 1 New Message
Value Description
0 No new message written to Receive FIFO 1.
1 New message written to Receive FIFO 1.
Bit 3 – RF0L Receive FIFO 0 Message Lost
Value Description
0 No Receive FIFO 0 message lost.
1 Receive FIFO 0 message lost, also set after write attempt to Receive FIFO 0 of size zero.
Bit 2 – RF0F Receive FIFO 0 Full
Value Description
0 Receive FIFO 0 not full.
1 Receive FIFO 0 full.
Bit 1 – RF0W Receive FIFO 0 Watermark Reached
Value Description
0 Receive FIFO 0 fill level below watermark.
1 Receive FIFO 0 fill level reached watermark.
Bit 0 – RF0N Receive FIFO 0 New Message
Value Description
0 No new message written to Receive FIFO 0.
1 New message written to Receive FIFO 0.

----- datasheet p1483 -----
[[page 1483]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1483
48.6.17. MCAN Interrupt Enable Register
Name:  MCAN_IE
Offset:  0x54
Reset:  0x00000000
Property:  Read/Write
The following configuration values are valid for all listed bit names of this register:
0: Disables the corresponding interrupt.
1: Enables the corresponding interrupt.
Bit  31 30 29 28 27 26 25 24  
      ARAE PEDE PEAE WDIE BOE EWE  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  EPE ELOE     DRXE TOOE MRAFE TSWE  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  TEFLE TEFFE TEFWE TEFNE TFEE TCFE TCE HPME  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  RF1LE RF1FE RF1WE RF1NE RF0LE RF0FE RF0WE RF0NE  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit 29 – ARAE Access to Reserved Address Enable
Bit 28 – PEDE Protocol Error in Data Phase Enable
Bit 27 – PEAE Protocol Error in Arbitration Phase Enable
Bit 26 – WDIE Watchdog Interrupt Enable
Bit 25 – BOE Bus_Off Status Interrupt Enable
Bit 24 – EWE Warning Status Interrupt Enable
Bit 23 – EPE Error Passive Interrupt Enable
Bit 22 – ELOE Error Logging Overflow Interrupt Enable
Bit 19 – DRXE Message stored to Dedicated Receive Buffer Interrupt Enable
Bit 18 – TOOE Timeout Occurred Interrupt Enable
Bit 17 – MRAFE Message RAM Access Failure Interrupt Enable

----- datasheet p1484 -----
[[page 1484]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1484
Bit 16 – TSWE Timestamp Wraparound Interrupt Enable
Bit 15 – TEFLE Tx Event FIFO Event Lost Interrupt Enable
Bit 14 – TEFFE Tx Event FIFO Full Interrupt Enable
Bit 13 – TEFWE Tx Event FIFO Watermark Reached Interrupt Enable
Bit 12 – TEFNE Tx Event FIFO New Entry Interrupt Enable
Bit 11 – TFEE Tx FIFO Empty Interrupt Enable
Bit 10 – TCFE Transmission Cancellation Finished Interrupt Enable
Bit 9 – TCE Transmission Completed Interrupt Enable
Bit 8 – HPME High Priority Message Interrupt Enable
Bit 7 – RF1LE Receive FIFO 1 Message Lost Interrupt Enable
Bit 6 – RF1FE Receive FIFO 1 Full Interrupt Enable
Bit 5 – RF1WE Receive FIFO 1 Watermark Reached Interrupt Enable
Bit 4 – RF1NE Receive FIFO 1 New Message Interrupt Enable
Bit 3 – RF0LE Receive FIFO 0 Message Lost Interrupt Enable
Bit 2 – RF0FE Receive FIFO 0 Full Interrupt Enable
Bit 1 – RF0WE Receive FIFO 0 Watermark Reached Interrupt Enable
Bit 0 – RF0NE Receive FIFO 0 New Message Interrupt Enable

----- datasheet p1485 -----
[[page 1485]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1485
48.6.18. MCAN Interrupt Line Select Register
Name:  MCAN_ILS
Offset:  0x58
Reset:  0x00000000
Property:  Read/Write
The Interrupt Line Select register assigns an interrupt generated by a specific interrupt flag from the
Interrupt Register to one of the two module interrupt lines.
0: Interrupt assigned to interrupt line MCAN_INT0.
1: Interrupt assigned to interrupt line MCAN_INT1.
Bit  31 30 29 28 27 26 25 24  
      ARAL PEDL PEAL WDIL BOL EWL  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  EPL ELOL     DRXL TOOL MRAFL TSWL  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  TEFLL TEFFL TEFWL TEFNL TFEL TCFL TCL HPML  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  RF1LL RF1FL RF1WL RF1NL RF0LL RF0FL RF0WL RF0NL  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit 29 – ARAL Access to Reserved Address Line
Bit 28 – PEDL Protocol Error in Data Phase Line
Bit 27 – PEAL Protocol Error in Arbitration Phase Line
Bit 26 – WDIL Watchdog Interrupt Line
Bit 25 – BOL Bus_Off Status Interrupt Line
Bit 24 – EWL Warning Status Interrupt Line
Bit 23 – EPL Error Passive Interrupt Line
Bit 22 – ELOL Error Logging Overflow Interrupt Line
Bit 19 – DRXL Message stored to Dedicated Receive Buffer Interrupt Line
Bit 18 – TOOL Timeout Occurred Interrupt Line
Bit 17 – MRAFL Message RAM Access Failure Interrupt Line

----- datasheet p1486 -----
[[page 1486]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1486
Bit 16 – TSWL Timestamp Wraparound Interrupt Line
Bit 15 – TEFLL Tx Event FIFO Event Lost Interrupt Line
Bit 14 – TEFFL Tx Event FIFO Full Interrupt Line
Bit 13 – TEFWL Tx Event FIFO Watermark Reached Interrupt Line
Bit 12 – TEFNL Tx Event FIFO New Entry Interrupt Line
Bit 11 – TFEL Tx FIFO Empty Interrupt Line
Bit 10 – TCFL Transmission Cancellation Finished Interrupt Line
Bit 9 – TCL Transmission Completed Interrupt Line
Bit 8 – HPML High Priority Message Interrupt Line
Bit 7 – RF1LL Receive FIFO 1 Message Lost Interrupt Line
Bit 6 – RF1FL Receive FIFO 1 Full Interrupt Line
Bit 5 – RF1WL Receive FIFO 1 Watermark Reached Interrupt Line
Bit 4 – RF1NL Receive FIFO 1 New Message Interrupt Line
Bit 3 – RF0LL Receive FIFO 0 Message Lost Interrupt Line
Bit 2 – RF0FL Receive FIFO 0 Full Interrupt Line
Bit 1 – RF0WL Receive FIFO 0 Watermark Reached Interrupt Line
Bit 0 – RF0NL Receive FIFO 0 New Message Interrupt Line

----- datasheet p1487 -----
[[page 1487]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1487
48.6.19. MCAN Interrupt Line Enable
Name:  MCAN_ILE
Offset:  0x5C
Reset:  0x00000000
Property:  Read/Write
Each of the two interrupt lines to the processor can be enabled/disabled separately by
programming bits EINT0 and EINT1.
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
              EINT1 EINT0  
Access  R/W R/W  
Reset  0 0  
Bit 1 – EINT1 Enable Interrupt Line 1
Value Description
0 Interrupt line MCAN_INT1 disabled.
1 Interrupt line MCAN_INT1 enabled.
Bit 0 – EINT0 Enable Interrupt Line 0
Value Description
0 Interrupt line MCAN_INT0 disabled.
1 Interrupt line MCAN_INT0 enabled.

----- datasheet p1488 -----
[[page 1488]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1488
48.6.20. MCAN Global Filter Configuration
Name:  MCAN_GFC
Offset:  0x80
Reset:  0x00000000
Property:  Read/Write
Global settings for Message ID filtering. The Global Filter Configuration controls the filter path for
standard and extended messages as illustrated in Standard Message ID Filter Path and Extended
Message ID Filter Path.
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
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
      ANFS[1:0] ANFE[1:0] RRFS RRFE  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bits 5:4 – ANFS[1:0] Accept Non-matching Frames Standard
Defines how received messages with 11-bit IDs that do not match any element of the filter list are
treated.
Value Name Description
0 RX_FIFO_0 Accept in Rx FIFO 0
1 RX_FIFO_1 Accept in Rx FIFO 1
2-3 REJECTED Message rejected
Bits 3:2 – ANFE[1:0] Accept Non-matching Frames Extended
Defines how received messages with 29-bit IDs that do not match any element of the filter list are
treated.
Value Name Description
0 RX_FIFO_0 Accept in Rx FIFO 0
1 RX_FIFO_1 Accept in Rx FIFO 1
2-3 REJECTED Message rejected
Bit 1 – RRFS Reject Remote Frames Standard
0 (FILTER): Filter remote frames with 11-bit standard IDs.
1 (REJECT): Reject all remote frames with 11-bit standard IDs.

----- datasheet p1489 -----
[[page 1489]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1489
Bit 0 – RRFE Reject Remote Frames Extended
0 (FILTER): Filter remote frames with 29-bit extended IDs.
1 (REJECT): Reject all remote frames with 29-bit extended IDs.

----- datasheet p1490 -----
[[page 1490]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1490
48.6.21. MCAN Standard ID Filter Configuration
Name:  MCAN_SIDFC
Offset:  0x84
Reset:  0x00000000
Property:  Read/Write
Settings for 11-bit standard Message ID filtering. The Standard ID Filter Configuration controls the
filter path for standard messages as illustrated in Standard Message ID Filter Path.
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  LSS[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  FLSSA[13:6]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  FLSSA[5:0]      
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bits 23:16 – LSS[7:0] List Size Standard
>128: Values greater than 128 are interpreted as 128.
Value Description
0 No standard Message ID filter.
1-128 Number of standard Message ID filter elements.
Bits 15:2 – FLSSA[13:0] Filter List Standard Start Address
Start address of standard Message ID filter list (32-bit word address, see Message RAM
Configuration).
Write FLSSA with the bits [15:2] of the 32-bit address.

----- datasheet p1491 -----
[[page 1491]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1491
48.6.22. MCAN Extended ID Filter Configuration
Name:  MCAN_XIDFC
Offset:  0x88
Reset:  0x00000000
Property:  Read/Write
Settings for 29-bit extended Message ID filtering. The Extended ID Filter Configuration controls the
filter path for standard messages as described in Extended Message ID Filter Path.
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
    LSE[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  FLESA[13:6]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  FLESA[5:0]      
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bits 22:16 – LSE[6:0] List Size Extended
Value Description
0 No extended Message ID filter.
1-64 Number of extended Message ID filter elements.
>64 Values greater than 64 are interpreted as 64.
Bits 15:2 – FLESA[13:0] Filter List Extended Start Address
Start address of extended Message ID filter list (32-bit word address, see Message RAM
Configuration).
Write FLESA with the bits [15:2] of the 32-bit address.

----- datasheet p1492 -----
[[page 1492]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1492
48.6.23. MCAN Extended ID AND Mask
Name:  MCAN_XIDAM
Offset:  0x90
Reset:  0x1FFFFFFF
Property:  Read/Write
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
Bit  31 30 29 28 27 26 25 24  
        EIDM[28:24]  
Access  R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1  
Bit  23 22 21 20 19 18 17 16  
  EIDM[23:16]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1 1 1 1  
Bit  15 14 13 12 11 10 9 8  
  EIDM[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1 1 1 1  
Bit  7 6 5 4 3 2 1 0  
  EIDM[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1 1 1 1  
Bits 28:0 – EIDM[28:0] Extended ID Mask
For acceptance filtering of extended frames the Extended ID AND Mask is ANDed with the Message
ID of a received frame. Intended for masking of 29-bit IDs in SAE J1939. With the reset value of all
bits set to one the mask is not active.

----- datasheet p1493 -----
[[page 1493]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1493
48.6.24. MCAN High Priority Message Status
Name:  MCAN_HPMS
Offset:  0x94
Reset:  0x00000000
Property:  Read-only
This register is updated every time a Message ID filter element configured to generate a priority
event matches. This can be used to monitor the status of incoming high priority messages and to
enable fast access to these messages.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
  FLST FIDX[6:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  MSI[1:0] BIDX[5:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit 15 – FLST Filter List
Indicates the filter list of the matching filter element.
Value Description
0 Standard filter list
1 Extended filter list
Bits 14:8 – FIDX[6:0] Filter Index
Index of matching filter element. Range is 0 to MCAN_SIDFC.LSS - 1 resp. MCAN_XIDFC.LSE - 1.
Bits 7:6 – MSI[1:0] Message Storage Indicator
Value Name Description
0 NO_FIFO_SEL No FIFO selected.
1 LOST FIFO message lost.
2 FIFO_0 Message stored in FIFO 0.
3 FIFO_1 Message stored in FIFO 1.
Bits 5:0 – BIDX[5:0] Buffer Index
Index of Receive FIFO element to which the message was stored. Only valid when MSI[1] = ‘1’.

----- datasheet p1494 -----
[[page 1494]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1494
48.6.25. MCAN New Data 1
Name:  MCAN_NDAT1
Offset:  0x98
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  ND31 ND30 ND29 ND28 ND27 ND26 ND25 ND24  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  ND23 ND22 ND21 ND20 ND19 ND18 ND17 ND16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  ND15 ND14 ND13 ND12 ND11 ND10 ND9 ND8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  ND7 ND6 ND5 ND4 ND3 ND2 ND1 ND0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
NDx New Data
The register holds the New Data flags of Receive Buffers 0 to 31. The flags are set when the
respective Receive Buffer has been updated from a received frame. The flags remain set until the
processor clears them. A flag is cleared by writing a ‘1’ to the corresponding bit position. Writing a ‘0’
has no effect. A hard reset will clear the register.
Value Description
0 Receive Buffer not updated
1 Receive Buffer updated from new message

----- datasheet p1495 -----
[[page 1495]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1495
48.6.26. MCAN New Data 2
Name:  MCAN_NDAT2
Offset:  0x9C
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  ND63 ND62 ND61 ND60 ND59 ND58 ND57 ND56  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  ND55 ND54 ND53 ND52 ND51 ND50 ND49 ND48  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  ND47 ND46 ND45 ND44 ND43 ND42 ND41 ND40  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  ND39 ND38 ND37 ND36 ND35 ND34 ND33 ND32  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
NDx New Data
The register holds the New Data flags of Receive Buffers 32 to 63. The flags are set when the
respective Receive Buffer has been updated from a received frame. The flags remain set until the
processor clears them. A flag is cleared by writing a ‘1’ to the corresponding bit position. Writing a ‘0’
has no effect. A hard reset will clear the register.
Value Description
0 Receive Buffer not updated.
1 Receive Buffer updated from new message.

----- datasheet p1496 -----
[[page 1496]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1496
48.6.27. MCAN Receive FIFO 0 Configuration
Name:  MCAN_RXF0C
Offset:  0xA0
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
Bit  31 30 29 28 27 26 25 24  
  F0OM F0WM[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
    F0S[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  F0SA[13:6]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  F0SA[5:0]      
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit 31 – F0OM FIFO 0 Operation Mode
FIFO 0 can be operated in Blocking or in Overwrite mode (see Rx FIFOs).
Value Description
0 FIFO 0 Blocking mode.
1 FIFO 0 Overwrite mode.
Bits 30:24 – F0WM[6:0] Receive FIFO 0 Watermark
Value Description
0 Watermark interrupt disabled.
1-64 Level for Receive FIFO 0 watermark interrupt (MCAN_IR.RF0W).
>64 Watermark interrupt disabled.
Bits 22:16 – F0S[6:0] Receive FIFO 0 Size
The Receive FIFO 0 elements are indexed from 0 to F0S-1.
Value Description
0 No Receive FIFO 0
1-64 Number of Receive FIFO 0 elements.
>64 Values greater than 64 are interpreted as 64.
Bits 15:2 – F0SA[13:0] Receive FIFO 0 Start Address
Start address of Receive FIFO 0 in Message RAM (32-bit word address, see Message RAM
Configuration).
Write F0SA with the bits [15:2] of the 32-bit address.

----- datasheet p1497 -----
[[page 1497]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1497
48.6.28. MCAN Receive FIFO 0 Status
Name:  MCAN_RXF0S
Offset:  0xA4
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
              RF0L F0F  
Access  R R  
Reset  0 0  
Bit  23 22 21 20 19 18 17 16  
      F0PI[5:0]  
Access  R R R R R R  
Reset  0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
      F0GI[5:0]  
Access  R R R R R R  
Reset  0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
    F0FL[6:0]  
Access  R R R R R R R  
Reset  0 0 0 0 0 0 0  
Bit 25 – RF0L Receive FIFO 0 Message Lost
This bit is a copy of interrupt flag MCAN_IR.RF0L. When MCAN_IR.RF0L is reset, this bit is also reset.
Overwriting the oldest message when MCAN_RXF0C.F0OM = ‘1’ will not set this flag.
Value Description
0 No Receive FIFO 0 message lost
1 Receive FIFO 0 message lost, also set after write attempt to Receive FIFO 0 of size zero
Bit 24 – F0F Receive FIFO 0 Full
Value Description
0 Receive FIFO 0 not full.
1 Receive FIFO 0 full.
Bits 21:16 – F0PI[5:0] Receive FIFO 0 Put Index
Receive FIFO 0 write index pointer, range 0 to 63.
Bits 13:8 – F0GI[5:0] Receive FIFO 0 Get Index
Receive FIFO 0 read index pointer, range 0 to 63.
Bits 6:0 – F0FL[6:0] Receive FIFO 0 Fill Level
Number of elements stored in Receive FIFO 0, range 0 to 64.

----- datasheet p1498 -----
[[page 1498]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1498
48.6.29. MCAN Receive FIFO 0 Acknowledge
Name:  MCAN_RXF0A
Offset:  0xA8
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
      F0AI[5:0]  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bits 5:0 – F0AI[5:0] Receive FIFO 0 Acknowledge Index
After the processor has read a message or a sequence of messages from Receive FIFO 0 it has to
write the buffer index of the last element read from Receive FIFO 0 to F0AI. This will set the Receive
FIFO 0 Get Index MCAN_RXF0S.F0GI to F0AI + 1 and update the FIFO 0 Fill Level MCAN_RXF0S.F0FL.

----- datasheet p1499 -----
[[page 1499]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1499
48.6.30. MCAN Receive Buffer Configuration
Name:  MCAN_RXBC
Offset:  0xAC
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
  RBSA[13:6]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  RBSA[5:0]      
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bits 15:2 – RBSA[13:0] Receive Buffer Start Address
Configures the start address of the Receive Buffers section in the Message RAM (32-bit word
address, see Message RAM Configuration). Also used to reference debug messages A,B,C.
Write RBSA with the bits [15:2] of the 32-bit address.

----- datasheet p1500 -----
[[page 1500]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1500
48.6.31. MCAN Receive FIFO 1 Configuration
Name:  MCAN_RXF1C
Offset:  0xB0
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
Bit  31 30 29 28 27 26 25 24  
  F1OM F1WM[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
    F1S[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  F1SA[13:6]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  F1SA[5:0]      
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit 31 – F1OM FIFO 1 Operation Mode
FIFO 1 can be operated in Blocking or in Overwrite mode (see Rx FIFOs).
Value Description
0 FIFO 1 Blocking mode.
1 FIFO 1 Overwrite mode.
Bits 30:24 – F1WM[6:0] Receive FIFO 1 Watermark
Value Description
0 Watermark interrupt disabled
1-64 Level for Receive FIFO 1 watermark interrupt (MCAN_IR.RF1W).
>64 Watermark interrupt disabled.
Bits 22:16 – F1S[6:0] Receive FIFO 1 Size
The elements in Receive FIFO 1 are indexed from 0 to F1S - 1.
Value Description
0 No Receive FIFO 1
1-64 Number of elements in Receive FIFO 1.
>64 Values greater than 64 are interpreted as 64.
Bits 15:2 – F1SA[13:0] Receive FIFO 1 Start Address
Start address of Receive FIFO 1 in Message RAM (32-bit word address, see Message RAM
Configuration).
Write F1SA with the bits [15:2] of the 32-bit address.

----- datasheet p1501 -----
[[page 1501]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1501
48.6.32. MCAN Receive FIFO 1 Status
Name:  MCAN_RXF1S
Offset:  0xB4
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  DMS[1:0]         RF1L F1F  
Access  R R R R  
Reset  0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
      F1PI[5:0]  
Access  R R R R R R  
Reset  0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
      F1GI[5:0]  
Access  R R R R R R  
Reset  0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
    F1FL[6:0]  
Access  R R R R R R R  
Reset  0 0 0 0 0 0 0  
Bits 31:30 – DMS[1:0] Debug Message Status
Value Name Description
0 IDLE Idle state, wait for reception of debug messages, DMA request is cleared.
1 MSG_A Debug message A received.
2 MSG_AB Debug messages A, B received.
3 MSG_ABC Debug messages A, B, C received, DMA request is set.
Bit 25 – RF1L Receive FIFO 1 Message Lost
This bit is a copy of interrupt flag IR.RF1L. When IR.RF1L is reset, this bit is also reset.
Overwriting the oldest message when MCAN_RXF1C.F1OM = ‘1’ will not set this flag.
Value Description
0 No Receive FIFO 1 message lost.
1 Receive FIFO 1 message lost, also set after write attempt to Receive FIFO 1 of size zero.
Bit 24 – F1F Receive FIFO 1 Full
Value Description
0 Receive FIFO 1 not full.
1 Receive FIFO 1 full.
Bits 21:16 – F1PI[5:0] Receive FIFO 1 Put Index
Receive FIFO 1 write index pointer, range 0 to 63.
Bits 13:8 – F1GI[5:0] Receive FIFO 1 Get Index
Receive FIFO 1 read index pointer, range 0 to 63.

----- datasheet p1502 -----
[[page 1502]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1502
Bits 6:0 – F1FL[6:0] Receive FIFO 1 Fill Level
Number of elements stored in Receive FIFO 1, range 0 to 64.

----- datasheet p1503 -----
[[page 1503]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1503
48.6.33. MCAN Receive FIFO 1 Acknowledge
Name:  MCAN_RXF1A
Offset:  0xB8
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
      F1AI[5:0]  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bits 5:0 – F1AI[5:0] Receive FIFO 1 Acknowledge Index
After the processor has read a message or a sequence of messages from Receive FIFO 1 it has to
write the buffer index of the last element read from Receive FIFO 1 to F1AI. This will set the Receive
FIFO 1 Get Index MCAN_RXF1S.F1GI to F1AI + 1 and update the FIFO 1 Fill Level MCAN_RXF1S.F1FL.

----- datasheet p1504 -----
[[page 1504]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1504
48.6.34. MCAN Receive Buffer / FIFO Element Size Configuration
Name:  MCAN_RXESC
Offset:  0xBC
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
Configures the number of data bytes belonging to a Receive Buffer / Receive FIFO element. Data
field sizes >8 bytes are intended for CAN FD operation only.
In case the data field size of an accepted CAN frame exceeds the data field size configured for the
matching Receive Buffer or Receive FIFO, only the number of bytes as configured by MCAN_RXESC
are stored to the Receive Buffer resp. Receive FIFO element. The rest of the frame’s data field is
ignored.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
            RBDS[2:0]  
Access  R/W R/W R/W  
Reset  0 0 0  
Bit  7 6 5 4 3 2 1 0  
    F1DS[2:0]   F0DS[2:0]  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bits 10:8 – RBDS[2:0] Receive Buffer Data Field Size
Value Name Description
0 8_BYTE 8-byte data field
1 12_BYTE 12-byte data field
2 16_BYTE 16-byte data field
3 20_BYTE 20-byte data field
4 24_BYTE 24-byte data field
5 32_BYTE 32-byte data field
6 48_BYTE 48-byte data field
7 64_BYTE 64-byte data field
Bits 6:4 – F1DS[2:0] Receive FIFO 1 Data Field Size
Value Name Description
0 8_BYTE 8-byte data field
1 12_BYTE 12-byte data field
2 16_BYTE 16-byte data field
3 20_BYTE 20-byte data field

----- datasheet p1505 -----
[[page 1505]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1505
Value Name Description
4 24_BYTE 24-byte data field
5 32_BYTE 32-byte data field
6 48_BYTE 48-byte data field
7 64_BYTE 64-byte data field
Bits 2:0 – F0DS[2:0] Receive FIFO 0 Data Field Size
Value Name Description
0 8_BYTE 8-byte data field
1 12_BYTE 12-byte data field
2 16_BYTE 16-byte data field
3 20_BYTE 20-byte data field
4 24_BYTE 24-byte data field
5 32_BYTE 32-byte data field
6 48_BYTE 48-byte data field
7 64_BYTE 64-byte data field

----- datasheet p1506 -----
[[page 1506]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1506
48.6.35. MCAN Tx Buffer Configuration
Name:  MCAN_TXBC
Offset:  0xC0
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
The sum of TFQS and NDTB may not exceed 32. There is no check for erroneous configurations. The
Tx Buffers section in the Message RAM starts with the dedicated Tx Buffers.
Bit  31 30 29 28 27 26 25 24  
    TFQM TFQS[5:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
      NDTB[5:0]  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  TBSA[13:6]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  TBSA[5:0]      
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit 30 – TFQM Tx FIFO/Queue Mode
Value Description
0 Tx FIFO operation.
1 Tx Queue operation.
Bits 29:24 – TFQS[5:0] Transmit FIFO/Queue Size
Value Description
0 No Tx FIFO/Queue.
1-32 Number of Tx Buffers used for Tx FIFO/Queue.
>32 Values greater than 32 are interpreted as 32.
Bits 21:16 – NDTB[5:0] Number of Dedicated Transmit Buffers
Value Description
0 No dedicated Tx Buffers.
1-32 Number of dedicated Tx Buffers.
>32 Values greater than 32 are interpreted as 32.
Bits 15:2 – TBSA[13:0] Tx Buffers Start Address
Start address of Tx Buffers section in Message RAM (32-bit word address, see Message RAM
Configuration).
Write TBSA with the bits [15:2] of the 32-bit address.

----- datasheet p1507 -----
[[page 1507]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1507
48.6.36. MCAN Tx FIFO/Queue Status
Name:  MCAN_TXFQS
Offset:  0xC4
Reset:  0x00000000
Property:  Read-only
The Tx FIFO/Queue status is related to the pending Tx requests listed in register MCAN_TXBRP.
Therefore the effect of Add/Cancellation requests may be delayed due to a running Tx scan
(MCAN_TXBRP not yet updated).
In case of mixed configurations where dedicated Tx Buffers are combined with a Tx FIFO or a Tx
Queue, the Put and Get Indices indicate the number of the Tx Buffer starting with the first dedicated
Tx Buffers.
Example: For a configuration of 12 dedicated Tx Buffers and a Tx FIFO of 20 Buffers a Put Index of 15
points to the fourth buffer of the Tx FIFO.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
      TFQF TFQPI[4:0]  
Access  R R R R R R  
Reset  0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
        TFGI[4:0]  
Access  R R R R R  
Reset  0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
      TFFL[5:0]  
Access  R R R R R R  
Reset  0 0 0 0 0 0  
Bit 21 – TFQF Tx FIFO/Queue Full
Value Description
0 Tx FIFO/Queue not full.
1 Tx FIFO/Queue full.
Bits 20:16 – TFQPI[4:0] Tx FIFO/Queue Put Index
Tx FIFO/Queue write index pointer, range 0 to 31.
Bits 12:8 – TFGI[4:0] Tx FIFO Get Index
Tx FIFO read index pointer, range 0 to 31. Read as zero when Tx Queue operation is configured
(MCAN_TXBC.TFQM = ‘1’).
Bits 5:0 – TFFL[5:0] Tx FIFO Free Level
Number of consecutive free Tx FIFO elements starting from TFGI, range 0 to 32. Read as zero when
Tx Queue operation is configured (MCAN_TXBC.TFQM = ‘1’).

----- datasheet p1508 -----
[[page 1508]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1508
48.6.37. MCAN Tx Buffer Element Size Configuration
Name:  MCAN_TXESC
Offset:  0xC8
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
Configures the number of data bytes belonging to a Tx Buffer element. Data field sizes > 8 bytes are
intended for CAN FD operation only.
In case the data length code DLC of a Tx Buffer element is configured to a value higher than the Tx
Buffer data field size MCAN_TXESC.TBDS, the bytes not defined by the Tx Buffer are transmitted as
“0xCC” (padding bytes).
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
            TBDS[2:0]  
Access  R/W R/W R/W  
Reset  0 0 0  
Bits 2:0 – TBDS[2:0] Tx Buffer Data Field Size
Value Name Description
0 8_BYTE 8-byte data field
1 12_BYTE 12-byte data field
2 16_BYTE 16-byte data field
3 20_BYTE 20-byte data field
4 24_BYTE 24-byte data field
5 32_BYTE 32-byte data field
6 48_BYTE 48- byte data field
7 64_BYTE 64-byte data field

----- datasheet p1509 -----
[[page 1509]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1509
48.6.38. MCAN Transmit Buffer Request Pending
Name:  MCAN_TXBRP
Offset:  0xCC
Reset:  0x00000000
Property:  Read-only
MCAN_TXBRP bits which are set while a Tx scan is in progress are not considered during this
particular Tx scan. In case a cancellation is requested for such a Tx Buffer, this Add Request is
cancelled immediately, the corresponding MCAN_TXBRP bit is reset.
Bit  31 30 29 28 27 26 25 24  
  TRP31 TRP30 TRP29 TRP28 TRP27 TRP26 TRP25 TRP24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  TRP23 TRP22 TRP21 TRP20 TRP19 TRP18 TRP17 TRP16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  TRP15 TRP14 TRP13 TRP12 TRP11 TRP10 TRP9 TRP8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  TRP7 TRP6 TRP5 TRP4 TRP3 TRP2 TRP1 TRP0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
TRPx Transmission Request Pending for Buffer x
Each Tx Buffer has its own Transmission Request Pending bit. The bits are set via register
MCAN_TXBAR. The bits are reset after a requested transmission has completed or has been
cancelled via register MCAN_TXBCR.
TXBRP bits are set only for those Tx Buffers configured via MCAN_TXBC. After a MCAN_TXBRP bit has
been set, a Tx scan (see Tx Handling) is started to check for the pending Tx request with the highest
priority (Tx Buffer with lowest Message ID).
A cancellation request resets the corresponding transmission request pending bit of register
MCAN_TXBRP. In case a transmission has already been started when a cancellation is requested,
this is done at the end of the transmission, regardless whether the transmission was successful
or not. The cancellation request bits are reset directly after the corresponding TXBRP bit has been
reset.
After a cancellation has been requested, a finished cancellation is signalled via MCAN_TXBCF.
• after successful transmission together with the corresponding MCAN_TXBTO bit.
• when the transmission has not yet been started at the point of cancellation.
• when the transmission has been aborted due to lost arbitration.
• when an error occurred during frame transmission.
In DAR mode, all transmissions are automatically cancelled if they are not successful. The
corresponding MCAN_TXBCF bit is set for all unsuccessful transmissions.
Value Description
0 No transmission request pending
1 Transmission request pending

----- datasheet p1510 -----
[[page 1510]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1510
48.6.39. MCAN Transmit Buffer Add Request
Name:  MCAN_TXBAR
Offset:  0xD0
Reset:  0x00000000
Property:  Read/Write
If an add request is applied for a Transmit Buffer with pending transmission request (corresponding
MCAN_TXBRP bit already set), this Add Request is ignored.
Bit  31 30 29 28 27 26 25 24  
  AR31 AR30 AR29 AR28 AR27 AR26 AR25 AR24  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  AR23 AR22 AR21 AR20 AR19 AR18 AR17 AR16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  AR15 AR14 AR13 AR12 AR11 AR10 AR9 AR8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  AR7 AR6 AR5 AR4 AR3 AR2 AR1 AR0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
ARx Add Request for Transmit Buffer x
Each Transmit Buffer has its own Add Request bit. Writing a ‘1’ will set the corresponding Add
Request bit; writing a ‘0’ has no impact. This enables the processor to set transmission requests
for multiple Transmit Buffers with one write to MCAN_TXBAR. MCAN_TXBAR bits are set only for
those Transmit Buffers configured via TXBC. When no Transmit scan is running, the bits are reset
immediately, else the bits remain set until the Transmit scan process has completed.
Value Description
0 No transmission request added.
1 Transmission requested added.

----- datasheet p1511 -----
[[page 1511]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1511
48.6.40. MCAN Transmit Buffer Cancellation Request
Name:  MCAN_TXBCR
Offset:  0xD4
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  CR31 CR30 CR29 CR28 CR27 CR26 CR25 CR24  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  CR23 CR22 CR21 CR20 CR19 CR18 CR17 CR16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  CR15 CR14 CR13 CR12 CR11 CR10 CR9 CR8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  CR7 CR6 CR5 CR4 CR3 CR2 CR1 CR0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
CRx Cancellation Request for Transmit Buffer x
Each Transmit Buffer has its own Cancellation Request bit. Writing a ‘1’ will set the corresponding
Cancellation Request bit; writing a ‘0’ has no impact. This enables the processor to set cancellation
requests for multiple Transmit Buffers with one write to MCAN_TXBCR. MCAN_TXBCR bits are set
only for those Transmit Buffers configured via TXBC. The bits remain set until the corresponding bit
of MCAN_TXBRP is reset.
Value Description
0 No cancellation pending.
1 Cancellation pending.

----- datasheet p1512 -----
[[page 1512]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1512
48.6.41. MCAN Transmit Buffer Transmission Occurred
Name:  MCAN_TXBTO
Offset:  0xD8
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  TO31 TO30 TO29 TO28 TO27 TO26 TO25 TO24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  TO23 TO22 TO21 TO20 TO19 TO18 TO17 TO16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  TO15 TO14 TO13 TO12 TO11 TO10 TO9 TO8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  TO7 TO6 TO5 TO4 TO3 TO2 TO1 TO0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
TOx Transmission Occurred for Buffer x
Each Transmit Buffer has its own Transmission Occurred bit. The bits are set when the
corresponding MCAN_TXBRP bit is cleared after a successful transmission. The bits are reset when a
new transmission is requested by writing a ‘1’ to the corresponding bit of register MCAN_TXBAR.
Value Description
0 No transmission occurred.
1 Transmission occurred.

----- datasheet p1513 -----
[[page 1513]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1513
48.6.42. MCAN Transmit Buffer Cancellation Finished
Name:  MCAN_TXBCF
Offset:  0xDC
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  CF31 CF30 CF29 CF28 CF27 CF26 CF25 CF24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  CF23 CF22 CF21 CF20 CF19 CF18 CF17 CF16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  CF15 CF14 CF13 CF12 CF11 CF10 CF9 CF8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  CF7 CF6 CF5 CF4 CF3 CF2 CF1 CF0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
CFx Cancellation Finished for Transmit Buffer x
Each Transmit Buffer has its own Cancellation Finished bit. The bits are set when the corresponding
MCAN_TXBRP bit is cleared after a cancellation was requested via MCAN_TXBCR. In case the
corresponding MCAN_TXBRP bit was not set at the point of cancellation, CF is set immediately.
The bits are reset when a new transmission is requested by writing a ‘1’ to the corresponding bit of
register MCAN_TXBAR.
Value Description
0 No transmit buffer cancellation.
1 Transmit buffer cancellation finished.

----- datasheet p1514 -----
[[page 1514]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1514
48.6.43. MCAN Transmit Buffer Transmission Interrupt Enable
Name:  MCAN_TXBTIE
Offset:  0xE0
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  TIE31 TIE30 TIE29 TIE28 TIE27 TIE26 TIE25 TIE24  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  TIE23 TIE22 TIE21 TIE20 TIE19 TIE18 TIE17 TIE16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  TIE15 TIE14 TIE13 TIE12 TIE11 TIE10 TIE9 TIE8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  TIE7 TIE6 TIE5 TIE4 TIE3 TIE2 TIE1 TIE0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
TIEx Transmission Interrupt Enable for Buffer x
Each Transmit Buffer has its own Transmission Interrupt Enable bit.
Value Description
0 Transmission interrupt disabled
1 Transmission interrupt enable

----- datasheet p1515 -----
[[page 1515]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1515
48.6.44. MCAN Transmit Buffer Cancellation Finished Interrupt Enable
Name:  MCAN_TXBCIE
Offset:  0xE4
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  CFIE31 CFIE30 CFIE29 CFIE28 CFIE27 CFIE26 CFIE25 CFIE24  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  CFIE23 CFIE22 CFIE21 CFIE20 CFIE19 CFIE18 CFIE17 CFIE16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  CFIE15 CFIE14 CFIE13 CFIE12 CFIE11 CFIE10 CFIE9 CFIE8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  CFIE7 CFIE6 CFIE5 CFIE4 CFIE3 CFIE2 CFIE1 CFIE0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
CFIEx Cancellation Finished Interrupt Enable for Transmit Buffer x
Each Transmit Buffer has its own Cancellation Finished Interrupt Enable bit.
Value Description
0 Cancellation finished interrupt disabled.
1 Cancellation finished interrupt enabled.

----- datasheet p1516 -----
[[page 1516]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1516
48.6.45. MCAN Transmit Event FIFO Configuration
Name:  MCAN_TXEFC
Offset:  0xF0
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the bits CCE and INIT are set in MCAN CC Control Register.
Bit  31 30 29 28 27 26 25 24  
      EFWM[5:0]  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
      EFS[5:0]  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  EFSA[13:6]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  EFSA[5:0]      
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bits 29:24 – EFWM[5:0] Event FIFO Watermark
Value Description
0 Watermark interrupt disabled.
1-32 Level for Tx Event FIFO watermark interrupt (MCAN_IR.TEFW).
>32 Watermark interrupt disabled.
Bits 21:16 – EFS[5:0] Event FIFO Size
The Tx Event FIFO elements are indexed from 0 to EFS - 1.
Value Description
0 Tx Event FIFO disabled.
1-32 Number of Tx Event FIFO elements.
>32 Values greater than 32 are interpreted as 32.
Bits 15:2 – EFSA[13:0] Event FIFO Start Address
Start address of Tx Event FIFO in Message RAM (32-bit word address, see Message RAM
Configuration).
Write EFSA with the bits [15:2] of the 32-bit address.

----- datasheet p1517 -----
[[page 1517]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1517
48.6.46. MCAN Tx Event FIFO Status
Name:  MCAN_TXEFS
Offset:  0xF4
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
              TEFL EFF  
Access  R R  
Reset  0 0  
Bit  23 22 21 20 19 18 17 16  
        EFPI[4:0]  
Access  R R R R R  
Reset  0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
        EFGI[4:0]  
Access  R R R R R  
Reset  0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
      EFFL[5:0]  
Access  R R R R R R  
Reset  0 0 0 0 0 0  
Bit 25 – TEFL Tx Event FIFO Element Lost
This bit is a copy of interrupt flag MCAN_IR.TEFL. When MCAN_IR.TEFL is reset, this bit is also reset.
Value Description
0 No Tx Event FIFO element lost.
1 Tx Event FIFO element lost, also set after write attempt to Tx Event FIFO of size zero.
Bit 24 – EFF Event FIFO Full
Value Description
0 Tx Event FIFO not full.
1 Tx Event FIFO full.
Bits 20:16 – EFPI[4:0] Event FIFO Put Index
Tx Event FIFO write index pointer, range 0 to 31.
Bits 12:8 – EFGI[4:0] Event FIFO Get Index
Tx Event FIFO read index pointer, range 0 to 31.
Bits 5:0 – EFFL[5:0] Event FIFO Fill Level
Number of elements stored in Tx Event FIFO, range 0 to 32.

----- datasheet p1518 -----
[[page 1518]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1518
48.6.47. MCAN Tx Event FIFO Acknowledge
Name:  MCAN_TXEFA
Offset:  0xF8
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
        EFAI[4:0]  
Access  R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0  
Bits 4:0 – EFAI[4:0] Event FIFO Acknowledge Index
After the processor has read an element or a sequence of elements from the Tx Event FIFO, it has
to write the index of the last element read from Tx Event FIFO to EFAI. This will set the Tx Event FIFO
Get Index MCAN_TXEFS.EFGI to EFAI + 1 and update the FIFO 0 Fill Level MCAN_TXEFS.EFFL.

----- datasheet p1975 -----
[[page 1975]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1975
62. Revision History
Table 62-1. Rev. J - 02/2026
Section Name or Type Update Description
Features • Updated the QSPI Specifications from 256 to 512 MB of
Flash
Configuration Summary • Updated the USART/UART and USART/SPI specifications
in Table 1-1, 1-2, 1-3, and 1-4
Power Considerations • Removed an erroneous ground from the table in Power
Supplies
Interconnect • Added new notes for the AHBP and AHBS
ARM Cortex-M7 • Updated Table 15-1 in Arm Cortex-M7 Configuration
EEFC • Updated the text in Get Flash Descriptor Command to
reflect lock region size
SUPC • Removed erroneous Register reference in Register Write
Protection
• Updated the Register Reset Property for SUPC_MR
• Updated the Register Property for SUPC_WUIR
RSTC • Added notes to the following sections reflecting a correct
watchdog reset:
– General Reset
– RSTC_MR
PMC • Added a notes to the following sections:
– Core and Bus Independent Clocks for Peripherals
– Startup from Embedded Flash
– Main Crystal Oscillator Failure Detection
• Added a note to the PMC_FSMR Register for
improvements to power consumption
• Updated the table for the CSS bitfield in the PMC_PCKx
Register
• Updated the table for the GCLKCSS bitfield in the
PMC_PCR Register
• Updated the PMC_SLPWLK_ER1 Register with an
extended bitfield for PIDx
PIO • Updated the PIO_PCISR Register with the removal of
obsolete bitfields
SMC • Added a note to the SMC_WPSR Register regarding Write
Protection violations

----- datasheet p1976 -----
[[page 1976]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1976
Table 62-1. Rev. J - 02/2026 (continued)
Section Name or Type Update Description
XDMAC • Updated the bitfields in the following registers to
properly display 24 bits:
– XDMAC_GIE
– XDMAC_GID
– XDMAC_GIM
– XDMAC_GIS
– XDMAC_GE
– XDMAC_GD
– XDMAC_GS
– XDMAC_GRS
– XDMAC_GWS
– XDMAC_GRWS
– XDMAC_GRWR
– XDMAC_GSWR
– XDMAC_GSWS
– XDMAC_GSWF
• Updated the following Registers to properly display
offsets:
– XDMAC_CIE
– XDMAC_CID
– XDMAC_CIM
– XDMAC_CIS
– XDMAC_CSA
– XDMAC_CDA
– XDMAC_CNDA
– XDMAC_CNDC
– XDMAC_CUBC
– XDMAC_CBC
– XDMAC_CC
– XDMAC_CDS_MSP
– XDMAC_CSUS
– XDMAC_CDUS

----- datasheet p1977 -----
[[page 1977]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1977
Table 62-1. Rev. J - 02/2026 (continued)
Section Name or Type Update Description
GMAC • Added the TXLPIEN bitfield to the GMAC_NCR Register
• Removed the GBE bitfield from the GMAC_NCFGR
Register
• Added the RXLPIS bitfield to the GMAC_NSR Register
• Updated bitfield naming in the GMAC_UR Register
• Removed obsolete bitfields form the GMAC_TSR Register
• Updated the offsets for the following registers:
– GMAC_ISRPQx
– GMAC_TBQBAPQx
– GMAC_RBQBAPQx
– GMAC_RBSRPQx
– GMAC_ST1RPQx
– GMAC_ST2RPQx
– GMAC_IERPQx
– GMAC_IDRPQx
– GMAC_IMRPQx
– GMAC_ST2CW0x
– GMAC_ST2CW1x
USBHS • Updated the notes in the Description to reflect DMA
features and Mixed speed devices
• Updated the USBHS_DEVCTRL Register with a new note
for the DETACH bit for High Speed Mode
• Renumbered the DMA_ bitfield in the following registers:
– USBHS_DEVISR
– USBHS_DEVIFR
– USBHS_DEVIMR
– USBHS_DEVIDR
– USBHS_DEVIER
– USBHS_HSTISR
– USBHS_HSTIFR
– USBHS_HSTIMR
– USBHS_HSTIDR
– USBHS_HSTIER
SPI • Removed an obsolete bitfield from the SPI_SR Register
• Removed obsolete bitfields from the SPI_WPMR Register
QSPI • Updated Transfer Delays with a new bulleted point about
delays
• Removed the TAMPCLR bitfield from the QSPI_MR
Register
• Removed obsolete bitfields from the QSPI_IFR Register
TWIHS • Added a note to Repeated Start
SSC • Added a note to Transmit Operations to deal with
Unexpected delays

----- datasheet p1978 -----
[[page 1978]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1978
Table 62-1. Rev. J - 02/2026 (continued)
Section Name or Type Update Description
I2SC • Added a new note to I2S Reception and Transmission
Sequence
USART • Added a new note to Baud Rate Generator for
performing baud rate detection
• Added a new note to Hardware Handshaking regarding
CTS and RTS signals
• Added a note to Bit Error for resetting and re-enabling the
transmitter
AFEC • Removed an erroneous register reference from Register
Write Protection
• Updated the Register property for AFEC_CSELR
• Updated the note in the AOFF bitfield of the AFEC_COCR
Register to provide offset error compensation
instructions
TRNG • Updated the following sections to reflect updated NIST
Standards:
– Description
– Embedded Characteristics
• Renamed the WAKEY Bitfield to KEY for the TRNG_CR
Register
AES • Added the LOADSEED bitfield to the AES_CR Register
Electrical Characteristics for SAM V70/V71 • Updated the following sections with new voltage
specifications:
• QSPI Timings
• SMC Timings
• USART SPI Timings
Table 62-2. Rev. H - 08/2023
Section Name or Type Update Description
General No content changes compared with previous revision.
Table 62-3. Rev. G - 07/2022
Section Name or Type Update Description
General Terminology used in this document may not match with the contents of other Microchip
documentation, previous versions of this document, and collateral. For any questions or
concerns regarding terminology, contact a Microchip support or sales representative.
This revision contains numerous typographical updates throughout the document. All other
updates are listed as follows.
Features • Deprecated SDRAMC content
Configuration Summary • Deprecated SDRAMC content
Ordering Information • Addressed minor word changes for CAN-FD in the Production Series section of the Diagram
Block Diagram • Deprecated SDRAMC content in all four diagrams
Signal Description • Deprecated SDRAMC content

----- datasheet p1979 -----
[[page 1979]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1979
Table 62-3. Rev. G - 07/2022 (continued)
Section Name or Type Update Description
Package and Pinout • Deprecated the SDRAMC content in the following tables:
– 144-Lead Package Pinout
– 100- Lead Package Pinout
Input/Output Lines • Added a new note to General-Purpose I/O Lines and removed erroneous Ohms reference
from the figure
Product Mapping • Deprecated SDRAMC content
Peripherals • Updated the table in Peripheral Identifiers to deprecate SDRAMC content
MATRIX • Updated the Register Reset values for the following Registers:
– MATRIX_MCFGx
– MATRIX_SCFGx
– MATRIX_PRASx
– MATRIX_PRBSx
– CCFG_DYNCKG
• Deprecated SDRAMC content in the CCFG_SMCNFCS Register
Clock Generator • Added a note to Main RC Oscillator Frequency Adjustment
External Bus Interface • Deprecated SDRAMC content in the following sections:
– Description
– Embedded Characteristics
– EBI Block Diagram
– I/O Lines Description
– Functional Description
– Bus Multiplexing
• Updated the tables in Hardware Interface to remove all SDRAMC content
SDRAMC • This chapter was deprecated
XDMAC • Restructured the content in Descriptor Structure Members Description, and added new
topics:
– View 0 Descriptor
– View 1 Descriptor
– View 2 Descriptor
– View 3 Descriptor
ISI • Replaced Missing Registers
GMAC • Updated the Register Reset value for the GMAC_DCFGR Register
SPI • Updated the description for the SPIDIS Bitfield in the SPI_CR Register
QSPI • Deprecated SDRAMC content in Peripheral Deselection with DMA
• Updated the table for the NBBITS Bitfield in the QSPI_MR Register
• Updated the TFRTYP Bitfield in the QSPI_IFR Register to span two bits
• Updated Instruction Frame Transmission Examples - removed Figure 41-20
• Updated the APBTFRTYP bit in the register QSPI_IFR
PWM • Added a note to Output Override

----- datasheet p1980 -----
[[page 1980]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1980
Table 62-3. Rev. G - 07/2022 (continued)
Section Name or Type Update Description
Electrical Characteristics
for SAM V70/V71
• Updated the figure titles in QSPI Characteristics
• Deprecated SDRAM Timings
Electrical Characteristics
for SAM E70/S70
• Updated the figure titles in QSPI Characteristics
• Deprecated SDRAM Timings
Schematic Checklist • Deprecated SDRAMC content from the table in Memory Controllers and removed a
schematic associated with SDRAMC
Table 62-4. Rev. F - 11/2021
Section Name or
Type
Update Description
General The I2C, SPI and I2S standards use the terminology "Master" and "Slave.” The equivalent Microchip
terminology used in this document is "Host" and "Client" respectively.
Terminology used in this document may not match with the contents of other Microchip
documentation, previous versions of this document, and collateral. For any questions or concerns
regarding terminology, contact a Microchip support or sales representative.
This revision contains numerous typographical updates throughout the document. All other updates
are listed as follows.
Ordering
Information
Updated the Ordering Information diagram to show ANB.
Signal Description Added a new comment for XIN, XOUT, XIN32, and XOUT32.
Package and Pinout Minor typographical updates were done to the GTSUCOMP entries in the following tables:
• 144-Lead Package Pinout
• 100- Lead Package Pinout
• 64-Lead Package Pinout
The 64-Lead Package Pinout had a new note added stating limitations, and a table for USART
Functionality was added.
Input/Output Lines • In System I/O Lines a new note was added to the table System I/O Configuration Pin List
• In  ERASE Pin the third line item was replaced with new text
MATRIX Added a new paragraph to the description for the MATRIX_SCFGx Register
RSWDT Added a Caution note to the Functional Description.
PMC • Added a new paragraph to SysTick External Clock
• Updated the Register reset for PMC_SR
PIO • Updated the Port n I/O Line Control Logic figure to reflect proper ‘n’ values in Functional
Description
• Updated register numbering in the following sections:
– I/O Line or Peripheral Function Selection
– Peripheral A, B, C, or D Selection
– Output Control
– I/O Lines Lock
– I/O Lines Programming Example
• Updated the numbering on the following registers:
– PIO_ABCDSR0
– PIO_ABCDSR1
– PIO_DRIVER
XDMAC Replaced the text in “Suspending a Channel”

----- datasheet p1981 -----
[[page 1981]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1981
Table 62-4. Rev. F - 11/2021 (continued)
Section Name or
Type
Update Description
GMAC Updated the following registers with a new property and new bitfield properties:
• GMAC_ISRPOx
USBHS • Added a note to the Description of USB Pipes/Endpoints table in Description
• Updated the USBHS_HSTPIPCFGx register with new bitfield numbering for PEPNUM
QSPI Updated the QSPI_MR register with proper naming for mentioned registers.
I2SC Updated the Signal naming in the diagrams for the following sections:
• I2S Reception and Transmission Sequence
• I2SC Application Examples
USART • Simplified the language in Description
• Corrected the name of an I/O line in I/O Lines Description
• Removed erroneous text from Modem Mode
PWM • Updated the Signal naming in the Block Diagram
• Updated the Half-Bridge Converter Application: Feedback Regulation figure in PWM Push-Pull
Mode
• Updated the Fault Protection figure with new signal numbering in Fault Protection
• Updated register numbering in Recoverable Fault
• Updated the register numbering in the External Event Source Selection table in PWM External
Trigger Mode
• Updated register numbering in Application Example
• Updated the PWM_ETRGx Register with new information for the TRGSRC bitfield
AFEC Updated the AFEC_COSR Register with a new bit information for the CSEL bit.
TRNG Updated Functional Description with text for inserting a 100 ms delay.
Electrical
Characteristics for
SAM V70/V71
• Updated the note to the VDDIO Supply Monitor table in DC Characteristics
• Added TRNG Warm-Up Time
Electrical
Characteristics for
SAM E70/S70
• Updated the note to the VDDIO Supply Monitor table in DC Characteristics
• Added TRNG Warm-Up Time
Schematic Checklist • Updated the table in Serial Wire Debug Interface with the proper Ohm (Ω) numbers, and updated
the following figures with proper numbering for K
– SWD Schematic Example with a 10-pin Connector
– SWD Schematic Example with a 20-pin Connector
• Updated PIOs with new text for XIN32 and XOUT32
Table 62-5. Rev. E - 12/2020
Section Name or Type Update Description
Features Updated 256 MB to 128 MB for the Memories section.
Configuration Summary Removed USB type for LQFP Packages
Pinout Corrected values in the Signal column for the 64-Lead Package Pinout
Power Considerations • Updated Power Supplies
• Added a Note to the end of the Backup Mode section
Product Mapping Removed an erroneous figure reference.
Debug and Test
Features
Added information regarding multidrop support to the second item in Embedded Characteristics

----- datasheet p1982 -----
[[page 1982]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1982
Table 62-5. Rev. E - 12/2020 (continued)
Section Name or Type Update Description
SAM-BA Boot Program • Updated the formatting of Embedded Characteristics to read properly
• Updated the temperature verbiage in Hardware and Software Constraints
FFPI • Updated Device Configuration with new information for the Oscillator in Bypass mode
• Updated Flash Write Command with additional text for the WP Command
EFC • Updated Embedded Flash Organization with new information for the Flash Address Space
• Updated the following Sections with new information for Flash error:
– Write Commands
– Erase Commands
– Lock Bit Protection
– GPNVM Bit
– User Signature Area
SUPC Added a note to the Supply Monitor section
RSTC Updated General Reset with a new signal for NRST on the General Reset Timing Diagram
PMC • Updated Main Crystal Oscillator in the Clock Generator section with new SLCK periods
• Updated the Register Summary to properly display
• Updated the bit numbering in the PMC_PCER1 and PMC_PCSR1 Registers
SDRAMC Updated the table for the CAS bit for the SDRAMC_CR Register
SMC Updated the Register Offsets and Offset Equations for Proper display for the following registers:
• SMC_CYCLE
• SMC_PULSE
• SMC_MODE
• SMC_SETUP
XDMAC Updated DMA Controller Peripheral Connection with new information in the table for channel 1,
transmit 31
GMAC • Updated MAC Transmit Block with the removal of erroneous text
• Updated the register properties for the following registers:
– OTLO
– OTHI
– FT
– BCFT
– MFT
– ORLO
– ORHI
– FR
– BCFR
– MFR
USBHS Updated the SPEED bit description in the USBHS_SR register
HSMCI Updated the following registers:
• HSMCI_RSPR: Added a new note
• HSMCI_FIFOx: New register offset
QSPI • Updated the Description with new text for Master Mode
• Updated the WDRBT Bit description in the QSPI_MR Register

----- datasheet p1983 -----
[[page 1983]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1983
Table 62-5. Rev. E - 12/2020 (continued)
Section Name or Type Update Description
TWIHS Added a description to the LOCKCLR bit in the TWIHS_CR register
MCAN Updated the reset property for the MCAN_CREL Register
AFEC Added a new table to the TRANSFER bit of the AFEC_MR register
Electrical Characteristics
for SAM V70/V71
• Updated the VDDIO Supply Monitor Table with a new note
• Updated the table in 32.768 kHz Crystal Oscillator Characteristics
• Updated the Max Spec in the table for XIN32 Clock Characteristics in Bypass Mode
Electrical Characteristics
for SAM E70/S70
• Updated the VDDIO Supply Monitor Table with a new note
• Updated the table in 32.768 kHz Crystal Oscillator Characteristics
• Updated the Max Spec in the table for XIN32 Clock Characteristics in Bypass Mode
Table 62-6. Rev. D - 02/2019
Section Name or Type Update Description
Signal Description Updated the Signal Description List.
Input/Output Lines Updated text in ERASE Pin.
Memories Updated text in Embedded Flash Overview.
Peripherals Updated the table Peripheral Identifiers.
Enhanced Embedded Flash Controller (EEFC) Updated text in:
• Write Commands
• Erase Commands
• EEFC_FCR register for the FCMD bit
Power Management Controller (PMC) Corrected the bitfield for the PCKRDY7 bit in the PMC_IMR
register.
External Bus Interface (EBI) Corrected erroneous voltage description.
Quad Serial Peripheral Interface (QSPI) Corrected the missing bitfield WIDTH in QSPI_IFR.
Timer Counter (TC) Corrected the Register offset for TC_QIDR.
Electrical Characteristics for SAM V70/V71 • Updated the DC Characteristics table
• Updated the Power Consumption description
• Updated the  Flash Characteristics table in Embedded
Flash Characteristics
• Corrected text and equations under Maximum SPI
Frequency for Master Read Mode and Slave Write Mode
• Updated the SPI Timings section
• Updated SMC Timings and the sub-sections Read Timings
and Write Timings
• Updated USART SPI Timings

----- datasheet p1984 -----
[[page 1984]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1984
Table 62-6. Rev. D - 02/2019 (continued)
Section Name or Type Update Description
Electrical Characteristics for SAM E70/S70 • Updated the DC Characteristics table
• Updated the Power Consumption description
• Updated Embedded Flash Characteristics
• Corrected text and equations under Maximum SPI
Frequency for Master Read Mode and Slave Write Mode
• Updated the SPI Timings section
• Updated SMC Timings and the sub-sections Read Timings
and Write Timings
• Updated USART SPI Timings
• Updated SSC Timings section with corrections to Timing
Conditions
Schematic Checklist Updated the schematics in Memory Controllers.
Table 62-7. Rev. C - 10/2018
Section Name or Type Update Description
General Updates • PMC - Added missing PCKRDY7, which is missing in the
PMC_IER, PMC_IDR and PMC_SR registers.
• MCAN - Changed reset value for the MCAN_CREL register.
• AFE - Changed CHNB bit field offset in the AFEC_LCDR
register
Package Drawings Added the following package mechanical drawings:
• LQFP144, 144-lead LQFP, 20x20 mm, pitch 0.5 mm
• LFBGA144, 144-ball LFBGA, 10x10 mm, pitch 0.8 mm
• TFBGA144, 144-ball TFBGA, 10x10 mm, pitch 0.8 mm
• UFBGA144, 144-ball UFBGA, 6x6 mm, pitch 0.4 mm
• LQFP100, 100-lead LQFP, 14x14 mm, pitch 0.5 mm
• TFBGA100, 100-ball TFBGA, 9x9 mm, pitch 0.8 mm
• VFBGA100, 100-ball VFBGA, 7x7 mm, pitch 0.65 mm
• LQFP64, 64-lead LQFP, 10x10 mm, pitch 0.5 mm
• QFN64, 64-pad QFN 9x9 mm, pitch 0.5 mm, with wettable
flanks
Table 62-8. Rev. B - 05/2018
Section Name or Type Update Description
General Updates Updated “Package and Pinout” and “Electrical Characteristics”
sections to fix issues after merging individual data sheets.
Table 62-9. Rev. A - 04/2018
Section Name or Type Update Description
General Updates • Updated from Atmel to Microchip style and template
• Literature number: was changed from the Atmel 44003E
to a Microchip DS number
• Data sheet revision letter restarted to "A"
• ISBN number added

----- datasheet p1985 -----
[[page 1985]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1985
Table 62-10. SAM E70/S70/V70/V71 Datasheet Rev. 44003E – Revision History
Date Changes
12-Oct-16 Removed Preliminary status from the data sheet.
Renamed instances of Timer Counter (TC) in:
- Figure 10-1 “Product Mapping”
- Table 12-1 “Real-time Event Mapping List”
- Table 14-1 “Peripheral Identifiers”
Restructured Section 1. ”Description”.
Table 2-1 “Configuration Summary” : Added Note (3) on USART/UART functionality. Reorganized table notes.
Table 6-3 “64-lead LQFP Package Pinout” : deleted signal names for pins 50, 51, 53 and 54 for PIO Peripheral D.
(now unassigned)
Table 14-1 “Peripheral Identifiers” : TWIHS0/1 instances read now as I2C-compatible.
Section 15. ”ARM Cortex-M7”
Number of IRQs changed to 74 in Table 15-3 “ARM Cortex-M7 Configuration” and Section 15.4.6.3 ”Interrupt
Program Status Register”.
Section 23. ”Supply Controller (SUPC)”
Section 23.4.10 ”Register Write Protection”: in list of protectable registers, removed “System Controller Write
Protection Mode Register”.
Section 24. ”Watchdog Timer (WDT)”
Removed references to LOCKMR in Section 24.4 ”Functional Description”, Section 24.5.1 ”Watchdog Timer Control
Register” and Section 24.5.2 ”Watchdog Timer Mode Register”.
Section 24.5.2 ”Watchdog Timer Mode Register”: corrected access to ‘Read/Write Once’.
Section 27. ”Real-time Clock (RTC)”
Reworked Positive Correction section in Figure 27-5 “Calibration Circuitry Waveforms”.
Section 30. ”Clock Generator”
Updated Section 30.5.2 ”Main RC Oscillator Frequency Adjustment”
Section 31. ”Power Management Controller (PMC)”
Figure 31-1 “General Clock Distribution Block Diagram”: updated PMC_PCR block.
Section 31.4 ”Master Clock Controller”: added note concerning fields MDIV and CSS.
“Core and Bus Independent Clocks for Peripherals” now Section 31.8 (was Section 32.12).
Table 31-1 “Clock Assignments” : added note on PCKx requirements.
Section 31.9 ”Peripheral and Generic Clock Controller”: changed title (was “Peripheral Clock Controller”) and
updated content regarding generic clock.
Section 31.12 ”Programmable Clock Output Controller”: in second paragraph, modified range of selectable
Output Signal dividing values from “a power of 2 between 1 and 64” to “1 to 256”.
Section 31.17 ”Recommended Programming Sequence”: in Step 8, modified range of PCKx prescaler selectable
values from “1, 2, 4, 8, 16, 32, 64” to “1 to 256”.
Table 31-4 “Register Mapping” : defined 0x0040_4040 as PMC_OCR reset value; deleted footnote “The reset value
depends on factory settings.”
Section 31.20.1 ”PMC System Clock Enable Register”, Section 31.20.2 ”PMC System Clock Disable Register” and
Section 31.20.3 ”PMC System Clock Status Register”: bit 15 modified to PCK7 (was ‘reserved’).
Section 31.20.10 ”PMC Clock Generator PLLA Register”: changed DIVA description for value ‘0’.
cont’d on next page
12-Oct-16 Section 33. ”External Bus Interface (EBI)”
Table 33-1 “EBI I/O Lines Description” : added Note (1) on SDCK.
Section 34. ”SDRAM Controller (SDRAMC)”
Section 34.7.3 ”SDRAMC Configuration Register”: in TWO_CS description, added “This feature is not supported
when SDR-SDRAM device embeds two internal banks.” Updated description tables for NC and NR fields.

----- datasheet p1986 -----
[[page 1986]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1986
Table 62-10. SAM E70/S70/V70/V71 Datasheet Rev. 44003E – Revision History (continued)
Date Changes
Section 36. ”DMA Controller (XDMAC)”
Table 36-1 “Peripheral Hardware Requests” : replaced line with ‘DACC - Transmit - 30’ by two lines ‘DACC0 -
Transmit - 30’ and ‘DACC1 - Transmit - 31’
Added information regarding XDMAC_CC.INITD in Section 36.8 ”XDMAC Software Requirements” and Section
36.9.28 ”XDMAC Channel x [x = 0..23] Configuration Register”.
Section 36.9.3 ”XDMAC Global Weighted Arbiter Configuration Register”: replaced “XDMAC scheduler” with “DMAC
scheduler” throughout.
Section 39. ”Ethernet MAC (GMAC)”
Section 39.2 ”Embedded Characteristics”: deleted queue sizes (now found in Table 39-5 “Queue Size” ).
Section 39.6.3.9 ”Priority Queueing in the DMA”: added Table 39-5 “Queue Size” and updated queue sizes.
Section 39.6.15 ”Time Stamp Unit”: changed pin reference from “TIOB11/PD22” to “TIOA11/PD21”.
Section 39.6.18 ”Energy-efficient Ethernet Support”: removed all references to Gigabit Ethernet.
Updated Section 39.6.19 ”802.1Qav Support - Credit-based Shaping”: added definitions of portTransmitRate and
IdleSlope; updated content on queue priority management.
Section 39.6.20 ”LPI Operation in the GMAC”: Updated steps for transmit and receive paths.
Section 39.8.1 ”GMAC Network Control Register” changed description of NRTSM bit.
Section 39.8.107 ”GMAC Received LPI Time” and Section 39.8.109 ”GMAC Transmit LPI Time”: corrected ‘PCLK’ to
‘MCK” in field description.
Section 39.8.115 ”GMAC Credit-Based Shaping IdleSlope Register for Queue A” and Section 39.8.116 ”GMAC
Credit-Based Shaping IdleSlope Register for Queue B”: updated example for calculation of IdleSlope.
Section 41. ”Serial Peripheral Interface (SPI)”
Section 41.7.4 ”SPI Slave Mode”: added paragraph on SFERR flag.
Updated Section 41.7.5 ”Register Write Protection”.
Section 41.8.1 ”SPI Control Register”: below register table, added “This register can only be written if the WPCREN
bit is cleared in the SPI Write Protection Mode Register.”
Section 41.8.6 ”SPI Interrupt Enable Register”, Section 41.8.7 ”SPI Interrupt Disable Register”: below each register
table, added “This register can only be written if the WPITEN bit is cleared in the SPI Write Protection Mode
Register.”
Section 41.8.5 ”SPI Status Register”: added bit SFERR at index 12 and bit description.
Section 41.8.10 ”SPI Write Protection Mode Register”: added bit WPITEN at index 1 and bit description. Added bit
WPCREN at index 2 and bit description.
12-Oct-16 Section 42. ”Quad Serial Peripheral Interface (QSPI)”
Section 42.1 ”Description”: added Note on device support.
Section 42.6.5 ”QSPI Serial Memory Mode”: updated text on data transfer constraint.
Figure 42-9 “Instruction Transmission Flow Diagram”: corrected typos:
--- “Wait for flag QSPI_SR.INSTRE ... “ (was “QSPI_CR“)
--- “Wait for flag QSPI_SR.CSR ... “ (was “QSPI_CR“)
- Added new instruction: “Read QSPI_SR (dummy read) to clear QSPI_SR.INSTRE and QSPI_SR.CSR“.
Updated Figure 42-8 “Instruction Frame”, Figure 42-10 “Continuous Read Mode”, Figure 42-16 “Instruction
Transmission Waveform 6”, Figure 42-17 “Instruction Transmission Waveform 7” and Figure 42-19 “Instruction
Transmission Waveform 9”.
Section 46. ”Universal Synchronous Asynchronous Receiver Transceiver (USART)”
Section 46.4 ”I/O Lines Description”: removed mention
[...trimmed for sample render...]

----- datasheet p1987 -----
[[page 1987]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1987
Table 62-10. SAM E70/S70/V70/V71 Datasheet Rev. 44003E – Revision History (continued)
Date Changes
Section 50. ”Timer Counter (TC)”
Section 50.6.16.2 ”Input Preprocessing”: removed unit following equation in 3rd paragraph. Added limitation on
maximum pulse duration.
Section 50.6.16.4 ”Position and Rotation Measurement”: in 3rd paragraph, added “The process must be started by
configuring TC_CCR.CLKEN and TC_CCR.SWTRG.”
“Detecting a Missing Index Pulse” now Section 50.6.16.6 (was Section 50.6.17). Corrected value of TC_RC0.RC in
example in 2nd paragraph.
Added Section 50.6.16.7 ”Detecting Contamination/Dust at Rotary Encoder Low Speed”.
Section 50.7.16 ”TC Block Mode Register”: added AUTOC at index 18 and bit description. Added MAXCMP at index
[29:26] and field description. Updated MAXFILT field description.
Section 50.7.17 ”TC QDEC Interrupt Enable Register”, Section 50.7.17 ”TC QDEC Interrupt Enable Register”, Section
50.7.17 ”TC QDEC Interrupt Enable Register” and Section 50.7.17 ”TC QDEC Interrupt Enable Register”: added bit
MPE at index 3 and bit description
Section 51. ”Pulse Width Modulation Controller (PWM)”
Throughout, “PWMTRG” and “EXTTRG” renamed to “PWMEXTRG”.
Updated Figure 51-1 “Pulse Width Modulation Controller Block Diagram”.
Updated section “Recoverable Fault”.
Updated Figure 51-16 “Fault Protection”.
Section 51.6.7 ”Register Write Protection”: added PWM_IER1, PWM_IDR1, PWM_IER2 and PWM_IDR2 to list of
write-protected registers in Register group 1.
Section 51-8 ”Register Mapping”: modified offsets for “PWM External Trigger Register 1”, “PWM Leading-Edge
Blanking Register 1”, “PWM External Trigger Register 2” and “PWM Leading-Edge Blanking Register 2”.
Section 51.7.5 ”PWM Interrupt Enable Register 1”, Section 51.7.6 ”PWM Interrupt Disable Register 1”, Section
51.7.14 ”PWM Interrupt Enable Register 2”, Section 51.7.15 ”PWM Interrupt Disable Register 2”: below each
register table, added “This register can only be written if bits WPSWS1 and WPHWS1 are cleared in the PWM
Write Protection Status Register.”
12-Oct-16 Section 52. ”Analog Front-End Controller (AFEC)”
Section 52.5.7 ”Fault Output”: updated section with details on AFEC_TEMPMR and
AFEC_TEMPCWR.
Section 52.7.2 ”AFEC Mode Register”: updated TRACKTIM description.
Section 53. ”Digital-to-Analog Converter Controller (DACC)”
Table 53-1 “DACC Signal Description” : corrected pin names to VREFP and VREFN (were ADVREFP and ADVREFN).
Section 54. ”Analog Comparator Controller (ACC)”
Table 54-1 “ACC Signal Description” : modified Description for DAC0, DAC1 signals.
Section 54.7.7 ”ACC Analog Control Register”: updated HYST definition.
Section 57. ”Advanced Encryption Standard (AES)”
Section 57.2 ”Embedded Characteristics”: replaced “12/14/16 Clock Cycles Encryption/Decryption Processing
Time...” with “10/12/14 Clock Cycles Encryption/Decryption Inherent Processing Time...”.
Section 58. ”Electrical Characteristics”
Table 58-3 “DC Characteristics” : removed Note 2 on current injection.
Table 58-4 “DC Characteristics” : voltage input level defined for the RST and TEST I/O types. Updated max values
for IIL and IIH.
Updated Table 58-15 “Typical Current Consumption in Wait Mode” .
Table 58-30 “VREFP Electrical Characteristics” : updated VVREFP parameter values.
Added new Table 58-34 “AFE INL and DNL, fAFE Clock =<20 MHz max, IBCTL=10” and Tab
[...trimmed for sample render...]

----- datasheet p1988 -----
[[page 1988]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1988
Table 62-10. SAM E70/S70/V70/V71 Datasheet Rev. 44003E – Revision History (continued)
Date Changes
Section 63. ”Errata”
Added:
- Section 63.1.16 ”Universal Synchronous Asynchronous Receiver Transmitter (USART)”: “Bad frame detection
issue”
- Section 63.2.4 ”ARM Cortex-M7”: “All issues related to the ARM r1p1 core are described on the ARM site”
- Section 63.2.6 ”Inter-IC Sound Controller (I2SC)”: “I2SC first sent data corrupted”
- Section 63.2.12 ”Universal Synchronous Asynchronous Receiver Transmitter (USART)”: “Bad frame detection
issue”
Deleted:
- Section 63.1.1 ”AFE Controller (AFEC)”: “AFE max sampling frequency is 1.74 Msps”
- Section 63.2.1 ”AFE Controller (AFEC)”: “AFE max sampling frequency is 1.74 Msps”
End
Table 62-11. SAM E70/S70/V70/V71 Datasheet Rev. 44003D – Revision History
Date Comments
01-June-16 “Introduction”
AFE maximum sampling frequency now 1.7 Msps.
“Features”
Main RC oscillator default frequency changed to 12 MHz.
AFE maximum sampling frequency now 1.7 Msps.
Section 2. “Configuration Summary”
Table 2-1 “Configuration Summary”: on QFN64 package, HS USB now supported.
Table 4-1 “Signal Description List”: updated ‘Comments’ column for for signals PCK0–PCK2, TRACECLK,, URXDx,
Timer Counter - TC and for CANTXx. Added comment on Programmable Clock Output for PCK7 and on I2SC for
GCLK.
Table 6-1 “144-lead Package Pinout”: CANRX1 now shown as not available on PD28.
Added signal type for I2SC signals. Updated notes (5) and (10).
Table 6-2 “100-lead Package Pinout”: Added signal type for I2SC signals. Updated notes (5) and (10).
Table 6-3 “64-lead LQFP Package Pinout”: updated notes (4) and (9).
Section 7.2.1 “Powerup”: updated equation for minimum VDDCORE slope.
Table 14-1 “Peripheral Identifiers”: Added IDs 71, 72, 73.
Section 19. “Bus Matrix (MATRIX)”
Section 19.1 “Description”, Section 19.2 “Embedded Characteristics”: number of masters changed to 13.
Table 19-1 “Bus Matrix Masters” and Table 19-3 “Master to Slave Access”: added Master 12: Cortex-M7.
Table 19-3 “Master to Slave Access”: changed access for Master 0/Slave 6.
Added Section 19.3.6 “Configuration of Automatic Clock-off Mode”.
Table 19-4 “Register Mapping”: added register CCFG_DYNCFG at offset 0x011C and register CCFG_PCCR at offset
0x0118.
Added Section 19.4.8 “Peripheral Clock Configuration Register”.
Added Section 19.4.9 “Dynamic Clock Gating Register”.
Section 21. “Chip Identifier (CHIPID)”
Updated Table 21-1 “SAM V71 Chip ID Registers”. Added notes (1) and (2).
Section 23. “Supply Controller (SUPC)”
Section 23.4.3 “Core Voltage Regulator Control/Backup Low-power Mode”: removed information on Backup
mode entry via WFE. Corrected ONREG polarity.
Figure 23-6 “Raising the VDDIO Power Supply”: removed Flash frequency in Note.
Section 23.4.10 “Register Write Protection”: deleted Section 23.5.7 “Supply Controller Wakeup Inputs Register”
from list of write-protected registers. Added Section 23.5.9 “System Controller Write Protection Mode Register”.
cont’d
01-June-16 Section 24. “Watchdog Timer (WDT)”

----- datasheet p1989 -----
[[page 1989]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1989
Table 62-11. SAM E70/S70/V70/V71 Datasheet Rev. 44003D – Revision History (continued)
Date Comments
Section 24.4 “Functional Description”: Added detail on LOCKMR bit in paragraph starting “WDT_MR can be
written...” Modified paragraph starting with “The reload of the WDT must occur...”.
Table 24-1 “Register Mapping”: modified Access for Section 24.5.2 “Watchdog Timer Mode Register”.
Section 24.5.1 “Watchdog Timer Control Register”: LOCKMR bit now at index 4 (was ‘reserved’).
Section 24.5.2 “Watchdog Timer Mode Register”: modified access and updated Note (1).
Section 25. “Reinforced Safety Watchdog Timer (RSWDT)”
Updated Figure 25-1 “Reinforced Safety Watchdog Timer Block Diagram”.
Section 26. “Reset Controller (RSTC)”
‘Slow crystal’ changed to ‘32.768 kHz’ throughout.
Updated figures:
- Figure 26-1 “Reset Controller Block Diagram”
- Figure 26-3 “General Reset Timing Diagram”
- Figure 26-4 “Watchdog Reset Timing Diagram”
- Figure 26-5 “Software Reset Timing Diagram””
- Figure 26-6 “User Reset Timing Diagram”
Added Note to Section 26.4.1 “Overview”.
Updated Section 26.4.3.3 “Watchdog Reset”: Replaced “is set” with “is written to 1” and “is reset” with “is written
to 0”.
Section 26.5.3 “RSTC Mode Register”: updated URSTIEN description.
Section 27. “Real-time Clock (RTC)”
Updated Section 27.5.6 “Updating Time/Calendar”.
Section 29. “SDRAM Controller (SDRAMC)”
Section 29.5.1 “SDRAM Device Initialization”: updated first step.
cont’d
01-June-16 Section 31. “Clock Generator”
Oscillator naming changed throughout to:
- Slow RC oscillator
- 32.768 kHz crystal oscillator
- Main RC oscillator
- Main crystal oscillator
Main RC oscillator default frequency changed to 12 MHz throughout.
Updated Figure 31-1 “Clock Generator Block Diagram”.
Section 31.4 “Slow Clock”: changed ‘powered up’ to ‘powered’.
Updated Section 31.4.1 “Slow RC Oscillator (32 kHz typical)”.
Section 31.4.2 “32.768 kHz Crystal Oscillator”: identified default state. Updated details on XIN32 and XOUT32.
Deleted sentence on external capacitors and figure “Typical 32.768 kHz Crystal Oscillator Connection”. Updated
paragraph on selecting the source of Slow clock.
Updated Figure 31-2 “Main Clock (MAINCK) Block Diagram”.
Added Figure 31-3 “Main Frequency Counter Block Diagram”.
Section 31.5.1 “Main RC Oscillator”: added Note in paragraph on output frequency. Corrected two occurrences
of ‘Main clock’ to ‘Main RC oscillator’. Deleted recommendation to disable oscillators under certain conditions.
Moved paragraph on adjusting Main RC osc frequency to Section 31.5.2 “Main RC Oscillator Frequency
Adjustment”.
Section 31.5.2 “Main RC Oscillator Frequency Adjustment”: updated 1st and last paragraphs. Deleted some
redundant content.
Section 31.5.3 “Main Crystal Oscillator”: updated information on programming startup time.
Section 31.5.4 “Main Clock Source Selection”: updated list of selectable main clock sources.
Section 31.5.6 “Main Frequency Counter” renamed section (was “Main Clock Frequency Counter”). Updated 1st
paragraph.
Section 31.5.7 “Switching Main Clock between the RC Oscillator and Crystal Oscillator” now part of Section 31.5.6
“Main Frequency Counter”.

----- datasheet p1990 -----
[[page 1990]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1990
Table 62-11. SAM E70/S70/V70/V71 Datasheet Rev. 44003D – Revision History (continued)
Date Comments
Section 31.6 now titled ”PLLA Clock” (was “Divider and PLL Block”).
Section 31.6.1 “Divider and Phase Lock Loop Programming”: updated information on changing MAINCK
characteristics.
Section 31.7 now titled ”UTMI PLL Clock” (was UTMI Phase Lock Loop Programming). Added paragraph on
multiplying factors.
cont’d
01-June-16 Section 32. “Power Management Controller (PMC)”
Main RC oscillator default frequency changed to 12 MHz throughout.
Updated Section 31.1 “Description”.
Section 32.2 “Embedded Characteristics”: updated bullet on Clock sources, Peripheral clocks and on Generic
clocks. Deleted bullet on Embedded Trace Macrocell (ETM).
Updated Figure 32-1 “General Clock Distribution Block Diagram”.
Updated Section 32.4 “Master Clock Controller”.
Table 32-1 “Clock Assignment”: added PCK7 assignment.
Section 32.13 “Fast Startup”: updated processor restart period. Deleted sequence “Prior to instructing the device
to enter Wait mode...”.
Section 32.20.4 “PMC Peripheral Clock Enable Register 0”, Section 32.20.5 “PMC Peripheral Clock Disable Register
0” and Section 32.20.6 “PMC Peripheral Clock Status Register 0”: added bits PIDx at index[15:9] (were ‘reserved’).
Section 32.20.8 “PMC Clock Generator Main Oscillator Register”: updated MOSCRCF bit description.
Section 32.20.9 “PMC Clock Generator Main Clock Frequency Register”: updated CCSS bit description.
Section 32.20.14 “PMC Interrupt Enable Register”, Section 32.20.15 “PMC Interrupt Disable Register”, Section
32.20.16 “PMC Status Register” and Section 32.20.17 “PMC Interrupt Mask Register”: added bits PCKRDYx at
index[14:11] (were ‘reserved’).
Updated Section 32.15 “Main Crystal Oscillator Failure Detection”. Updated Figure 32-5 “Clock Failure Detection
Example”.
Section 32.16 “32.768 kHz Crystal Oscillator Frequency Monitor”: updated 1st paragraph. Added detail on effects
of modifying trimming values of Main RC oscillator.
Section 32.20.8 “PMC Clock Generator Main Oscillator Register”: updated description of MOSCRCF field for value
‘0’. Deleted note from CFDEN description.
Section 32.20.16 “PMC Status Register”: updated FOS description.
Section 37. “Image Sensor Interface (ISI)”
Updated “12-bit Grayscale Mode” .
Section 37.6.1 “ISI Configuration 1 Register”: added bit GRAYLE at index 5 and bit description.
Section 37.6.12 “ISI Interrupt Enable Register”, Section 37.6.13 “ISI Interrupt Disable Register”: changed access
from “Read/Write” to “Write-only”.
Section 37.6.14 “ISI Interrupt Mask Register”: changed access from “Read/Write” to “Read-only”.
Section 38. “USB High-Speed Interface (USBHS)”
Section 38.6.1 “General Control Register”: added bit UID at index 24 and bit description.
cont’d
01-June-16 Section 39. “Ethernet MAC (GMAC)”
Throughout: Number of queues increased to 6 (was 3).
Updated Section 39.5.3 “Interrupt Sources”: number of interrupt sources increased to 6 (was 3).
Table 39-1 “GMAC Connections in Different Modes”: added table Note on GTXCK.
Added Section 39.6.18 ”Energy-efficient Ethernet Support” and Section 39.6.20 ”LPI Operation in the GMAC”.
Section 39.7.1.2 “Receive Buffer List” and Section 39.7.1.3 “Transmit Buffer List”: added note on queue pointer
intilaization at end of sections .
Table 39-17, “Register Mapping”: added registers at
[...trimmed for sample render...]

----- datasheet p1991 -----
[[page 1991]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1991
Table 62-11. SAM E70/S70/V70/V71 Datasheet Rev. 44003D – Revision History (continued)
Date Comments
Added bit 27: RXLPISBC: Receive LPI indication Status Bit Change, and bit description and bit 29: TSUTIMCOMP:
TSU timer comparison interrupt, and bit description in
- Section 39.8.10 ”GMAC Interrupt Status Register”
- Section 39.8.11 ”GMAC Interrupt Enable Register”
- Section 39.8.12 ”GMAC Interrupt Disable Register”
- Section 39.8.13 ”GMAC Interrupt Mask Register”.
Section 39.8.13 ”GMAC Interrupt Mask Register”: added bit 26, SRI, and bit 28, WOL, and bit descriptions.
Added following sections:
Section 39.8.106 ”GMAC Received LPI Transitions”
Section 39.8.107 ”GMAC Received LPI Time”
Section 39.8.108 ”GMAC Transmit LPI Transitions”
Section 39.8.109 ”GMAC Transmit LPI Time”
Section 39.8.111 “GMAC Transmit Buffer Queue Base Address Register Priority Queue x” and Section 39.8.112
“GMAC Receive Buffer Queue Base Address Register Priority Queue x”: changed sentence on register
initialization.
Section 40. “High Speed Multimedia Card Interface (HSMCI)”
Section 40.14.2 “HSMCI Mode Register”: modified CLKDIV field description.
Section 41. “Serial Peripheral Interface (SPI)”
Modified transmission condition description in Section 41.7.3 “Master Mode Operations”.
Removed TXFCLR, RXFCLR, FIFOEN and FIFODIS bits in Section 41.8.1 “SPI Control Register”.
cont’d
01-June-16 Section 42. “Quad SPI Interface (QSPI)”
Section 42.2 “Embedded Characteristics”: added bullet on Single Data Rate and Double Data Rate modes.
Figure 42-2 “QSPI Transfer Format (QSPI_SCR.CPHA = 0, 8 bits per transfer)” and Figure 42-3 “QSPI Transfer
Format (QSPI_SCR.CPHA = 1, 8 bits per transfer)””: modified NSS to QCS.
Section 42.7.2 “QSPI Mode Register”: updated CSMODE description.
Section 42.7.5 “QSPI Status Register”: updated descriptions of bits CSR and INSTRE.
Section 43. “Two-wire Interface (TWIHS)”
Updated Figure 43-1 “Block Diagram”.
Section 43.6.3.9 “SMBus Mode”: deleted bullet on SMBALERT.
Section 43.6.5.6 “SMBus Mode”: deleted bullet on SMBALERT.
Section 43.7.5 “TWIHS Clock Waveform Generator Register”: Bit 20 now ‘reserved’ (was CKSRC: Transfer Rate
Clock Source). HOLD field extended to 6 bits.
Section 44. “Synchronous Serial Controller (SSC)”
in Figure 44-19 “Interrupt Block Diagram”: renamed RXSYNC to RXSYN; renamed TXSYNC to TXSYN.
Section 45. “Inter-IC Sound Controller (I2SC)”
Throughout:
In text, tables and figures, pin names changed to:
- I2SC_MCK
- I2SC_CK
- I2SC_WS
- I2SC_DI
- I2SC_DO
Updated Figure 45-1 “I2SC Block Diagram”.
Section 45.6.1 “Initialization”: modified register name from CCFG_I2SCLKSEL to CCFG_PCCR.
Section 45.6.5 “Serial Clock and Word Select Generation”: updated paragraph on I2SC input clock selection in
Master mode.
Updated Figure 45-3 “I2SC Clock Generation”.
Section 45.8.2 “I2SC Mode Register”: updated MODE bit description for value ‘1’. Updated IMCKDIV and
IMCKMODE field descriptions.

----- datasheet p1992 -----
[[page 1992]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1992
Table 62-11. SAM E70/S70/V70/V71 Datasheet Rev. 44003D – Revision History (continued)
Date Comments
Section 46. “Universal Synchronous Asynchronous Receiver Transceiver (USART)”
Section 46.2 “Embedded Characteristics”: added bullet “Optimal for Node-to-Node Communication (no
embedded digital line filter)” to LON Mode features.
Section 46.6.3.11 “Receiver Timeout”: deleted redundant paragraphs on STTTO and RETTO.
Section 46.6.4 “ISO7816 Mode”: corrected USART_MODE value for prototcol T = 1.
Section 46.6.10 “LON Mode”: added information on node-to-node communication.
Section 46.7.3 “USART Mode Register”: updated USART_MODE description to include LIN mode support.
cont’d
01-June-16 Section 49. “Controller Area Network (MCAN)”
Throughout: Renamed Fast Bit TIming and Prescaler Register to Data Bit TIming and Prescaler Register
(MCAN_DBTP). Renamed field FBRP to DBRP and updated description. Updated descriptions of DSJW, DTSEG2
and DTSEG1.
Added Section 49.4.5 “Timestamping”.
Changed ‘Baud’ to ‘Bit’ in:
- Section 49.5.3 “Timeout Counter”: in ‘Note’.
- Section 49.6.4 “MCAN Data Bit Timing and Prescaler Register”: DBRP field description.
- Section 49.6.8 “MCAN Nominal Bit Timing and Prescaler Register” NBRP field description.
Updated Section 49.5.1.3 “CAN FD Operation”.
Renamed section Transceiver Delay Compensation to Transmitter Delay Compensation (Section 49.5.1.4).
Changed NTSEG1 to TSEG1. Updated content.
Section 49.5.1.5 “Restricted Operation Mode”: added ‘Note’.
Updated Figure 49-5 “Standard Message ID Filter Path” and Figure 49-6 “Extended Message ID Filter Path”.
Section 49.6.7 “MCAN CC Control Register”: added bit NISO. Updated descriptions of FDOE, BRSE, PXHD and
EFBI.
Section 49.6.9 “MCAN Timestamp Counter Configuration Register”: updated TSS description.
Section 49.6.10 “MCAN Timestamp Counter Value Register”: updated TSC description.
Section 49.6.20 “MCAN Global Filter Configuration”: added some details on register description. Updated ANFE
and ANFS field descriptions.
Section 49.6.21 “MCAN Standard ID Filter Configuration” and Section 49.6.22 “MCAN Extended ID Filter
Configuration”: added some details on register description.
Section 49.6.24 “MCAN High Priority Message Status”: updated MSI description for value ‘1’.
Section 50. “Timer Counter (TC)”
Throughout: Replaced TIOA, TIOB, TCLK with TIOAx, TIOBx, TCLKx.
Reformatted and renamed Table 50-2 “Channel Signal Description”.
Table 50.6.3 “Clock Selection”: updated notes (1) and (2).
Updated Section 50.6.16.4 “Position and Rotation Measurement”.
Added Section 50.6.17 “Detecting a Missing Index Pulse”.
cont’d
01-June-16 Section 52. “Analog Front-End Controller (AFEC)”
Section 52.2 “Embedded Characteristics”: deleted bullet on conversion rate (redundant with Electrical
Characteristics)
Section 52.6.1 “Analog Front-End Conversion”: updated and changed clock frequency range. Updated formula to
calculate AFE conversion time.
Section 52.6.3 “Conversion Resolution”: added Note.
Section 52.6.6 “Conversion Triggers”: added detail on effects of delay variation.
Section 52.6.11 “Input Gain and Offset”: updated information on AOFF field.
Section 52.6.12 “AFE Timings”: updated Warning and deleted paragraph on settling time.
Section 52.6.15 “Automatic Error Correction”:
- modified the description of Gs and value (now 15, was 11).
- modified the formul
[...trimmed for sample render...]

----- datasheet p1993 -----
[[page 1993]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1993
Table 62-11. SAM E70/S70/V70/V71 Datasheet Rev. 44003D – Revision History (continued)
Date Comments
- deleted definitions of unused terms ‘ConvValue’ and ‘Resolution’
- added Figure 7-14 “AFE Digital Signal Processing”.
Section 52.7.2 “AFEC Mode Register”: updated descriptions of fieldsTRACKTIM and TRANSFER.
Section 52.7.18 “AFEC Channel Selection Register”: updated CSEL bit description.
Section 52.7.20 “AFEC Channel Offset Compensation Register”: added note on configuration of AOFF.
Section 58. “Electrical Characteristics”
Added Table 58-2 “Recommended Thermal Operating Conditions”.
Updated Table 58-3 “DC Characteristics”.
Updated Table 58-31 “AFE Timing Characteristics”. Modified AFEC_ACR.IBCTL value in Note (1) of Table 58-31
“AFE Timing Characteristics” and in Section 58.8.1.2 “ADC Bias Current”.
Table 58-38 “Number of Tau:n”: deleted bullets on calculated tracking time.
Updated Table 58-41 “Temperature Sensor Characteristics”.
Table 58-52 “I/O Characteristics”: updated VDDIO for FreqMax1.
Section 58.13.1.5 “QSPI Characteristics”: updated comments in “Master Read Mode”
Corrected CKx typo in Figure 58-36 “SSC Transmitter, TK and TF in Input”.
Section 59. “Mechanical Characteristics”
All sections: Modified JEDEC classification to J-STD-609 from JESD97.
Section 60. “Schematic Checklist”
Added note following Figure 60-4 “Schematic Example with a 16 Mb/16-bit SDRAM (1)”.
cont’d
01-June-16 Section 62. “Ordering Information”
Updated Table 62-1 “Ordering Codes for SAM V71 Devices”.
Section 63. “Errata”
Added
- Section 63.1.1 “AFE Controller (AFEC)”: “AFE max sampling frequency is 1.74 Msps” and “Changing
AFEC_COCR.AOFF during conversions is not safe” .
- Section 63.1.5 “Boundary Scan Mode”: “Boundary Scan Mode”
- Section 63.1.8 “Ethernet MAC (GMAC)”: “Error in number of queues”
- Section 63.1.10 “Master CAN-FD Controller (MCAN)”: “Timestamping issue with external clock”
- Section 63.1.11 “Parallel Input/Output (PIO)”: “PIO line configuration for AFEC and DACC analog inputs”
- Section 63.1.12 “Power Management Controller (PMC)”: “PMC_OCR does not report the Main RC oscillator
manufacturing calibration value”
- Section 63.1.14 “SDRAM Controller (SDRAMC)”: “Limitation to scrambling/unscrambling use”
Added Section 63.2 “Revision B Parts”.
End
Table 62-12. SAM E70/S70/V70/V71 Datasheet Rev. 44003C – Revision History
Date Changes
08-Feb-16 Added TFBGA144 package to features, configuration summary, package and pinout, mechanical drawings,
ordering information and AMR.
Deleted LFBGA144 package from features, configuration summary, package and pinout, mechanical drawings,
ordering information and AMR.
Deleted TFBGA64 package from features, configuration summary, package and pinout, mechanical drawings,
ordering information and AMR.
Deleted QFN64 package from features, configuration summary, package and pinout, mechanical drawings,
ordering information and AMR.

----- datasheet p1994 -----
[[page 1994]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1994
Table 62-12. SAM E70/S70/V70/V71 Datasheet Rev. 44003C – Revision History (continued)
Date Changes
Added “Introduction”.
“Features”: Updated sections: Memories, Low-Power Features, QSPI, e.MMC and DACC. Added I2SC. Changed
ADC to AFE. Corrected number of I/O lines. Change voltage.
Table 2-1 “Configuration Summary”: updated table. Added I2SC.
Table 4-1 “Signal Description List“: added signals GNDPLL, GNDPLLUSB, GNDANA, GNDUTMI. Added I2SC.
Removed redundant content from column “Comments”.
Section 6. “Package and Pinout”: added information on reset state in pinout tables.
Table 6-1 “144-lead Package Pinout”: updated table. Changed I/O type for all SDA10 to GPIO_AD. Added I2SC pins.
Table 6-2 “100-lead Package Pinout”: updated table. Changed I/O type for all SDCK to GPIO_CLK. Added I2SC pins.
Section 7. “Power Considerations”
Updated Table 7-1 “Power Supplies”.
Section 7.2 ”Power Constraints”: removed bullet on USB.
Section 7.2.1 ”Power-up”: added constraint regarding overcurrent.
Section 7.2.2 ”Power-down”: added constraint regarding overcurrent.
Updated Table 7-2 “Low-power Mode Configuration Summary”.
Section 8. “Input/Output Lines”
Removed redundant Section 6.3. TST Pin (already in Section 16. “Debug and Test Features”).
Updated Section 8.4 “ERASE Pin”.
Section 10. ”Product Mapping”
Updated Figure 9-4, “SAM V71 Product Mapping” with I2SC.
Section 11. “Memories”
Updated Section 11.1.2 “Tightly Coupled Memory (TCM) Interface” and Section 11.1.4 “Backup SRAM”.
Updated Section 11.1.5.6 “Unique Identifier”.
Section 12. “Event System”
Updated Table 12-1 “Real-time Event Mapping List” with I2SC.
Section 13. “System Controller”
Section 13.1 “System Controller and Peripherals Mapping”: removed sentence on bit band.
Section 14. “Peripherals”
Updated Table 14-1 “Peripheral Identifiers”.
Section 15. “ARM Cortex-M7 Processor”
Section 15-3 “ARM Cortex-M7 Configuration”: changed number of IRQ priority levels.
08-Feb-16 Section 16. “Debug and Test Features”
Removed redundant Section 15.7.2. NRST Pin and Section 15.7.3. ERASE Pin (already in Section 8. “Input/Output
Lines”).
Removed references to Embedded Trace Buffer (ETB).
Section 16.7.8 ”IEEE1149.1 JTAG Boundary Scan”: updated condtions to enable boundary scan.
Section 18. “Fast Flash Programming Interface (FFPI)”
Table 18-1 “Signal Description List“: updated XIN information. Deleted comment for XIN.
Section 18.3 “Parallel Fast Flash Programming”, Figure 18-1, “16-bit Parallel Programming Interface”: changed
input source for XIN.
Section 18.3.3 “Entering Parallel Programming Mode”: deleted note on device clocking. Reworded steps 2 and 3.
Section 19. “Bus Matrix (MATRIX)”
Table 19-4 “Register Mapping”: corrected reset values for MATRIX_PRASx and MATRIX_PRBSx registers.
In Section 19.4.8 “SMC NAND Flash Chip Select Configuration Register”:
- added warning to bit description SMC_NFCS1.
- changed SDRAMEN bit description and added warning.

----- datasheet p1995 -----
[[page 1995]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1995
Table 62-12. SAM E70/S70/V70/V71 Datasheet Rev. 44003C – Revision History (continued)
Date Changes
Section 22. “Enhanced Embedded Flash Controller (EEFC)”
Updated Section 22.2 “Embedded Characteristics”.
Added Figure 22-1, “Flash Memory Areas”.
Section 22.4.3.6 “Calibration Bit”: updated oscillators that are calibrated in production.
Section 22.4.3.7 “Security Bit Protection”: added detail on ETM.
Section 23. “Supply Controller (SUPC)”
Figure 23-2, “Separate Backup Supply Powering Scheme”: updated figure and corrected min voltage in note on
ADC/DAC/ACC.
Section 24. “Watchdog Timer (WDT)”
Section 24.1 “Description”: Replaced “Idle mode” with “Sleep mode (Idle mode)”.
Section 24.4 “Functional Description”: replaced “Idle mode” with “Sleep mode”
Section 24.4 “Functional Description”, Section 24.5.2 “Watchdog Timer Mode Register”: modified information on
WDDIS bit setting to read “When setting the WDDIS bit, and while it is set, the fields WDV and WDD must not be
modified.”
Section 24.5.1 “Watchdog Timer Control Register”: added note on modification of WDT_CR values..
Section 24.5.2 “Watchdog Timer Mode Register”: added Note (2) on modification of WDT_MR values.
Section 25. “Reinforced Safety Watchdog Timer (RSWDT)”
Section 25.5.2 “Reinforced Safety Watchdog Timer Mode Register”: bit 14 now reserved.
Section 26. “Reset Controller (RSTC)”
Section 26.4.3.1 “General Reset”: removed reference to NRSTB.
Table 26.5 “Reset Controller (RSTC) User Interface”: updated reset value for RSTC_MR.
Section 27. “Real-time Clock (RTC)”
Updated Section 27.5.7 “RTC Accurate Clock Calibration”.
Figure 27-4, “Calibration Circuitry Waveforms”: corrected two instances of “3,906 ms” to “3.906 ms”.
Table 27-2 “Register Mapping”: corrected reset for RTC_CALR. Added offset 0xCC as reserved. Added RTC_WPMR
at offset 0xE4
Section 27.6.1 “RTC Control Register”: updated descriptions of value ‘0’ for bits UPDTIM and UPDCAL.
Added Section 27.6.13 “RTC Write Protection Mode Register”.
Added write protection for Section 27.6.1 “RTC Control Register”, Section 27.6.2 “RTC Mode Register”, Section
27.6.5 “RTC Time Alarm Register” and Section 27.6.6 “RTC Calendar Alarm Register”.
Section 30. “General Purpose Backup Registers (GPBR)”
Corrected total size of backup registers.
08-Feb-16 Section 31. “Clock Generator”
Section 31.2 “Embedded Characteristics”: updated bullet on embedded RC oscillator.
Figure 31-3, “Main Clock Block Diagram”: renamed “3-20 MHz Crystal or Ceramic Resonator Oscillator” to “Main
Crystal or Ceramic Resonator Oscillator”. Renamed “3-20 MHz Oscillator Counter” to “Main Oscillator Counter”.
Section 31.5.1 “Embedded 4/8/12 MHz RC Oscillator”: changed last paragraph beginning “The user can adjust the
value...”.
Section 31.5.4 ”Main Clock Source Selection”: added that the RC oscillator must be selected for Wait mode.
Updated Section 31.5.6 “Main Clock Frequency Counter”.
Updated Section 31.5.7 “Switching Main Clock between the RC Oscillator and Crystal Oscillator”.
Updated Section 31.6.1 “Divider and Phase Lock Loop Programming” with paragraph on correct programming of
the multiplication factor of the PLL.
Section 31.7 ”UTMI Phase Lock Loop Programming”: deleted sentence on crystal requirements for USB.

----- datasheet p1996 -----
[[page 1996]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1996
Table 62-12. SAM E70/S70/V70/V71 Datasheet Rev. 44003C – Revision History (continued)
Date Changes
Section 32. “Power Management Controller (PMC)”
Section 32.1 ”Description”: corrected list of oscillators that can be trimmed by software.
Section 32.2 ”Embedded Characteristics”: updated bullet on Peripheral Clocks. Added bullet on generic clock.
Updated figure Figure 32-1, “General Clock Block Diagram”: replaced “SysTick” with “External SysTick Clock”.
Added GCLKx in PMC_PCR block.
Updated Section 32.8 ”Peripheral Clock Controller”.
Updated Section 32.12 “Core and Bus Independent Clocks for Peripherals”.
Added Step 5 and WARNING in Section 32.13 “Fast Startup”.
Updated Section 32.15 “Main Clock Failure Detection”.
Section 32.17 “Programming Sequence”: in Step 7., modified sub-steps (c) and (e).
Section 32.19 “Register Write Protection”: added PMC Clock Generator Main Clock Frequency Register to list of
write-protected registers.
Table 32-4 “Register Mapping”: modified Reset for PMC_OCR; replaced by note. Added PMC_PMMR at offset
0x0130.
Section 32.20.3 ”PMC System Clock Status Register”: added HCLKS at bit 0.
Section 32.20.9 “PMC Clock Generator Main Clock Frequency Register”: updated MAINF bit description.
Section 32.20.17 “PMC Interrupt Mask Register”: added missing bits PCKRDY3–PCKRDY6 (bits 11 to 14).
Section 32.20.26 ”PMC Peripheral Control Register”: added GCLKEN, GCLKDIV, DIV and GCLKCSS bits/fields and
descriptions. Corrected maximum PID number to 127. Added missing bits PCKRDY3–PCKRDY6 (bits 11 to 14).:
updated PID field description. Deleted DIV field from register table; bits 16 and 17 now reserved. Deleted DIV
description.
Added Section 32.20.35 “PLL Maximum Multiplier Value Register”.
Section 33. “Parallel Input/Output Controller (PIO)”
Deleted section “Keypad Controller” and all related registers.
Section 34. “External Bus Interface (EBI)”
Added NAND Flash support on NCS0/1/2 (was NCS3 only).
Figure 34-1, “Organization of the External Bus Interface”: Removed DQS from block diagram.
Section 34.5.3.4 “NAND Flash Support”: changed NCS3 address space.
Section 29. “SDRAM Controller (SDRAMC)”
Updated Step 1. and Step 4. to Step 9. in Section 29.5.1 “SDRAM Device Initialization”.
Section 29.6.5.1 “Self-refresh Mode”: added Note.
Section 29.7.3 “SDRAMC Configuration Register”: corrected CAS field configuration values.
08-Feb-16 Section 35. “Static Memory Controller (SMC)”
Section 35.7.3 “NAND Flash Support”: removed reference to NCS3.
Updated Figure 35-5, “NAND Flash Signal Multiplexing on SMC Pins” and added Note 1 below the figure.
Section 35.10 “Scrambling/Unscrambling Function”: added details on access for SMC_KEY1 and SMC_KEY2
registers.
In Table 35-10 “Register Mapping” and register table sections:
SMC OCMS Mode Register now ”“SMC Off-Chip Memory Scrambling Register”.
SMC OCMS Key1 Register now ”“SMC Off-Chip Memory Scrambling Key1 Register”.
SMC OCMS Key2 Register now “SMC Off-Chip Memory Scrambling Key2 Register”.
Section 35.16.5 “SMC Off-Chip Memory Scrambling Register”: corrected bits 8 to 11 to ‘CSxSE’ (were reserved).
Section 35.16.6 “SMC Off-Chip Memory Scrambling Key1 Register” and Section 35.16.7 “SMC Off-Chip Memory
Scrambling Key2 Register”: added Note (1) to clarify Write-once access.

----- datasheet p1997 -----
[[page 1997]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1997
Table 62-12. SAM E70/S70/V70/V71 Datasheet Rev. 44003C – Revision History (continued)
Date Changes
Section 36. “DMA Controller (XDMAC)”
Updated TC peripheral names and added I2SC in Table 36-1 “Peripheral Hardware Requests”.
Section 36.2 “Embedded Characteristics”: added FIFO size.
Updated Figure 36-1, “DMA Controller (XDMAC) Block Diagram”.
Section 36.5.4.1 “Single Block With Single Microblock Transfer”: in Step 6, deleted sub-step to activate a secure
channel.
Table 36-3 “Register Mapping“: corrected access of XDMAC_GTYPE, XDMAC_GWAC, XDMAC_CIM.
Section 36.9.6 “XDMAC Global Interrupt Mask Register”: corrected access to Read-only.
Section 36.9.28 “XDMAC Channel x [x = 0..23] Configuration Register”: bit 5 now reserved (was PROT). Deleted
PROT bit description. Updated PERIF field description. Modified INITD bit description.
Section 38. “USB High-Speed Interface (USBHS)”
Table 38-1 “Description of USB Pipes/Endpoints”: corrected value in ‘High Bandwidth’ column for Pipe/Endpoint 1.
Added Section 38.4.1 “I/O Lines”.
Updated Figure 38-2, “General States”.
Updated Section 38.5.3.3 “Device Detection” and added Note on VBUS supply.
Section 38.6.1 “General Control Register”: added bit 8, VBUSHWC.
Section 38.6.4 “General Status Set Register”: added bit 9, VBUSRQS.
Section 38.6.12 “Device Endpoint Register”: bit 9 changed from ‘reserved’ to EPEN9. Bit 25 changed from
‘reserved’ to EPRST9.
Bits 10 and 11 now reserved in registers:
- Section 38.6.6 “Device Global Interrupt Status Register”
- Section 38.6.9 “Device Global Interrupt Mask Register”
- Section 38.6.10 “Device Global Interrupt Disable Register”
- Section 38.6.11 “Device Global Interrupt Enable Register”
- Section 38.6.32 “Host Global Interrupt Status Register”
- Section 38.6.35 “Host Global Interrupt Mask Register”
- Section 38.6.36 “Host Global Interrupt Disable Register”
- Section 38.6.37 “Host Global Interrupt Enable Register”
08-Feb-16 Section 39. “Ethernet MAC (GMAC)”
Updated Section 39.1 “Description”.
Section 39.5.2 “Power Management”: deleted reference to PMC_PCER.
Section 39.5.3 “Interrupt Sources”: deleted reference to ‘Advanced Interrupt Controller’. Replaced by ‘interrupt
controller’. Added information on interrupt sources and priority queues.
Section 39.6.14 “IEEE 1588 Support”: Removed reference to ‘output pins’ in 2nd paragraph. Deleted reference to
GMAC_TSSx.
Section 39.6.15 “Time Stamp Unit” added information on GTSUCOMP signal in last paragraph.
Updated register index range for:
- Section 39.8.106 “GMAC Interrupt Status Register Priority Queue x”
- Section 39.8.107 “GMAC Transmit Buffer Queue Base Address Register Priority Queue x”
- Section 39.8.108 “GMAC Receive Buffer Queue Base Address Register Priority Queue x”
- Section 39.8.109 “GMAC Receive Buffer Size Register Priority Queue x”
- Section 39.8.115 “GMAC Interrupt Enable Register Priority Queue x”
- Section 39.8.116 “GMAC Interrupt Disable Register Priority Queue x”
- Section 39.8.117 “GMAC Interrupt Mask Register Priority Queue x”
Section 39.8.117 “GMAC Interrupt Mask Register Priority Queue x”: inverted bit value definitions (‘0’ means
enabled, ‘1’ means disabled.
Section 41. “Serial Peripheral Interface (SPI)”
Section 41.8.1 “SPI Control Register”: added bits FIFODIS, FIFOEN, RXFCLR, TXFCLR and REQCLR.

----- datasheet p1998 -----
[[page 1998]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1998
Table 62-12. SAM E70/S70/V70/V71 Datasheet Rev. 44003C – Revision History (continued)
Date Changes
Section 42. “Quad SPI Interface (QSPI)”
Section 42.7.2 “QSPI Mode Register”: updated equations and NBBITS description.
Section 42.7.5 “QSPI Status Register”: updated RDRF, TDRE, TXEMPTY, and OVRES field descriptions.
Section 42.7.9 “QSPI Serial Clock Register”: updated equations.
Section 42.7.12 “QSPI Instruction Frame Register”: updated INSTEN bit description.
Section 43. “Two-wire Interface (TWIHS)”
Section 43.6.3.4 “Master Transmitter Mode” and “Read Sequence”: added sentence on clearing TXRDY flag.
Section 43.6.5.7 “High-Speed Slave Mode”: updated 11-MHz limit information.
Updated Section 43.6.7 “Register Write Protection”.
Updated Section 43.7.1 “TWIHS Control Register”: added bit FIFODIS, FIFOEN, LOCKCLR and THRCLR.
Added Section 45. “Inter-IC Sound Controller (I2SC)”.
08-Feb-16 Section 46. “Universal Synchronous Asynchronous Receiver Transceiver (USART)”
Added descriptions of Modem mode and ISO7816 mode throughout.
Updated Section 46.1 “Description” and Section 46.2 “Embedded Characteristics”.
Table 46-1 “I/O Line Description“ updated and added lines RI, DSR, DCD, and DTR.
Section 46.6.1 “Baud Rate Generator”: corrected value in “The frequency of the signal provided on SCK must be at
least...”
Updated Figure 46-2, “Baud Rate Generator”.
“Baud Rate Calculation Example”, corrected formula.
Section 46.6.1.2 “Fractional Baud Rate in Asynchronous Mode” and Section 46.7.23 “USART Baud Rate Generator
Register”: added warning “When the value of field FP is greater than 0...”
Updated Figure 46-3, “Fractional Baud Rate Generator”.
Section 46.6.1.3 “Baud Rate in Synchronous Mode or SPI Mode”: corrected formula. Corrected external clock
frequency. Corrected SCK maximum frequency.
Added Section 46.6.4 ”ISO7816 Mode”.
Inserted new Figure 46-27, “RTS Line Software Control when USART_MR.USART_MODE = 2”.
Section 46.6.3.4 “Manchester Decoder”: corrected “MANE flag” with “MANERR” flag.
Added Section 46.6.7 “Modem Mode”.
Section 46.6.8.5 “Character Transmission”: added content to 1st paragraph. Corrected occurrences of RTSEN to
RCS, RTSDIS to FCS.
Section 46.6.9.8 “Slave Node Synchronization”: updated bullet on oversampling.
Updated Figure 46-42, “Slave Node Synchronization”.
Section 46.7.1 “USART Control Register”: added bits/fields RSTIT, RSTNACK, DTREN and DTRDIS. Updated RTSDIS
bit description.
Section 46.7.3 “USART Mode Register”: added bits/fields MAX_ITERATION, INVDATA, DSNACK, INACK, MSBF.
Updated USART_MODE field description table.
Section 46.7.5 “USART Interrupt Enable Register”, Section 46.7.9 “USART Interrupt Disable Register”, Section
46.7.13 “USART Interrupt Mask Register”: added bits ITER, NACK, RIIC, DSRIC, and DCDIC.
Section 46.7.17 “USART Channel Status Register”: added bits ITER, NACK, RIIC, DSRIC, DCDIC, DSR, and DCD.
Section 46.7.23 “USART Baud Rate Generator Register”: updated CD field description.
Added Section 46.7.27 “USART FI DI RATIO Register” and Section 46.7.29 “USART Number of Errors Register”.

----- datasheet p1999 -----
[[page 1999]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1999
Table 62-12. SAM E70/S70/V70/V71 Datasheet Rev. 44003C – Revision History (continued)
Date Changes
Section 49. “Controller Area Network (MCAN)”
Replaced ‘HCLK’ and ‘m_can_hclk’ by ‘peripheral clock’. Replaced ’can_clk’ by ‘CAN core clock’. Replaced ‘tcan_clk’
by ‘tcore clock’.
Section 49.4.2 “Power Management”: added recommendations on clock frequencies.
Section 49.5.7 “Message RAM”: deleted sentence on storage constraints.
Section 49.5.7.5 “Standard Message ID Filter Element”: updated description of SFID2[5:0].
Section 49.5.7.6 “Extended Message ID Filter Element”: updated description of EFID2[5:0].
Added Section 49.6.1 “MCAN Core Release Register” and Section 49.6.2 “MCAN Endian Register” and updated
Table 49-13 “Register Mapping“.
Section 49.6.4 “MCAN Fast Bit Timing and Prescaler Register”: updated FSJW, FTSEG2 and FSTEG1 field
description: tcore clock now tq
Section 49.6.8 “MCAN Bit Timing and Prescaler Register”: updated SJW, TSEG2, TSEG1 and BRP field descriptions:
tcore clock now tq
Section 50. “Timer Counter (TC)”
Added important note in Section 50.7.6 “TC Counter Value Register”, Section 50.7.7 “TC Register A”, Section 50.7.8
“TC Register B” and Section 50.7.9 “TC Register C”.
Section 50.7.14 “TC Extended Mode Register”: updated TRIGSRCB bit description.
08-Feb-16 Section 51. “Pulse Width Modulation Controller (PWM)”
Number of fault inputs corrected to 8.
Size of dead-time counter/generator corrected to 12 bits.
Number of event lines corrected to 2.
Number of comparison units corrected to 8.
Updated Figure 51-1, “Pulse Width Modulation Controller Block Diagram”.
Updated Section 51.6.2.2 “Comparator”.
Updated Figure 51-33, “Leading-Edge Blanking”.
Section 51.6.6.1 “Initialization”: modified “Enable of the interrupts...” list item.
Added Section 51.6.6.4 “Changing the Update Period of Synchronous Channels”, Section 51.6.6.5 “Changing the
Comparison Value and the Comparison Configuration” and Section 51.6.6.6 “Interrupt Sources”.
Added reference to Section 51.5.4 “Fault Inputs” in register descriptions.
Corrected PWM period formulas in Section 51.7.43 “PWM Channel Period Register”and Section 51.7.44 “PWM
Channel Period Update Register”.
Section 51.7.49 “PWM External Trigger Register” and Section 51.7.50 “PWM Leading-Edge Blanking Register”:
corrected register index to 2.
Section 51.7.50 “PWM Leading-Edge Blanking Register”: updated LEBDELAY bit description.
Section 52. “Analog Front-End Controller (AFEC)”
Updated Section 52.6 “Functional Description”.
Section 52.6.11 “Input Gain and Offset” changed AOFF configuration value. Corrected formula for offset values.
Updated Section 52.6.12 “AFE Timings”.
Section 52.6.18 “Register Write Protection”: added “AFEC Channel Differential Register” to the list of write-
protected registers.
Section 52.7.5 “AFEC Channel Sequence 2 Register”: corrected number of channels to 12.
Section 52.7.13 “AFEC Interrupt Status Register”: defined EOCAL bit as ‘cleared on read’.
Added sentence on write protection below the register table for:
Section 52.7.20 “AFEC Channel Offset Compensation Register”
Section 52.7.21 “AFEC Temperature Sensor Mode Register”
Section 52.7.25 “AFEC Correction Select Register”
Section 52.7.26 “AFEC Correction Values Register”
Section 52.7.27 “AFEC Channel Error Correction Register”
Section 52.7.20 “AFEC Channel Offset Compensation Regis
[...trimmed for sample render...]

----- datasheet p2000 -----
[[page 2000]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 2000
Table 62-12. SAM E70/S70/V70/V71 Datasheet Rev. 44003C – Revision History (continued)
Date Changes
External Trigger mode changed to Trigger mode throughout.
Removed references to ‘pipelined architecture’ and ‘pipeline’ throughout.
Added information on Bypass mode in:
- Section 53.1 “Description”
- Section 53.6.4.4 “Bypass Mode”
Updated Figure 53-1, “Block Diagram”.
Updated Section 53.6.1 “Digital-to-Analog Conversion”. Added sentence on DACRDY. Changed ‘maximum
conversion rate’ to ‘minimum conversion period’.
Added Figure 53-2, “Conversion Sequence in Trigger Mode”and Figure 53-3, “Conversion Sequence in Free-
running Mode”.
Section 53.6.4.1 “Trigger Mode”: removed fragment ‘(either DATRG pin or timer counter events)’.
Section 53.6.4.2 “Free-Running Mode”: added sentence on FIFO.
Updated Figure 53-3, “Conversion Sequence in Free-running Mode”.
Updated Section 53.6.4.3 “Max Speed Mode” and added Figure 53-4, “Conversion Sequence in Max Speed Mode”.
Updated Section 53.6.4.4 “Bypass Mode”.
Deleted section “DACC Timings”.
Table 53-4 “Register Mapping”: modified reset value for DACC_MR.
Section 53.7.2 “DACC Mode Register”: added bit ZERO (bit 5) and bit description.
Section 53.7.3 “DACC Trigger Register”: bit description changed for TRGSEL bit.
Removed bits ENDTX0, ENDTX1, TXBUFE0 and TXBUFE1 from Section 53.7.8 “DACC Interrupt Enable Register”,
Section 53.7.9 “DACC Interrupt Disable Register”, Section 53.7.10 “DACC Interrupt Mask Register” and Section
53.7.11 “DACC Interrupt Status Register”.
Section 55. “Integrity Check Monitor (ICM)”
Section 55.5.2.2 “ICM Region Configuration Structure Member”: removed MRPROT field.
Section 55.6.1 “ICM Configuration Register”: removed fields HAPROT and DAPROT; updated description
DUALBUFF field
Updated Section 58. “Electrical Characteristics”.
Updated Section 59. “Mechanical Characteristics”.
Added Section 60. “Schematic Checklist”.
Added Section 63. “Errata”.
Table 62-13. SAM E70/S70/V70/V71 Datasheet Rev. 44003B – Revision History
Date Changes
24-Feb-15 “Description”: updated details on PWM, 16-bit timers, RTC, RTT and Backup mode. Added note to QFN64 package
on availability.
“Features”: updated details on PWM. Added note to QFN64 package on availability.
Section 1. “Configuration Summary”
Table 1-1 “Configuration Summary”: Modifications made to Timer Counter Channels I/O, USART/UART, QSPI, SPI,
USART SPI.
Section 2. “Block Diagram”: added AHBP block. Added Backup RAM block. Removed TRACECTL. Changed block
name to Serial Wire Debug/JTAG Boundary Scan (was JTAG and Serial Wire). Modified signal names to VREFP and
VREFN (were ADVREFP and ADVREFN).
Section 3. “Signal Description”
Table 3-1 “Signal Description List“: corrected upper index for Two-wire Interface - TWIHS. Modified signal names
to VREFP and VREFN (were ADVREFP and ADVREFN). In section FFPI, corrected upper index of signal PGMEN to ‘1’
and removed signal PGMCK.

----- datasheet p2001 -----
[[page 2001]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 2001
Table 62-13. SAM E70/S70/V70/V71 Datasheet Rev. 44003B – Revision History (continued)
Date Changes
Section 5. “Package and Pinout”
In all pinout tables, modified signal names to VREFP and VREFN (were ADVREFP and ADVREFN).
Replaced tables “Pinout for 144-pin LQFP Package” and “Pinout for 144-pin LFBGA Package” with single Table 5-1
“144-lead Package Pinout“ and reworked the table. For Pin 110/PIOD: replaced TRACECTL with ’–’. Added notes to
all signals in column ‘Alternate’ for details on selecting extra functions and system functions.
Replaced tables “Pinout for 100-pin LQFP Package” and “Pinout for 100-ball TFBA Package”by single Table 5-2
“100-lead Package Pinout“ and reworked the table.
Reworked table “Pinout for 64-pin LQFP Package” and renamed it to Table 5-3 “64-lead Package Pinout“.
Section 6. “Power Considerations”
Section 6.2 “Power Constraints”: updated constraint for VDDCORE, VDDPLL and VDDUTMIC.
Section 6.2.1 “Power-up”: changed value of rising slope of VDDIO and VDDIN to 2.4V/ms.
Section 6.2.2 “Power-down”: added detail on VDDCORE falling slope.
Section 7. “Input/Output Lines”
Section 7.1 “General-Purpose I/O Lines”: changed ODT to RSERIAL in text and figure.
Section 7.2.2 “Embedded Trace Module (ETM) Pins”; removed TRACECTL
Section 7.5 “ERASE Pin”: added details on in-situ reprogrammability.
Section 10. “Memories”
Table 10-1 “TCM Configurations in Kbytes“: corrected column GPNVM Bit [8:7] by inverting values (0 first, 3 last).
Table 10-4 “General-purpose Non volatile Memory Bits“: GPNVM bit 1: inverted 0 and 1 values. GPNVM bit 7–8:
inverted all values for TCM configuration and added Note.
Section 10.1.1 “Internal SRAM”: updated section.
Section 10.1.2 “Tightly Coupled Memory (TCM) Interface”: added detail on enable/disable of ITCM/DTCM.
Section 10.1.4 “Backup SRAM”: updated SRAM address. Removed detail on read/write accesses.
Section 10.1.5 “Flash Memories”: added details on the attribute definitions for programming operations vs. fetch/
read operations.
Section 10.1.5.9 “Fast Flash Programming Interface”: removed ‘serial JTAG interface’.
Section 11. “Event System”
Table 11-1 “ Event Mapping List“: in row “Audio clock recovery from Ethernet’ changed the text in Description
column.
Section 13. “Peripherals”
Table 13-1 “Peripheral Identifiers“: modfied content of column ‘Description’ for clarity.
Section 13.2 “Peripheral Signal Multiplexing on I/O Lines”: corrected PIOC to PIOD for 100-pin version.
Moved Section 13.3 “Peripheral Mapping to DMA” to Section 35.3 “DMA Controller Peripheral Connections”.
24-Feb-15 Section 15. “Debug and Test Features”
Section 15.1 “Description”: removed references to JTAG Debug Port and JTAG-DP.
Updated Figure 15-1 “Debug and Test Block Diagram”: added Cortex-M7, ETM and PCK3 blocks and trace pins.
Renamed block ‘SWJ-DP’ to ‘SW-DP’.
Table 15-1 “Debug and Test Signal List”: removed TRACECTL.
Updated Figure 15-4 “Debug Architecture”. added ETM and Trace Port blocks. Removed TPIU.
Section 15.6.5 “Serial Wire Debug Port (SW-DP) Pins”: removed all references to JTAG Debug Port and JTAG-DP.
Section 15.6.6 “Embedded Trace Module (ETM) Pins”: removed TRACECTL from bullet points.
Updated Section 15.6.7 “Flash Patch Breakpoint (FPB)” .
Section 15.6.9.2 “Asynchronous Mode”: removed reference to JTAG Debug Port and JTAG debug mode.
Section 16. “SAM-BA Boot Progra
[...trimmed for sample render...]

----- datasheet p2002 -----
[[page 2002]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 2002
Table 62-13. SAM E70/S70/V70/V71 Datasheet Rev. 44003B – Revision History (continued)
Date Changes
Section 18. “Bus Matrix (MATRIX)”
Table 18-3 “Master to Slave Access”: changed Master 4/Slave 4 access from possible (“x”) to not possble (‘-”)
Table 18-4 “Register Mapping”: changed reset value for CCFG_SYSIO register.
Section 18.12.7 “System I/O and CAN1 Configuration Register”: corrected typo in CAN1DMABA bit name.
Section 18.11 “Register Write Protection”: replaced “The WPVS bit is automatically cleared after reading the
MATRIX_WPSR” with “The WPVS flag is reset by writing the MATRIX_WPMR with the appropriate access key
WPKEY”
Section 18.12.10 “Write Protection Status Register”: in WPVS bit description, replaced two instances of “since the
last read of the MATRIX_WPSR” with “since the last write of the MATRIX_WPMR”.
Section 21. “Enhanced Embedded Flash Controller (EEFC)”
Section 21.4.3.2 “Write Commands”: added information on DMA write accesses.
Section 30. “Power Management Controller (PMC)”
Section 30.9 “Asynchronous Partial Wake-up”: inserted new sub-section “Asynchronous Partial Wake-up in Wait
Mode (SleepWalking)” to better describe SleepWalking.
Section 30.10 “Free-Running Processor Clock”: removed reference to MCK.
Section 31. “Parallel Input/Output Controller (PIO)”
Section 31.2 “Embedded Characteristics”: added bullet on Programmable I/O Drive.
Added Section 31.5.12 “Programmable I/O Drive”.
Section 31.5.15.4 “Programming Sequence”: “With DMA”: in fifth step, replaced reference to BTCx with ‘DMA
status flag to indicate that the buffer transfer is complete’
Table 31-5 “Register Mapping”: added PIO_DRIVER register at offset 0x0118 and added Section 31.6.49 “PIO I/O
Drive Register”.
Section 35. “DMA Controller (XDMAC)”
Added Section 35.3 “DMA Controller Peripheral Connections”.
Section 37. “USB High-Speed Interface (USBHS)”
Table 37-1 “Description of USB Pipes/Endpoints“; corrected data in columns ‘DMA’ and ‘High Bandwidth’.
Modified signal names to HSDM/DM and HSDP/DP in Figure 37-1 “USBHS Block Diagram” and Table 37-2 “Signal
Description”. Updated descriptions.
Removed Section 37.3.1 “Application Block Diagram” and Figures 37-2, 37-3 and 37-4.
Removed Section 37.4.1 “I/O Lines”.
Modified Section 37.5.3.3 “Device Detection”.
Section 37.6.2 “General Status Register”, Section 37.6.3 “General Status Clear Register”, Section 37.6.4 “General
Status Set Register”: removed bit VBUSRQ and bit description. Bit 9 now reserved in these registers.
24-Feb-15 Section 38. “Ethernet MAC (GMAC)”
Section 38.8.13 “GMAC Interrupt Mask Register”: corrected general bit description (swapped definitions provided
for 0: and 1:)
Section 40. “Quad SPI Interface (QSPI)”
Section 40.5.4 “Direct Memory Access Controller (DMA)”: added Note on 32-bit aligned DMA write accesses.
Figure 40-9 “Instruction Transmission Flow Diagram”: modified text if TFRTYP = 0
Section 40.6.7 “Register Write Protection”: added Scrambling Mode Register and Scrambling Key Register to the
list of registers that can be write-protected.
Section 40.7.13 “QSPI Scrambling Mode Register” and Section 40.7.14 “QSPI Scrambling Key Register”: added “This
register can only be written if bit WPEN is cleared in the QSPI Write Protection Mode Register.”.
Section 42. “Two-wire Interface (TWIHS)”
Replaced all instances of ‘BTC’ with ‘DMA status flag’.
Secti
[...trimmed for sample render...]

----- datasheet p2003 -----
[[page 2003]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 2003
Table 62-13. SAM E70/S70/V70/V71 Datasheet Rev. 44003B – Revision History (continued)
Date Changes
Section 48. “Timer Counter (TC)”
Replaced occurrences of ‘quadrature decoder logic’with ‘quadrature decoder’ or ‘QDEC’ throughout the
document.
Section 48.7.14 “TC Extended Mode Register”: changed description for field TRIGSRCB for value 1.
Section 49. “Pulse Width Modulation Controller (PWM)”
Section 49.5.3 “Interrupt Sources”: removed the following sentence: “Note that it is not recommended to use the
PWM interrupt line in Edge-sensitive mode.”
“Method 3: Automatic write of duty-cycle values and automatic trigger of the update”: removed reference to
non-existant field BTC.
Modified Figure 49-28 “External PWM Reset Mode: Power Factor Correction Application”.
Removed RLIMIT and Zener diode from Figure 49-32 “Cycle-By-Cycle Duty Mode: LED String Control”.
Section 50. “Analog Front-End Controller (AFEC)”
In text and tables throughout this section, all occurrences of ADVREF have been modified to VREFP.
Figure 50-1, “Analog Front-End Controller Block Diagram”: added 2nd DAC. Removed ADVREF; added VREFP and
VREFN.
Table 50-1 “AFEC Signal Description”: removed row with VDDANA. Added row with VREFN.
Section 50.5 “Product Dependencies”: reorganized sub-sections. In Section 50.5.2 “Power Management”, added
sentence on Sleep mode. Modified Section 50.5.1 “I/O Lines”. Removed section 50.5.3 Analog Inputs.
Section 50.6.1 “Analog Front-End Conversion”: changed PRESCAL condition from ‘0’ to ‘1’ for frequency range
fperipheral clock/2.
Figure 50-7 “Analog Full Scale Ranges in Single-Ended/Differential Applications Versus Gain”: replaced all
occurrences of VADVREF with VVREFP; replaced min ‘0’ value with VVREFN=0.
Section 50.7.2 “AFEC Mode Register”: modified PRESCAL description.
24-Feb-15 Section 51. “Digital-to-Analog Converter (DACC)”
Section 51.1 “Description”: removed information on refresh feature.
Figure 51-1 “Block Diagram”: added VDDANA, VREFP and VREFN.
Table 51-1 “DACC Signal Description”: added VREFP and VREFN to table.
Section 51.2 “Embedded Characteristics”: removed bullet on refresh period.
Added Section 51.5.1 “I/O Lines”.
Section 51.6.3 “Analog Output Mode Selection”: corrected bit name for output modeselection to ‘DIFF’ from
‘ANA_MODE_SEL’ .
Section 51.6.4 “Conversion Modes”: added details on enabling conversion modes. Removed bullet “Interpolated
Mode”.
Removed section 51.6.5 “Refresh Mode”.
Updated Section 51.6.4.4 “Interpolation Mode”.
Section 51.7.2 “DACC Mode Register”: removed field REFRESH and description. Bits 15:8 now reserved.
Section 51.7.6 “DACC Channel Status Register”: modified DACRDYx bit descriptions.
Section 51.7.11 “DACC Interrupt Status Register”: ENDTXx, TXBUFEx descriptions: corrected register name to
‘DACC_CDRx’ from ‘DACC _TCR or DACC_TNCR’.
Section 52. “Analog Comparator Controller (ACC)”
In text and in tables throughout this section, changed all occurrences of ADVREF to VREFP.
Section 52.2 “Embedded Characteristics”: In bullet: “Four Voltage References...”, changed ADVREF to ‘External
Voltage Reference’
Renamed Section 5. to “Signal Description”
Removed Table 52-1 “List of External Analog Data Inputs” and note referring to this table.

----- datasheet p2004 -----
[[page 2004]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 2004
Table 62-13. SAM E70/S70/V70/V71 Datasheet Rev. 44003B – Revision History (continued)
Date Changes
Section 53. “Integrity Check Monitor (ICM)”
Section 53.1 “Description”: updated content.
Renamed section “ICM SHA Engine” to “Using ICM as SHA Engine” and updated content.
Added Section 53.5.4.1 “Settings for Simple SHA Calculation”.
Section 53.5.2.2 “ICM Region Configuration Structure Member”: updated descriptions for RHIEN, DMIEN, BEIEN,
WCIEN, ECIEN, SUIEN and MPROT.
Section 53.6.1 “ICM Configuration Register”: updated descriptions for DAPROT and HAPROT.
Section 53.6.3 “ICM Status Register”: updated descriptions for RAWRMDIS and RMDIS.
24-Feb-15 Section 55. “Advanced Encryption Standard (AES)”
Section 55.4.5.2 “DMA Mode”: removed references to ‘BTC’ throughout.
Section 56. “Electrical Characteristics”
Table 56-1 “Absolute Maximum Ratings*“: added reference to Note 1 for 64-pin QFN package.
Table 56-2 “DC Characteristics”: updated conditions for VIL, VIH, VOH, VOL, IO, RPULLUP, RPULLDOWN, RSERIAL. Added
parameter Flash Active Current characteristics. Added parameter Static Current. Modified Note (1) below table.
Table 56-3 “1.2V Voltage Regulator Characteristics”: removed note on VDDIO voltage at power-up (was Note 3).
Updated note on VDDIO voltage value. Changed values of CDOUT. Changed conditions for parameter tSTART and
CDOUT value in Note 2.
Table 56-4 “Core Power Supply Brownout Detector Characteristics”: updated all values. Changed Note 1.
Table 56-6 “VDDIO Supply Monitor”: updated values for TACCURACY
Table 56-9. “DC Flash Characteristics” moved to Table 56-2 “DC Characteristics”.
Section 56.3.2.1 “Sleep Mode Conditions”: corrected number of WKUP pins.
Added Section 56.3.6 “I/O Switching Power Consumption”.
Table 56-21 “32 kHz RC Oscillator Characteristics”: changed max values to TBD for tSTART, IDDON and IDDON_STANDBY.
Table 56-25 “3 to 20 MHz Crystal Oscillator Characteristics”: for tSTART and IDD_ON,changed max values to TBD.
Added parameter IDD._STANDBY.
Table 56-26 “Crystal Characteristics”: ESR: added new row with condition Fundamental at 3 MHz. Changed max
values for 8 and 12 MHz.
Table 56-29 “PLLA Characteristics”: changed max value of fIN. Added parameter IDD_STDBY
Added Section 56.6 “PLLUSB Characteristics”>
Updated section Section 56.7 “USB Transceiver Characteristics”.
Moved Section 56.8 MediaLB to Section 56.8.
Section 56.9 “AFE Characteristics”: changed numbering of sub-sections throughout.
- Removed bullet on min and max data.
- Changed all occurrences of ADVREFP to VREP, and of ADVREFN to VREFN throughout section.
- Changed all occurrences of ADC to AFE, where relevant.
- Modified Figure 56-11 “Single-ended Mode AFE” and Figure 56-12 “Differential Mode AFE”.
- Table 56-36 “Power Supply Characteristics”: updated IVDDIN conditions in and changed max values. Changed max
values for IVDDCORE. Removed Note 1 due to incorrect cross-reference. Added Note 3 on current consumption.
- Table 56-38 “VREFP Electrical Characteristics”: changed min and max values for IVREFP.
- Table 56-46 “Single-ended Output Offset Error”: added note on voltage application.
- Table 56-47 “Single-ended Static Electrical Characteristics”: added conditions and values.
- Table 56-49 “Differential Static Electrical Characteristics”: changed min and max values.
Added Section 56.10 “Analog Comparator Character
[...trimmed for sample render...]

----- datasheet p2005 -----
[[page 2005]]
 SAM E70/S70/V70/V71
Revision History
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 2005
Table 62-13. SAM E70/S70/V70/V71 Datasheet Rev. 44003B – Revision History (continued)
Date Changes
Section 56.14 “Timings for STH Conditions”
- Table 56-92 “I/O Characteristics”: new conditions and the corresponding max values added.
- Section 56.14.2 “Embedded Flash Characteristics”: replaced two “Embedded Flash Wait State” tables with single
Table 56-112 “Embedded Flash Wait State at 105°C“
Section 57. “Mechanical Characteristics”
Deleted Section 57.6 “64-lead QFN Wettable Flanks Package”.
Section 59. “Ordering Information”: updated ordering codes by appending trailing ‘T’. Removed Note 1 and
cross-references. Changed conditioning to Tape & Reel.
Table 62-14. SAM E70/S70/V70/V71 Datasheet Rev. 44003A – Revision History
Date Changes
15-Oct-13 First issue

----- errata p18 -----
[[page 18]]
10. Controller Area Network (MCAN)
10.1 Non-ISO Operation
The default frame format does not match the default format specified in the current device data sheet.
Workaround
Set the MCAN_CCCR.NISO bit to '1'.
Affected Silicon Revisions
A B
X
10.2 MCAN_CCCR Register
The MCAN CC Control register content does not match the content of the current device data sheet.
• The NISO bit is missing
• The EFBI bit is named as FDBS
• The PXHD bit is named as FDO
• The BRSE and FDOE bits are named as CME[1:0]
• The CMR[1:0] bits are present
Workaround
None.
Affected Silicon Revisions
A B
X
10.3 Transmitter Delay Compensation Value (TDCV) Bits
The Transmitter Delay Compensation Value (TDCV) bit field does not match the content in the current device data
sheet.
The TDCV bits are located in the MCAN_TEST register.
In the current device data sheet, the TDCV bits are located in the MCAN_PSR register.
Workaround
None.
Affected Silicon Revisions
A B
X
 SAM E70/S70/V70/V71 Family
Controller Area Network (MCAN)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 18

----- errata p20 -----
[[page 20]]
10.7 MCAN_ILS Register
The content in the MCAN Interrupt Line Support Register does not match the content in the current device data
sheet.
• The STEL and FOEL bits are present
• The ARAL bit is replaced by the ACKEL bit
• The PEDL bit is replaced by the BEL bit
• The PEAL bit is replaced by the CRCEL bit
Workaround
None.
Affected Silicon Revisions
A B
X
10.8 MCAN Data Bit Timing and Prescaler Register
The MCAN Data Bit Timing and Prescaler (MCAN_DBTP) register is named MCAN Fast Bit Timing and Prescaler
(MCAN_FBTP) register. The MCAN_DBTP and MCAN_FBTP registers do not share the same bit fields.
Workaround
Ensure that the name MCAN_FBTP and the MCAN_FBTP settings are used.
Affected Silicon Revisions
A B
X
10.9 MCAN Nominal Bit Timing and Prescaler Register
The MCAN Nominal Bit Timing and Prescaler (MCAN_NBTP) register is named MCAN Bit Timing and Prescaler
(MCAN_BTP) register.
Workaround
Ensure that the name MCAN_BTP is used.
Affected Silicon Revisions
A B
X
10.10 MCAN Transmitter Delay Compensation Register
The MCAN Transmitter Delay Compensation Register (MCAN_TDCR) does not exist.
Workaround
The transmit delay compensation offset is configured in the TDCO field of the MCAN_FBTP register.
 SAM E70/S70/V70/V71 Family
Controller Area Network (MCAN)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 20

----- errata p37 -----
[[page 37]]
25. Data Sheet Clarifications
The following typographic corrections and clarifications are to be noted for the latest revision of the device data sheet
(DS60001527E):
Note:  Corrections in tables, registers, and text are shown in bold. Where possible, the original bold text formatting
has been removed for clarity.
25.1 Controller Area Network (MCAN)
The MCAN_CREL register reset value documented in the data sheet is applicable to devices with silicon revision B.
The MCAN_CREL register reset value for devices with silicon revision A is 0x30130506.
 SAM E70/S70/V70/V71 Family
Data Sheet Clarifications
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 37
