# Retrieved documentation excerpts (chunk-and-query baseline)

(Top-scoring excerpts from the device documentation for this task. Retrieval is
lexical; excerpts may be incomplete or out of context.)

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00358 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 257, bm25=59.29) -----
ble output
clocks is given in PMC_SCSR.PCKx.
The status flag PMC_SR.PCKRDYx indicates that PCKx is actually what has been programmed in
registers PMC_PCKx.
As the Programmable Clock Controller does not manage with glitch prevention when switching
clocks, it is strongly recommended to disable PCKx before any configuration change and to re-
enable it after the change is performed.
31.13. Fast Startup
At exit from Wait mode, the device allows the processor to restart in several microseconds only
if the C-code function that manages the Wait mode entry and exit is linked to and executed from
on-chip SRAM.

[[page 258]]
 SAM E70/S70/V70/V71
Power Management Controller (PMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 258
The fast startup time cannot be achieved if the first instruction after an exit is located in the
embedded Flash.
If fast startup is not required, or if the first instruction after exit from Wait mode is located in
embedded Flash, see "Startup from Embedded Flash".
To instruct the device to enter Wait mode, refer to section “Power Considerations”.
A fast startup occurs upon the detection of a programmed level on one of the 14 wakeup inputs
(WKUP) or upon an active alarm from the RTC, RTT and USB Controller. The polarity of each of the 14
wakeup inputs is programmable in the PMC Fast Startup Polarity Register (PMC_FSPR).
The duration of the WKUPx pins active level must be greater than four MAINCK
cycles.
The fast startup circuitry, as shown in the following figure, is fully asynchronous and provides a
fast startup signa

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00028 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 28, bm25=56.16) -----
version may occur. When this occurs, the
SSC must be reinitialized.
Workaround
Using the SSC in Host mode will ensure that TF is controlled by the SSC and no error occurs. If the SSC must be
used in TF Client mode, the SSC must be started by writing TXEN and RXEN synchronously with the TXSYN flag
rising in the SSC_SR.
Affected Silicon Revisions
A B
X
17.2 Unexpected TD Output Delay
An unexpected delay on Transmit Data (TD) output may occur when the SSC is configured with the following
conditions:
• The START bit in the RCMR register = Start on falling edge/Start on Rising edge/Start on any edge
• The FSOS bit in the RFMR register = None (input)
• The START bit in the TCMR register = Receive Start
Under these conditions, an unexpected delay of two or three system clock cycles is added to the TD output.
Workaround
None.
Affected Silicon Revisions
A B
X X
 SAM E70/S70/V70/V71 Family
Serial Synchronous Controller (SSC)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 28

[[page 29]]
18. Supply Controller (SUPC)
18.1 Write-Protection
The SUPC_WUIR register is not write-protected.
Workaround
None.
Affected Silicon Revisions
A B
X X
18.2 Programmable Clock Controller
Programmable Clock Outputs, PCK0 and PCK2, selected from the clock generator outputs to drive the device PCK
pins are not supported and should not be used.
Workaround
Use PCK1.
Table 18-1. Affected Silicon Revisions
A B
X X
 SAM E70/S70/V70/V71 Family
Supply Controller (SUPC)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 29

[[page 30]]
19. TWI High-Speed

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00144 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 75, bm25=53.26) -----
(main oscillator enabled) or from a supported frequency signal applied to the XIN
pin (Main oscillator in bypass mode).

[[page 76]]
 SAM E70/S70/V70/V71
SAM-BA Boot Program
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 76
If a clock is supplied by one of the two sources, the boot program checks that the frequency is one
of the supported external frequencies. If the frequency is supported, USB activation is allowed. If no
clock is supplied, or if a clock is supplied but the frequency is not a supported external frequency,
the internal 12 MHz RC oscillator is used as the main clock. In this case, the USB is not activated due
to the frequency drift of the 12 MHz RC oscillator.
17.5. Device Initialization
Initialization by the boot program follows the steps described below:
Stack setup.
1. Embedded Flash Controller setup.
2. External clock (crystal or external clock on XIN) detection.
3. External crystal or clock with supported frequency supplied.
a. If yes, USB activation is allowed.
b. If no, USB activation is not allowed. The internal 12 MHz RC oscillator is used.
4. Host clock switch to main oscillator.
5. C variable initialization.
6. PLLA setup: PLLA is initialized to generate a 48 MHz clock.
7. Watchdog disable.
8. Initialization of UART0 (115200 bauds, 8, N, 1).
9. Initialization of the USB Device Port (only if USB activation is allowed; see Step 4.).
10. Wait for one of the following events:
a. Check if USB device enumeration has occurred.
b. Check if characters have been received in UART0.
11. Jump to SAM-BA Monitor (refer

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00424 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 324, bm25=52.92) -----
a general-purpose I/O line only, or
as an I/O line multiplexed with one or two peripheral I/Os. As the multiplexing is hardware defined
and thus product-dependent, the hardware designer and programmer must carefully determine
the configuration of the PIO Controllers required by their application. When an I/O line is general-
purpose only, i.e., not multiplexed with any peripheral I/O, programming of the PIO Controller
regarding the assignment to a peripheral has no effect and only the PIO Controller can control how
the pin is driven by the product.
32.4.2. External Interrupt Lines
When the WKUPx input pins must be used as external interrupt lines, the PIO Controller must be
configured to disable the peripheral control on these IOs, and the corresponding IO lines must be
set to Input mode.
32.4.3. Power Management
The Power Management Controller controls the peripheral clock in order to save power. Writing any
of the registers of the user interface does not require the peripheral clock to be enabled. This means
that the configuration of the I/O lines does not require the peripheral clock to be enabled.
However, when the clock is disabled, not all of the features of the PIO Controller are available,
including glitch filtering. Note that the input change interrupt, the interrupt modes on a
programmable event and the read of the pin level require the clock to be validated.
After a hardware reset, the peripheral clock is disabled by default.
The user must configure the Power Management Controller before any access to the input line
information.
32.4.4. Interrupt Sources
For inte

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01241 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1051, bm25=52.02) -----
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

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00422 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 322, bm25=51.52) -----
nted pulses from key or push button operations
• Multi-drive capability similar to an open drain I/O line
• Control of the I/O line pullup and pulldown
• Input visibility and output control
The PIO Controller also features a synchronous output providing up to bits of data output in a single
write operation.
An 8-bit Parallel Capture mode is also available which can be used to interface a CMOS digital image
sensor, an ADC, a DSP synchronous port in Synchronous mode, etc.
32.2. Embedded Characteristics
• Up to Programmable I/O Lines
• Fully Programmable through Set/Clear Registers
• Multiplexing of Four Peripheral Functions per I/O Line
• For each I/O Line (Whether Assigned to a Peripheral or Used as General Purpose I/O)
– Input Change Interrupt
– Programmable Glitch Filter
– Programmable Debouncing Filter
– Multi-drive Option Enables Driving in Open Drain
– Programmable Pullup on Each I/O Line
– Pin Data Status Register, Supplies Visibility of the Level on the Pin at Any Time
– Additional Interrupt Modes on a Programmable Event: Rising Edge, Falling Edge, Low-Level or
High-Level
– Lock of the Configuration by the Connected Peripheral
• Synchronous Output, Provides Set and Clear of Several I/O Lines in a Single Write
• Register Write Protection
• Programmable Schmitt Trigger Inputs
• Programmable I/O Drive
• Parallel Capture Mode
– Can Be Used to Interface a CMOS Digital Image Sensor, an ADC, etc.

[[page 323]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 323
– One Clock, 8

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00063 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 20, bm25=50.15) -----
2SCx_DO
PMC
RSTC
SM
POR
RTTRTC
WDT
UPLL
PLLA
Backup RAM
1 Kbyte
SUPC
4/8/12 MHz
RC Oscillator
3-20 MHz
Crystal
Oscillator
32 kHz
Crystal
Oscillator
32 kHz
RC Oscillator
Immediate Clear
256-bit SRAM
(GPBR)
Backup
RSWDT

[[page 21]]
 SAM E70/S70/V70/V71
Signal Description
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 21
4. Signal Description
The following table provides details on signal names classified by peripherals.
Table 4-1. Signal Description List
Signal Name Function Type Active Level Voltage
Reference Comments
Power Supplies
VDDIO Peripherals I/O Lines Power
Supply Power – – –
VDDIN
Voltage Regulator Input,
AFE, DAC, and Analog
Comparator Power Supply(1)
Power – – –
VDDOUT Voltage Regulator Output Power – – –
VDDPLL PLLA Power Supply Power – – –
VDDPLLUSB USB PLL and Oscillator
Power Supply Power – – –
VDDCORE
Powers the core, the
embedded memories and
the peripherals
Power – – –
GND, GNDPLL,
GNDPLLUSB,
GNDANA,
GNDUTMI
Ground Ground – – –
VDDUTMII USB Transceiver Power
Supply Power – – –
VDDUTMIC USB Core Power Supply Power – – –
GNDUTMI USB Ground Ground – – –
Clocks, Oscillators, and PLLs
XIN Main Oscillator Input Input –
VDDIO
If any signal is not used, its
PIO pin should be setup as
an output, driven low, and
attached to a dedicated trace
on the board in order to
reduce current consumption.
XOUT Main Oscillator Output Output –
XIN32 Slow Clock Oscillator Input Input –
XOUT32 Slow Clock Oscillator Output Output –
PCK0–PCK2 Programmable Clock Output Output – –
Real Time Clock
RTCOUT0 Programmable RTC
Waveform Output Output

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00507 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 408, bm25=49.29) -----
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

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00502 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 404, bm25=49.27) -----
ect
• 8-bit or 16-bit Data Bus
• Zero Wait State Scrambling/Unscrambling Function with User Key
• Word, Halfword, Byte Transfers
• Byte Write or Byte Select Lines
• Programmable Setup, Pulse And Hold Time for Read Signals per Chip Select
• Programmable Setup, Pulse And Hold Time for Write Signals per Chip Select
• Programmable Data Float Time per Chip Select
• External Wait Request
• Automatic Switch to Slow Clock Mode
• Asynchronous Read in Page Mode Supported: Page Size Ranges from 4 to 32 Bytes
• Register Write Protection
34.3. I/O Lines Description
Table 34-1. I/O Line Description
Name Description Type Active Level
NCS[3:0] Static Memory Controller Chip Select Lines Output Low
NRD Read Signal Output Low
NWR0/NWE Write 0/Write Enable Signal Output Low
NWR1/NBS1 Write 1/Byte 1 Select Signal Output Low
A0/NBS0 Address Bit 0/Byte 0 Select Signal Output Low
A[23:1] Address Bus Output –
D[15:0] Data Bus I/O –
NWAIT External Wait Signal Input Low

[[page 405]]
 SAM E70/S70/V70/V71
Static Memory Controller (SMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 405
Table 34-1. I/O Line Description (continued)
Name Description Type Active Level
NANDCS NAND Flash Chip Select Line Output Low
NANDOE NAND Flash Output Enable Output Low
NANDWE NAND Flash Write Enable Output Low
NANDALE NAND Flash Address Latch Enable Output –
NANDCLE NAND Flash Command Latch Enable Output –
34.4. Multiplexed Signals
Table 34-2. Static Memory Controller (SMC) Multiplexed Signals
Multiplexed Signals Related Function
NWR0 NWE Byte-write or Byte-select access.
See ”

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00357 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 257, bm25=49.24) -----
no activity in progress.
2. Enable the asynchronous partial wakeup function of the peripheral by writing a ‘1’ to the
corresponding PIDx bit in the PMC_SLPWK_ER.
3. Check that the corresponding PIDx bit in PMC_SLPWK_ASR is set to ‘0’. This ensures that no
activity has started during the enable phase.
If an activity has started during the enable phase, the asynchronous partial wakeup function must
be immediately disabled by writing a ‘1’ to the PIDx bit in the PMC SleepWalking Disable register
(PMC_SLPWK_DR). Wait for the end of peripheral activity before reinitializing the procedure.
31.11. Free-running Processor Clock
The free-running Processor clock (FCLK) used for sampling interrupts and clocking debug blocks
ensures that interrupts can be sampled, and sleep events can be traced, while the processor is
sleeping.
31.12. Programmable Clock Output Controller
The PMC controls three signals to be output on the external pins PCKx. Each signal can be
independently programmed via the Programmable Clock registers (PMC_PCKx).
PCKx can be independently selected between SLCK, MAINCK, PLLACK, UPLLCKDIV and MCK by
configuring PMC_PCKx.CSS. Each output signal can also be divided by 1 to 256 by configuring
PMC_PCKx.PRES.
Each output signal can be enabled and disabled by writing a ‘1’ to the corresponding bits
PMC_SCER.PCKx and PMC_SCDR.PCKx, respectively. The status of the active programmable output
clocks is given in PMC_SCSR.PCKx.
The status flag PMC_SR.PCKRDYx indicates that PCKx is actually what has been programmed in
registers PMC_PCKx.
As the Programmable Clock Controller does no

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00346 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 252, bm25=49.00) -----
rtex-M7 processor.
The Supply Controller selects either the Slow RC oscillator or the 32.768 kHz crystal oscillator as
the source of SLCK. The unused oscillator is disabled automatically so that power consumption is
optimized.
By default, at startup, the chip runs out of MCK using the Main RC oscillator running at 12 MHz.
31.2. Embedded Characteristics
The Power Management Controller provides the following clocks:
• Host Clock (MCK), programmable from a few hundred Hz to the maximum operating frequency
of the device. It is available to the modules running permanently, such as the Enhanced
Embedded Flash Controller
• Processor Clock (HCLK), automatically switched off when entering the processor in Sleep mode
• Free-running processor Clock (FCLK)
• The Cortex-M7 SysTick external clock
• USB Clock (USB_48M), required by the USB peripheral
• Peripheral Clocks with independent ON/OFF control, provided to the peripherals
• Programmable Clock Outputs (PCKx), selected from the clock generator outputs to drive the
device PCK pins
• Clock sources independent of MCK and HCLK, provided by internal PCKx for USART, UART, TC,
Embedded Trace Macrocell (ETM) and CAN Clocks
• Generic Clock (GCLK) with controllable division and ON/OFF control, independent of MCK and
HCLK. Provided to selected peripherals.
The Power Management Controller also provides the following features on clocks:
• A Main crystal oscillator failure detector
• A 32.768 kHz crystal oscillator frequency monitor
• A frequency counter on Main crystal oscillator or Main RC oscillator
• An on-the-fly adjustable Main RC oscillato

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00064 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 21, bm25=48.85) -----
–
XIN32 Slow Clock Oscillator Input Input –
XOUT32 Slow Clock Oscillator Output Output –
PCK0–PCK2 Programmable Clock Output Output – –
Real Time Clock
RTCOUT0 Programmable RTC
Waveform Output Output –
VDDIO
–
RTCOUT1 Programmable RTC
Waveform Output Output – –
Serial Wire Debug/JTAG Boundary Scan
SWCLK/TCK Serial Wire Clock/Test Clock
(Boundary scan mode only) Input –
VDDIO
–
TDI Test Data In (Boundary scan
mode only) Input – –
TDO/TRACESWO Test Data Out (Boundary
scan mode only) Output – –
SWDIO/TMS
Serial Wire Input/Output /
Test Mode Select (Boundary
scan mode only)
I/O / Input – –
JTAGSEL JTAG Selection Input High –
Trace Debug Port

[[page 22]]
 SAM E70/S70/V70/V71
Signal Description
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 22
Table 4-1. Signal Description List (continued)
Signal Name Function Type Active Level Voltage
Reference Comments
TRACECLK Trace Clock Output –
VDDIO
PCK3 is used for ETM
TRACED0–TRACED3 Trace Data Output – –
Flash Memory
ERASE
Flash and NVM
Configuration Bits Erase
Command
Input High VDDIO –
Reset/Test
NRST Synchronous Microcontroller
Reset I/O Low
VDDIO
–
TST Test Select Input – –
Universal Asynchronous Receiver Transceiver - UART(x=[0:4])
URXDx UART Receive Data Input – – PCK4 can be used to
generate the baud rateUTXDx UART Transmit Data Output – –
PIO Controller - PIOA - PIOB - PIOC - PIOD - PIOE
PA0–PA31 Parallel I/O Controller A I/O –
VDDIO
–
PB0–PB9, PB12–
PB13 Parallel I/O Controller B I/O – –
PC0– PC31 Parallel I/O Controller C I/O – –
PD0–PD31 Parallel I/O Controller D I/O – – –
PE0–PE5 P
