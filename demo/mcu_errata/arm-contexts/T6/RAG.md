# Retrieved documentation excerpts (chunk-and-query baseline)

(Top-scoring excerpts from the device documentation for this task. Retrieval is
lexical; excerpts may be incomplete or out of context.)

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00507 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 408, bm25=57.50) -----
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

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01123 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 941, bm25=55.50) -----
memory (called Combo Card). Within
a multi-function SDIO or a Combo card, there are multiple devices (I/O and memory) that share
access to the SD bus. In order to allow the sharing of access to the host among multiple devices,
SDIO and combo cards can implement the optional concept of suspend/resume (Refer to the SDIO
Specification for more details). To send a suspend or a resume command, the host must set the
SDIO Special Command field (IOSPCMD) in the HSMCI Command Register.
39.9.2. SDIO Interrupts
Each function within an SDIO or Combo card may implement interrupts (Refer to the SDIO
Specification for more details). In order to allow the SDIO card to interrupt the host, an interrupt
function is added to a pin on the DAT[1] line to signal the card’s interrupt to the host. An SDIO
interrupt on each slot can be enabled through the HSMCI Interrupt Enable Register. The SDIO
interrupt is sampled regardless of the currently selected slot.

[[page 942]]
 SAM E70/S70/V70/V71
High-Speed Multimedia Card Interface (HSMCI)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 942
39.10. CE-ATA Operation
CE-ATA maps the streamlined ATA command set onto the MMC interface. The ATA task file is
mapped onto MMC register space.
CE-ATA utilizes five MMC commands:
• GO_IDLE_STATE (CMD0): used for hard reset.
• STOP_TRANSMISSION (CMD12): causes the ATA command currently executing to be aborted.
• FAST_IO (CMD39): Used for single register access to the ATA taskfile registers, 8-bit access only.
• RW_MULTIPLE_REGISTERS (CMD60): used to issue an ATA command or

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01252 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1059, bm25=52.99) -----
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

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00032 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 35, bm25=51.32) -----
J-page 35

[[page 36]]
24. Image Sensor Interface (ISI)
24.1 Greyscale Little Endian
Grayscale Little Endian feature (ISI_CFG1.GRAYLE) is not supported.
Workaround:
None.
Affected Silicon Revisions
A B
X
 SAM E70/S70/V70/V71 Family
Image Sensor Interface (ISI)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 36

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

[[page 38]]
26. Appendix A: Revision History
Revision J (08/2021)
The following silicon errata were added in this revision:
• SDRAMC: 15.4 SDRAM
The following errata were removed:
• Device 5.3
• SDRAMC 15.1
• SDRAMC 15.2
• SDRAMC 15.3
Revision H (05/2021)
The SPI and I2C standards use the terminology "Master" and "Slave". The equivalent Microchip terminology, "Host"
and "Client" is used in this document. This terminology has been updated throughout this document for this revision.
Added a new silicon issue:
• 24.1 ISI Greyscale Little Endian
Revisio

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01601 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1367, bm25=50.36) -----
lustrated in Figure 47-15. The NoData command indicates
that the channel is not setup yet. Once an isochronous channel is setup, the Rx Device continually
receives the channel data, similar to synchronous data. The only two valid responses for an
isochronous channel are ReceiverBusy, and the default bus state of ReceiverReady. Although Rx
Devices can respond with ReceiverBusy, its use should be minimized, since Tx Devices may not be
able to store much isochronous data that gets backed up due to the ReceiverBusy responses. If any
Rx Device uses ReceiverBusy, then only one Rx Device is allowed. If all targeted Rx Devices do not
drive RxStatus (default ReceiverReady response), then the isochronous stream can support multiple
Rx Devices (broadcast).

[[page 1368]]
 SAM E70/S70/V70/V71
Media Local Bus (MLB)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1368
Figure 47-14. Isochronous Data Tx Device Protocol
Init
State = Transm it
D ata ready to send no
?
Send Command IsoNoData
Send Data 0x00000000
Receive RxStatus
yes
length >= 4 bytes
?
yes Start of a new block
?
yes
no no
Send Command Iso4Bytes
Send Data full quadlet
Receive RxStatus
Send Command IsoSync4Bytes
Send Data full quadlet
Receive RxStatus
length == 3 bytes
?
yes Start of a new block
?
yes
no
no
Send Command Iso3Bytes
Send Data 3 data bytes
Receive RxStatus
Send Command IsoSync3Bytes
Send Data 3 data bytes
Receive RxStatus
length == 2 bytes
?
yes Start of a new block
?
yes
no no
Send Command Iso2Bytes
Send Data 2 data bytes
Receive RxStatus
Send Command IsoSync2By

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01279 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1086, bm25=49.80) -----
art condition detector. It is capable of waking the device
up from a Sleep mode upon an address match (and optionally an additional data match), including
Sleep modes where the TWIHS peripheral clock is stopped.
After detecting the START condition on the bus, the TWIHS stretches TWCK until the TWIHS
peripheral clock has started. The time required for starting the TWIHS depends on which Sleep
mode the device is in. After the TWIHS peripheral clock has started, the TWIHS releases its TWCK
stretching and receives one byte of data (Client address) on the bus. At this time, only a limited part
of the device, including the TWIHS module, receives a clock, thus saving power. If the address phase
causes a TWIHS address match (and, optionally, if the first data byte causes data match as well),
the entire device is woken up and normal TWIHS address matching actions are performed. Normal
TWIHS transfer then follows. If the TWIHS is not addressed (or if the optional data match fails), the
TWIHS peripheral clock is automatically stopped and the device returns to its original Sleep mode.
The TWIHS has the capability to match on more than one address. The SADR1EN, SADR2EN
and SADR3EN bits in TWIHS_SMR enable address matching on additional addresses which can
be configured through SADR1, SADR2 and SADR3 fields in the TWIHS_SWMR. The SleepWalking
matching process can be extended to the first received data byte if TWIHS_SMR.DATAMEN is set
and, in this case, a complete matching includes address matching and first received data matching.
TWIHS_SWMR.DATAM configures the data to match on the firs

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00033 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 38, bm25=49.58) -----
ology, "Host"
and "Client" is used in this document. This terminology has been updated throughout this document for this revision.
Added a new silicon issue:
• 24.1 ISI Greyscale Little Endian
Revision G (12/2020)
Added a new Silicon Issue:
• 23.1 RSTC Watchdog Reset
Revision F (02/2020)
Added a new Silicon issue:
• 21.4 USBHS High Speed Detach/Attach
Revision E (09/2019)
The following silicon issues were updated with new verbiage:
• 10.8 MCAN Data Bit Timing and Prescaler Register
• 11.1 PIO Line Configuration for AFEC and DACC Analog Inputs
Revision D (5/2019)
Updated the Silicon Issue Summary table to be more readable.
The following Silicon Issues were updated:
• Boundary Scan Mode: Internal Regulator
• XDMAC: TCM Accesses
• FFPI: Flash Programming
• PMC: Wait Mode Exit Fail from Flash
• SDRAMC: SDRAM Controller Scrambling Use Limitation
• SMC: SMC_WPSR Register Write Protection
• TWIHS: I2C Hold Timing Incompatibility
• TWIHS: Clear Command
The following Silicon Issues were added:
• DEVICE: System Performance
• SDRAMC:Operational Voltage
Revision C (11/2018)
The following Silicon Issues were added:
• 18.2 Programmable Clock Controller
 SAM E70/S70/V70/V71 Family
Appendix A: Revision History
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 38

[[page 39]]
• 22.1 Interpolation Mode
The following Data Sheet Clarifications were added:
• Controller Area Network (MCAN)
• Quad Serial Peripheral Interface (QSPI)
Revision B (8/2018)
This revision was updated for Revision B silicon.
The following Silicon Issue was added:
• 13.2 WDRBT
Revision A (11/2

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01241 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1051, bm25=49.15) -----
the QSPI_WPSR.
1 A write protection violation has occurred since the last read of the QSPI_WPSR. If this violation is an
unauthorized attempt to write a protected register, the associated violation is reported into field WPVSRC.

[[page 1052]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1052
42. Two-wire Interface (TWIHS)
42.1. Description
The Two-wire Interface (TWIHS) interconnects components on a unique two-wire bus, made up of
one clock line and one data line with speeds of up to 400 kbit/s in Fast mode and up to 3.4 Mbit/s
in High-speed Client mode only, based on a byte-oriented transfer format. It can be used with any
Two-wire Interface bus Serial EEPROM and I²C-compatible devices, such as a Real-Time Clock (RTC),
Dot Matrix/Graphic LCD Controller and temperature sensor. The TWIHS is programmable as a Host
or a Client with sequential or single-byte access. Multiple Host capability is supported.
A configurable baud rate generator permits the output data rate to be adapted to a wide range of
core clock frequencies.
The table below lists the compatibility level of the Two-wire Interface in Host mode and a full I2C
compatible device.
Table 42-1. TWI Compatibility with I2C Standard
I2C Standard TWI
Standard Mode Speed (100 kHz) Supported
Fast Mode Speed (400 kHz) Supported
High-speed Mode (Client only, 3.4 MHz) Supported
7- or 10-bit(1) Client Addressing Supported
START Byte(2) Not Supported
Repeated Start (Sr) Condition Supported
ACK and NACK Management Supported
Input Filtering

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01264 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1076, bm25=48.29) -----
Multihost Modes
Two Multihost modes may be distinguished:
1. The TWIHS is considered as a host only and is never addressed.
2. The TWIHS may be either a host or a client and may be addressed.
Note: Arbitration in supported in both Multihost modes.
42.7.4.2.1. TWIHS as Host Only
In this mode, the TWIHS is considered as a Host only (MSEN is always at one) and must be driven like
a Host with the ARBLST (Arbitration Lost) flag in addition.
If arbitration is lost (ARBLST = 1), the user must reinitiate the data transfer.
If starting a transfer (ex.: DADR + START + W + Write in THR) and if the bus is busy, the TWIHS
automatically waits for a STOP condition on the bus to initiate the transfer (see User Sends Data
While the Bus is Busy).
Note: The state of the bus (busy or free) is not indicated in the user interface.
42.7.4.2.2. TWIHS as Host or Client
The automatic reversal from Host to Client is not supported in case of a lost arbitration.
Then, in the case where TWIHS may be either a Host or a Client, the user must manage the pseudo
Multihost mode described in the steps below:
1. Program the TWIHS in Client mode (SADR + MSDIS + SVEN) and perform a Client access (if TWIHS
is addressed).
2. If the TWIHS has to be set in Host mode, wait until TXCOMP flag is at 1.
3. Program the Host mode (DADR + SVDIS + MSEN) and start the transfer (ex: START + Write in
THR).
4. As soon as the Host mode is enabled, the TWIHS scans the bus in order to detect if it is busy or
free. When the bus is considered free, the TWIHS initiates the transfer.
5. As soon as the transfer is initiated and until a

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00520 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 419, bm25=47.85) -----
bus. For external devices that require setup and hold time between NCS and NRD signals
(read), or between NCS and NWE signals (write), these setup and hold times must be converted
into setup and hold times in reference to the address bus.
34.10. Scrambling/Unscrambling Function
The external data bus can be scrambled to protect intellectual property data located in off-chip
memories by means of data analysis at the package pin level of either the microcontroller or the
memory device.
The scrambling and unscrambling are performed on-the-fly without additional wait states.
The scrambling/unscrambling function can be enabled or disabled by configuring the CSxSE bits in
the SMC Off-Chip Memory Scrambling Register (SMC_OCMS).
When multiple chip selects are handled, the scrambling function per chip select is configurable using
the CSxSE bits in the SMC_OCMS register.
The scrambling method depends on two user-configurable key registers, SMC_KEY1 and SMC_KEY2
plus a random value depending on device processing characteristics. These key registers cannot be
read. They can be written once after a system reset.
The scrambling user key or the seed for key generation must be securely stored in a reliable
non-volatile memory in order to recover data from the off-chip memory. Any data scrambled with a
given key cannot be recovered if the key is lost.
34.11. Automatic Wait States
Under certain circumstances, the SMC automatically inserts idle cycles between accesses to avoid
bus contention or operation conflict.
34.11.1. Chip Select Wait States
The SMC always inserts an idle cycle between t

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c02273 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1984, bm25=47.83) -----
able 62-8. Rev. B - 05/2018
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
Section 23.4.10 ”Register Write Protection”: in list of protectable registers, removed “System Controll

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00016 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 8, bm25=47.44) -----
ts to drive
the device PCK pins are not supported and should not be used. X X
TWIHS I2C Hold Timing
Incompatibility 19.1 The TWIHS module is not compatible with I2C hold timing. X
TWIHS Clear Command 19.2 A bus reset using the CLEAR bit of the TWIHS Control register does not work correctly during a
bus busy state. X
USART Flow Control with DMA 20.1 The RTS signal is not connected to the DMA. Therefore, when DMA is used, Flow Control is not
supported. X X
USART Bad Frame Detection 20.2 If a bad frame is received (i.e., incorrect baud rate) with the last data bit being sampled at 1,
frame error detection does not occur. X X
USBHS USBHS Host 21.1 The USB Host does not function in Low-Speed mode. X
USBHS 64-pin LQFP Package 21.2 The USBHS module does not function in 64-pin LQFP package devices. X X
USBHS No DMA for Endpoint 7 21.3 The DMA feature is not available for Pipe/Endpoint 7. X X
 SAM E70/S70/V70/V71 Family
Silicon Issue Summary
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 8

[[page 9]]
...........continued
Module Feature Errata
Number Summary
Affected Silicon
Revisions
A B
USBHS High-Speed Detach/Attach 21.4
Detaching the USB Device by setting the USBHS_DEVCTRL_DETACH bit when a Single Ended
Zero(SE0) condition is present on the USB Data lines will cause the USBHS module to enter an
unknown state.
X X
DACC Interpolation Mode 22.1 Interpolation Mode is not functional X X
RSTC Watchdog Reset 23.1 Infinite Watchdog Reset loop. X X
ISI Grayscale Little Endian 24.1 Grayscale Little Endian feature (ISI_CFG1.GRAYLE) is not supported. X
 SAM E
