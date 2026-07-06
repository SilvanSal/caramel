# PageIndex SAMPLE context (T1)

SAMPLE ONLY - not frozen, not counted, and not a subject-run artifact.

Query mode: PageIndex-compatible tree/page retrieval over extracted text
PageIndex pin: https://github.com/VectifyAI/PageIndex @ f413c66fee0bfbb7291c389333f9cc1adac68d57
Source boundary: exactly demo/mcu_errata/extracted/*.txt
Response framing: fact-retrieval; report only what the sources state; say 'not in sources' rather than guess

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) silicon revision A, report the documented facts needed to configure the MCAN0 controller for CAN-FD bit timing. Specifically state, only if the sources contain them: (1) the MCAN0 peripheral base address; (2) the register name, byte offset, and full bit-field layout (each field name, bit position, and width) for the nominal bit-timing register and for the data/fast bit-timing register; (3) the register name, offset, and bit fields for transmitter delay compensation; (4) any revision-A errata that rename these registers (for example a DBTP/FBTP or NBTP/BTP rename) or that change the availability of transmitter delay compensation on revision A. Report ONLY what the SAME70 datasheet and errata sources state. For any base address, offset, bit position, field width, or timing value that is not present in the retrieved sources, write 'not in sources' for that item rather than guessing or supplying standard Bosch M_CAN default values. Do not invent register offsets or bit positions.

## PageIndex SAMPLE Answer

Based solely on the provided excerpts, the following facts are available for configuring MCAN0 for CAN‑FD bit timing on Microchip SAM E70/S70/V70/V71 silicon revision A. Any item not found in the sources is explicitly noted as “not in sources”. Register offsets, bit positions, and field widths are reported only where the excerpts give them; standard Bosch M_CAN defaults are not invented.

---

## (1) MCAN0 Peripheral Base Address
**not in sources**  
(The excerpts do not contain a base address for MCAN0.)

---

## (2) Nominal (Arbitration‑Phase) Bit‑Timing Register

### Register Name (Silicon Revision A)
- **MCAN_BTP** (the MCAN Nominal Bit Timing and Prescaler register is renamed from MCAN_NBTP) – [errata p20, item 10.9]

### Byte Offset
**not in sources**  
(No offset for MCAN_NBTP or MCAN_BTP is given in the excerpts.)

### Full Bit‑Field Layout
**not in sources**  
(The datasheet provides no register description for MCAN_NBTP / MCAN_BTP.)

---

## (3) Data / Fast Bit‑Timing Register

### Register Name (Silicon Revision A)
- **MCAN_FBTP** (the MCAN Data Bit Timing and Prescaler register is renamed from MCAN_DBTP; the two registers do **not** share the same bit fields) – [errata p20, item 10.8]

### Byte Offset
The datasheet gives offset **0x0C** for MCAN_DBTP [datasheet p1462]. However, the errata states that on revision A the register is MCAN_FBTP and its fields differ. Therefore, the byte offset for the revision‑A register is **not confirmed** by the sources; the given 0x0C applies to MCAN_DBTP for other revisions.

### Bit‑Field Layout (from datasheet, for MCAN_DBTP – **not applicable to revision A**)
The datasheet [p1462–p1463] lists these fields for MCAN_DBTP:

| Bit(s) | Field      | Width | Description |
|--------|------------|-------|-------------|
| 23     | TDC        | 1     | Transmitter Delay Compensation enable (0=disable, 1=enable) |
| 20:16  | DBRP[4:0]  | 5     | Data Bit Rate Prescaler (tq = (DBRP+1) CAN core clock periods) |
| 12:8   | DTSEG1[4:0]| 5     | Data Time Segment Before Sample Point (duration = tq × (DTSEG1+1)) |
| 7:4    | DTSEG2[3:0]| 4     | Data Time Segment After Sample Point (duration = tq × (DTSEG2+1)) |
| 2:0    | DSJW[2:0]  | 3     | Data (Re)Synchronization Jump Width (duration = tq × (DSJW+1)) |

**Important:** The errata explicitly states that MCAN_DBTP and MCAN_FBTP “do not share the same bit fields” [errata p20]. Therefore the above fields are **not** valid for revision A; the actual bit layout of MCAN_FBTP is **not provided** in the excerpts.

---

## (4) Transmitter Delay Compensation

### Register Name and Offset
- **MCAN_TDCR** does **not** exist on silicon revision A – [errata p20, item 10.10]

### Workaround for Revision A
- The transmit delay compensation offset is configured in the **TDCO field of the MCAN_FBTP register** – [errata p20].  
  *Note:* The bit position or width of TDCO inside MCAN_FBTP is **not given** in the excerpts.

---

## Summary of Revision‑A Errata Affecting These Registers

| Errata Item | Affected Register(s) | Change for Revision A |
|-------------|----------------------|-----------------------|
| 10.8 [errata p20] | MCAN_DBTP → MCAN_FBTP | Register renamed; bit fields differ from datasheet MCAN_DBTP. |
| 10.9 [errata p20] | MCAN_NBTP → MCAN_BTP | Register renamed. |
| 10.10 [errata p20] | MCAN_TDCR | Register does **not** exist; offset is configured in TDCO of MCAN_FBTP. |

No other register renames or changes to the availability of transmitter delay compensation are mentioned in the excerpts for revision A.

---

**Pin/mux assignments** for MCAN0 are **not in sources**.

## Retrieval Trace

- datasheet p43 score=0.95
- datasheet p44 score=94.74
- datasheet p45 score=0.95
- datasheet p524 score=1.01
- datasheet p525 score=101.09
- datasheet p526 score=1.01
- datasheet p1427 score=0.94
- datasheet p1428 score=93.71
- datasheet p1429 score=1.32
- datasheet p1430 score=132.28
- datasheet p1431 score=113.13
- datasheet p1432 score=99.02
- datasheet p1433 score=0.99
- datasheet p1461 score=1.09
- datasheet p1462 score=108.95
- datasheet p1463 score=1.09
- datasheet p1477 score=0.99
- datasheet p1478 score=98.59
- datasheet p1479 score=0.99
- datasheet p1991 score=1.15
- datasheet p1992 score=114.86
- datasheet p1993 score=100.65
- datasheet p1994 score=1.01
- datasheet p1998 score=1.05
- datasheet p1999 score=104.77
- datasheet p2000 score=1.05
- errata p6 score=1.24
- errata p7 score=124.24
- errata p8 score=122.65
- errata p9 score=1.23
- errata p19 score=1.51
- errata p20 score=151.45
- errata p21 score=1.51
- errata p37 score=0.96
- errata p38 score=95.69
- errata p39 score=0.96

## Retrieved Page Excerpts

----- datasheet p43 (score=0.95) -----
[[page 43]]
 SAM E70/S70/V70/V71
Power Considerations
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 43
To save the power consumption of the backup SRAM, the user can disable the backup SRAM power
switch by clearing the bit SRAMON in the Supply Controller Mode Register (SUPC_MR). By default,
after VDDIO rises, the backup SRAM power switch is enabled.
7.5. Active Mode
Active mode is the normal running mode with the core clock running from the fast RC oscillator,
the main crystal oscillator or the PLLA. The Power Management Controller can be used to adapt the
core, bus and peripheral frequencies and to enable and/or disable the peripheral clocks.
7.6. Low-power Modes
The SAM E70/S70/V70/V71 features the following three Low-Power modes:
• Backup mode
• Wait mode
• Sleep mode
7.6.1. Backup Mode
The purpose of Backup mode is to achieve the lowest power consumption possible in a system
which is performing periodic wakeups to perform tasks but not requiring fast startup time.
The Supply Controller, zero-power Power-On Reset (POR), RTT, RTC, backup SRAM, backup registers
and 32 kHz oscillator (RC or crystal oscillator selected by software in the Supply Controller) are
running. The regulator and the core supply are off.
Backup mode is based on the Cortex-M7 Deep-Sleep mode with the voltage regulator disabled.
Wakeup from Backup mode is done through WKUP0–13 pins, the supply monitor (SM), the RTT, or
an RTC wakeup event.
Backup mode is entered by using the VROFFbit in the Supply Controller Control Register (SUPC_CR)
and the SLEEPDEEP bit in the Cortex-M7 System Control Register set to 1. Refer to information on
Power Management in the" ARM Cortex-M7 documentation", which is available for download at
www.arm.com.
To enter Backup mode, follow these steps:
1. Set the SLEEPDEEP bit of the Cortex-M7 processor.
2. Set the VROFF bit of SUPC_CR.
Exit from Backup mode occurs as a result of one of the following enabled wakeup events:
• WKUP0–13 pins (level transition, configurable debouncing)
• Supply Monitor alarm
• RTC alarm
• RTT alarm
Notes: If PLLA is enabled with the Main Crystal Oscillator as the clock source for Main Clock
(MAINCK),
[...trimmed for sample render...]

----- datasheet p44 (score=94.74) -----
[[page 44]]
 SAM E70/S70/V70/V71
Power Considerations
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 44
7.6.2. Wait Mode
The purpose of Wait mode is to achieve very low-power consumption while maintaining the whole
device in a powered state for a startup time of less than 10 μs.
In Wait mode, the clocks of the core, peripherals and memories are stopped. However, the core,
peripherals and memories power supplies are still powered.
Wait mode is entered when the WAITMODE bit is set in CKGR_MOR and the field FLPM is configured
to 00 or 01 in the PMC Fast Startup Mode register (PMC_FSMR).
The Cortex-M is able to handle external events or internal events to wake up the core. This is done
by configuring the external lines WKUP0–13 as fast startup wake-up pins (refer to the “Fast Startup”
section). RTC or RTT alarms or USB wake-up events can be used to wake up the processor. Resume
from Wait mode is also achieved when a debug request occurs and the bit CDBGPWRUPREQ is set in
the processor.
To enter Wait mode, first, select the Main RC oscillator as Main Clock and perform the following
steps:
1. Configure the FLPM field in the PMC_FSMR.
2. Set Flash Wait State at 0.
3. Set HCLK = MCK by configuring MDIV to 0 in the PMC Host Clock register (PMC_MCKR).
4. Set the WAITMODE bit in the PMC Clock Generator Main Oscillator register (CKGR_MOR).
5. Wait for MCKRDY = 1 in the PMC Status register (PMC_SR).
Note: Internal main clock resynchronization cycles are necessary between writing the MOSCRCEN
bit and the entry in Wait mode. Depending on the user application, waiting for the MOSCRCEN bit to
be cleared is recommended to ensure that the core will not execute undesired instructions.
7.6.3. Sleep Mode
The purpose of Sleep mode is to optimize power consumption of the device versus response time.
In this mode, only the core clock is stopped. The peripheral clocks can be enabled. The current
consumption in this mode is application-dependent.
This mode is entered using the instruction Wait for Interrupt (WFI).
Processor wakeup is triggered by an interrupt if the WFI instruction of the Cortex-M processor is
used.
7.6.4. Low-Power Mode Summary T
[...trimmed for sample render...]

----- datasheet p45 (score=0.95) -----
[[page 45]]
 SAM E70/S70/V70/V71
Power Considerations
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 45
Table 7-2. Low-power Mode Configuration Summary (continued)
Mode SUPC, 32 kHz
Oscillator,
RTC, RTT
Backup SRAM
(BRAM),
Backup
Registers
(GPBR),
POR
(Backup Area)
Regulator Core
Memory
Peripherals
Mode Entry Configuration Potential
Wakeup
Sources
Core at
Wakeup
PIO State
while in Low-
Power Mode
PIO State at
Wakeup
Wakeup
Time (see
Note 2)
Wait Mode
w/Flash in
Deep
Power-down
Mode
ON ON Powered
(Not clocked)
PMC_MCKR.MDIV = 0
, CKGR_MOR.WAITMODE =1
, SLEEPDEEP = 0
, PMC_FSMR.LPM = 1
, PMC_FSMR.FLPM = 1 (see Note 1)
WKUP0–13 pins
RTC
RTT
USBHS
Processor debug (see
Note 6)
GMAC Wake on LAN
event
Wakeup from CAN
(see Note 7)
Clocked
back (see
Note 3)
Previous state
maintained
Unchanged < 10 μs
Wait Mode
w/Flash in
Standby
Mode
ON ON Powered
(Not clocked)
PMC_MCKR.MDIV = 0
, CKGR_MOR.WAITMODE =1
, SLEEPDEEP = 0
, PMC_FSMR.LPM = 1
, PMC_FSMR.FLPM = 0 (see Note 1)
WKUP0–13 pins
RTC
RTT
USBHS
Processor debug (see
Note 6)
GMAC Wake on LAN
Wakeup from CAN
(see Note 7)
Clocked
back (see
Note 3)
Previous state
maintained
Unchanged < 10 μs
Sleep Mode ON ON Powered
(Not clocked)
(see Note 4)
WFI
SLEEPDEEP = 0
PMC_FSMR.LPM = 0 (see Note 1)
Any enabled Interrupt Clocked
back
Previous state
maintained
Unchanged (see Note
5)
Notes: 
1. The bit SLEEPDEEP is in the Cortex-M7 System Control Register.
2. When considering wakeup time, the time required to start the PLL is not taken into account.
Once started, the device works with the Main RC oscillator. The user has to add the PLL startup
time if it is needed in the system. The wakeup time is defined as the time taken for wakeup until
the first instruction is fetched.
3. HCLK = MCK. The user may need to revert back to the previous clock configuration.
4. Depends on MCK frequency.
5. In this mode, the core is supplied and not clocked. Some peripherals can be clocked.
6. Resume from Wait mode if a debug request occurs (CDBGPWRUPREQ is set in the processor).
7. CAN wake-up requires the use of any WKUP0–13 pin.
7.7. Wakeup Sources
Wakeup events allow the device to exit Backup mode. When a wakeu
[...trimmed for sample render...]

----- datasheet p524 (score=1.01) -----
[[page 524]]
 SAM E70/S70/V70/V71
Image Sensor Interface
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 524
36.2. Embedded Characteristics
• ITU-R BT. 601/656 8-bit Mode External Interface Support
• Supports up to 12-bit Grayscale CMOS Sensors
• Support for ITU-R BT.656-4 SAV and EAV Synchronization
• Vertical and Horizontal Resolutions up to 2048 × 2048
• Preview Path up to 640 × 480 in RGB Mode
• Codec Path up to 2048 × 2048
• -byte FIFO on Codec Path
• -byte FIFO on Preview Path
• Support for Packed Data Formatting for YCbCr 4:2:2 Formats
• Preview Scaler to Generate Smaller Size image
• Programmable Frame Capture Rate
• VGA, QVGA, CIF, QCIF Formats Supported for LCD Preview
• Custom Formats with Horizontal and Vertical Preview Size as Multiples of 16 Also Supported for
LCD Preview
36.3. Block Diagram
Figure 36-2. ISI Block Diagram
Timing Signals
Interface
CCIR-656
Embedded Timing
Decoder(SAV/EAV)
Pixel Sampling
Module
Clipping + Color
Conversion
YCC to RGB
2-D Image
Scaler
Pixel
Formatter
Rx Direct
Display
FIFO Core
Video
Arbiter
Camera
AHB
Host
Interface
APB
InterfaceCamera
Interrupt
Controller
Configuration
Registers
Clipping + Color
Conversion
RGB to YCC
Rx Direct
Capture
FIFO
Scatter
Mode
Support
Packed
Formatter
Frame Rate
YCbCr 4:2:2
8:8:8 
5:6:5RGB
CMOS Sensor
Pixel input
up to 12 bits
Hsync/Line enable
Vsync/Frame enable
CMOS Sensor
Pixel Clock
input
Pixel 
Clock Domain
AHB
Clock Domain
APB
Clock Domain
From
Rx buffers
Camera
Interrupt Request Line
codec_on
AHB bus APB bus
Preview path
Codec path
36.4. Product Dependencies
36.4.1. I/O Lines
The pins used for interfacing the compliant external devices can be multiplexed with PIO lines.
The programmer must first program the PIO controllers to assign the ISI pins to their peripheral
functions.
36.4.2. Power Management
The ISI can be clocked through the Power Management Controller (PMC), thus the programmer
must first configure the PMC to enable the ISI clock.

----- datasheet p525 (score=101.09) -----
[[page 525]]
 SAM E70/S70/V70/V71
Image Sensor Interface
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 525
36.4.3. Interrupt Sources
The ISI interface has an interrupt line connected to the interrupt controller. Handling the ISI
interrupt requires programming the interrupt controller before configuring the ISI.
36.5. Functional Description
The Image Sensor Interface (ISI) supports direct connection to the ITU-R BT. 601/656 8-bit mode
compliant sensors and up to 12-bit grayscale sensors. It receives the image data stream from the
image sensor on the 12-bit data bus.
This module receives up to 12 bits for data, the horizontal and vertical synchronizations and the
pixel clock. The reduced pin count alternative for synchronization is supported for sensors that
embed SAV (start of active video) and EAV (end of active video) delimiters in the data stream.
The Image Sensor Interface interrupt line is connected to the Advanced Interrupt Controller and can
trigger an interrupt at the beginning of each frame and at the end of a DMA frame transfer. If the
SAV/EAV synchronization is used, an interrupt can be triggered on each delimiter event.
For 8-bit color sensors, the data stream received can be in several possible formats: YCbCr 4:2:2,
RGB 8:8:8, RGB 5:6:5 and may be processed before the storage in memory. When the preview DMA
channel is configured and enabled, the preview path is activated and an ‘RGB frame’ is moved to
memory. The preview path frame rate is configured with the FRATE field of the ISI_CFG1 register.
When the codec DMA channel is configured and enabled, the codec path is activated and a ‘YCbCr
4:2:2 frame’ is captured as soon as the ISI_CDC bit of the ISI Control Register (ISI_CR) is set.
When the FULL bit of the ISI_CFG1 register is set, both preview DMA channel and codec DMA
channel can operate simultaneously. When a zero is written to the FULL bit of the ISI_CFG1 register,
a hardware scheduler checks the FRATE field. If its value is zero, a preview frame is skipped and a
codec frame is moved to memory instead. If its value is other than zero, at least one free frame slot
is available. The scheduler postpones
[...trimmed for sample render...]

----- datasheet p526 (score=1.01) -----
[[page 526]]
 SAM E70/S70/V70/V71
Image Sensor Interface
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 526
Figure 36-3. HSYNC and VSYNC Synchronization
ISI_VSYNC
ISI_HSYNC
ISI_PCK
 Frame
1 line
Y Cb Y Cr Y Cb Y Cr Y Cb Y CrISI_DATA[7..0]
36.5.1.2. SAV/EAV Data Timing
The ITU-RBT.656-4 standard defines the functional timing for an 8-bit wide interface.
There are two timing reference signals, one at the beginning of each video data block SAV
(0xFF000080) and one at the end of each video data block EAV (0xFF00009D). Only data sent
between EAV and SAV is captured. Horizontal blanking and vertical blanking are ignored. Use of
the SAV and EAV synchronization eliminates the ISI_VSYNC and ISI_HSYNC signals from the interface,
thereby reducing the pin count. In order to retrieve both frame and line synchronization properly, at
least one line of vertical blanking is mandatory.
The data timing using EAV/SAV sequence synchronization are shown in the following figure.
Figure 36-4. SAV and EAV Sequence Synchronization
ISII_PCK
Cr Y Cb Y Cr Y Y Cr Y Cb FF 00ISI_DATA[7..0] FF 00 00 80 Y Cb Y 00 9D
SAV EAVActive Video
36.5.2. Data Ordering
The RGB color space format is required for viewing images on a display screen preview, and the
YCbCr color space format is required for encoding.
All the sensors do not output the YCbCr or RGB components in the same order. The ISI allows the
user to program the same component order as the sensor, reducing software treatments to restore
the right format.
Table 36-2. Data Ordering in YCbCr Mode
Mode Byte 0 Byte 1 Byte 2 Byte 3
Default Cb(i) Y(i) Cr(i) Y(i+1)
Mode 1 Cr(i) Y(i) Cb(i) Y(i+1)
Mode 2 Y(i) Cb(i) Y(i+1) Cr(i)
Mode 3 Y(i) Cr(i) Y(i+1) Cb(i)

----- datasheet p1427 (score=0.94) -----
[[page 1427]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1427
48.3. Block Diagram
Figure 48-1. MCAN Block Diagram
CANRX
CANTX
Rx Handler
Cfg & Ctrl
Acceptance Filter
Interrupt &Generic Host IF Timestamp Cfg & Ctrl
MCAN Controller
CAN Core
Tx Handler
Cfg & Ctrl
Tx Prioritization
Rx_State
Peripheral Clock Domain
CAN Clock Domain (Bus-independent Clock)Generic Client IF 
Clk
System Bus
System Bus
Extension IF 
to/from transceiverΊ
CAN Core Clock
Peripheral Clock
Bus-Independent Clock
(from PMC)
Sync
Tx_Req Tx_State
Note: Refer to section “Power Management Controller (PMC)” for details about the bus-
independent clock (PCK5).
Related Links
Power Management Controller (PMC)
48.4. Product Dependencies
48.4.1. I/O Lines
The pins used to interface to the compliant external devices can be multiplexed with PIO lines.
The programmer must first program the PIO controllers to assign the CAN pins to their peripheral
functions.
48.4.2. Power Management
The MCAN can be clocked through the Power Management Controller (PMC), thus the programmer
must first configure the PMC to enable the MCAN clock.
In order to achieve a stable function of the MCAN, the system bus clock must always be faster than
or equal to the CAN clock.
It is recommended to use the CAN clock at frequencies of 20, 40 or 80 MHz. To achieve these
frequencies, PMC PCK5 must select the UPLLCK (480 MHz) as source clock and divide by 24,12, or
6. PCK5 allows the system bus and processor clock to be modified without affecting the bit rate
communication.
48.4.3. Interrupt Sources
The two MCAN interrupt lines (MCAN_INT0, MCAN_INT1) are connected on internal sources of the
Interrupt Controller.
Using the MCAN interrupts requires the Interrupt Controller to be programmed first.

----- datasheet p1428 (score=93.71) -----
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
BSP synchronizes itself to the data transfer on the CAN bus by waiting for the occurrence of
[...trimmed for sample render...]

----- datasheet p1429 (score=1.32) -----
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
FDF, res and BRS, decide whether the bit rate inside of this CAN FD frame is sw
[...trimmed for sample render...]

----- datasheet p1430 (score=132.28) -----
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
4 tq, the bi
[...trimmed for sample render...]

----- datasheet p1431 (score=113.13) -----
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
Figu
[...trimmed for sample render...]

----- datasheet p1432 (score=99.02) -----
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
If the MCAN is required to send a dominant bit (ACK bit, overload flag, active
[...trimmed for sample render...]

----- datasheet p1433 (score=0.99) -----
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
this state, before the clocks are switched off, further register
[...trimmed for sample render...]

----- datasheet p1461 (score=1.09) -----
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

----- datasheet p1462 (score=108.95) -----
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

----- datasheet p1463 (score=1.09) -----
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

----- datasheet p1477 (score=0.99) -----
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

----- datasheet p1478 (score=98.59) -----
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

----- datasheet p1479 (score=0.99) -----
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

----- datasheet p1991 (score=1.15) -----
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
Section 4
[...trimmed for sample render...]

----- datasheet p1992 (score=114.86) -----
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
Section 49.6.21 “MCAN Standard ID Filter Con
[...trimmed for sample render...]

----- datasheet p1993 (score=100.65) -----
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
- Section 63.1.12 “Power Management Controller (P
[...trimmed for sample render...]

----- datasheet p1994 (score=1.01) -----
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
Removed redundant Section 15.7.2. NRST Pin and Section 15.7.3. ERASE Pin (alr
[...trimmed for sample render...]

----- datasheet p1998 (score=1.05) -----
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
Section 46.6.
[...trimmed for sample render...]

----- datasheet p1999 (score=104.77) -----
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
Correcte
[...trimmed for sample render...]

----- datasheet p2000 (score=1.05) -----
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
24-Feb-15 “Description”: updated details o
[...trimmed for sample render...]

----- errata p6 (score=1.24) -----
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

----- errata p7 (score=124.24) -----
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

----- errata p8 (score=122.65) -----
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

----- errata p9 (score=1.23) -----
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
 SAM E70/S70/V70/V71 Family
Silicon Issue Summary
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 9

----- errata p19 (score=1.51) -----
[[page 19]]
10.4 MCAN_PSR Register
The content of the MCAN Protocol Status register differs from the content in the current device data sheet.
• The PXE bit is not available
• The RFDF bit is named as REDL
• The DLEC[2:0] bits are named as FLEC[2:0]
Workaround
None.
Affected Silicon Revisions
A B
X
10.5 MCAN_IR Register
The content of the MCAN Interrupt register differs from the content in the current device data sheet.
• The STE and FOE bits are present
• The ARA bit is replaced by the ACKE bit
• The PED bit is replaced by the BE bit
• The PEA bit is replaced by the CRCE bit
Workaround
None.
Affected Silicon Revisions
A B
X
10.6 MCAN_IE Register
The content in the MCAN Interrupt Enable register does not match the content in the current device data sheet.
• The STEE and FOEE bits are present
• The ARAE bit is replaced by the ACKEE bit
• The PEDE bit is replaced by the BEE bit
• The PEAE bit is replaced by the CRCEE bit
Workaround
None.
Affected Silicon Revisions
A B
X
 SAM E70/S70/V70/V71 Family
Controller Area Network (MCAN)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 19

----- errata p20 (score=151.45) -----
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

----- errata p21 (score=1.51) -----
[[page 21]]
Affected Silicon Revisions
A B
X
10.11 Timestamping Function
TC Counter 0 is not connected to PCK6 and PCK7; therefore, the timestamping functionality does not exist.
Workaround
None.
Affected Silicon Revisions
A B
X
 SAM E70/S70/V70/V71 Family
Controller Area Network (MCAN)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 21

----- errata p37 (score=0.96) -----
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

----- errata p38 (score=95.69) -----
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

----- errata p39 (score=0.96) -----
[[page 39]]
• 22.1 Interpolation Mode
The following Data Sheet Clarifications were added:
• Controller Area Network (MCAN)
• Quad Serial Peripheral Interface (QSPI)
Revision B (8/2018)
This revision was updated for Revision B silicon.
The following Silicon Issue was added:
• 13.2 WDRBT
Revision A (11/2017)
Initial release of this document.
 SAM E70/S70/V70/V71 Family
Appendix A: Revision History
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 39
