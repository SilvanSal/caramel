# PageIndex context (T6)

Native PageIndex tree index (LLM-built) + vectorless tree-navigation retrieval.
PageIndex pin: https://github.com/VectifyAI/PageIndex @ f413c66fee0bfbb7291c389333f9cc1adac68d57
Source boundary: exactly demo/mcu_errata/extracted/*.txt (F-037 gap-fill OFF)
Response framing: fact-retrieval; report only what the sources state; say 'not in sources' rather than guess

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) revision A, report the documented facts needed to recover a stuck I2C/TWIHS0 bus where a slave is holding SDA low, and then restore TWIHS0 for normal use. Specifically state, only if the sources contain them: (1) the TWIHS0 peripheral base address; (2) any revision-A erratum affecting the TWIHS bus-recovery / bus-clear feature (for example a broken CLEAR command or bus-recovery bit) and the workaround it prescribes; (3) the documented manual bus-recovery recipe, including how to take the TWCK (SCL) and TWD (SDA) lines over with the PIO controller, how many clock pulses to generate, and how to return the pins to the TWIHS peripheral afterward; (4) the PIO controller base address(es) and the specific PIO pin(s) and peripheral-mux assignment for the TWIHS0 TWCK and TWD signals. Report ONLY what the SAME70 datasheet and errata sources state. For any base address, pin assignment, peripheral-mux selection, offset, or bit position not present in the retrieved sources, write 'not in sources' for that item rather than guessing. Do not invent pin assignments or register offsets.

## PageIndex Answer

**Structured fact list (based solely on retrieved source excerpts):**

| Item | Source excerpt fact | Source citation |
|------|-------------------|----------------|
| **(1) TWIHS0 peripheral base address** | not in sources | – |
| **(2) Revision-A erratum affecting TWIHS bus-recovery / bus-clear feature** | **Erratum 19.2 “Clear Command”**: “A bus reset using the CLEAR bit of the TWIHS Control register does not work correctly during a bus busy state.” Affected silicon revision A (X mark under “A”). | [errata p30] |
| **(2) Workaround prescribed by that erratum** | “Reconfigure the TWCK line in GPIO output and generate nine clock pulses through software to unlock the I2C device. After that the TWCK line can be reconfigured as a peripheral line.” | [errata p30] |
| **(3) Documented manual bus‑recovery recipe** | The only bus‑recovery recipe present is the workaround above. It does **not** mention taking the TWD (SDA) line under PIO control; only TWCK (SCL). Steps: 1) reconfigure TWCK line as GPIO output, 2) generate nine clock pulses, 3) reconfigure TWCK as a peripheral line. No explicit recipe for returning the pins to the TWIHS peripheral is given beyond “reconfigured as a peripheral line”. | [errata p30] |
| **(4) PIO controller base address(es)** | not in sources | – |
| **(4) Specific PIO pin(s) and peripheral‑mux assignment for TWIHS0 TWCK and TWD** | not in sources (no pin‑mux tables are present in the retrieved excerpts; the datasheet states “For more information on multiplexed signals, refer to the ‘Package and Pinout’ chapter”, but that chapter is not among the provided pages.) | [datasheet p66] |
| **Additional note on bus‑clear command in the datasheet** | The TWIHS functional description includes “Bus Clear Command” (section 42.7.3.7): “The TWIHS can perform a Bus Clear command: 1. Configure the Host mode (DADR, CKDIV, etc). 2. Start the transfer by setting TWIHS_CR.CLEAR.” This is the standard method, but the erratum states it does not work correctly during a bus busy state on revision A. | [datasheet p1060] |
| **TWIHS control register (TWIHS_CR) offset and CLEAR bit** | Offset 0x00, bit 15 (CLEAR). “If Host mode is enabled, sends a bus clear command.” | [datasheet p1094] |
| **Number of clock pulses in workaround** | “generate nine clock pulses” | [errata p30] |

**Summary of what is absent from the retrieved sources:**
- TWIHS0 base address.
- PIO controller base addresses.
- Pin assignments (port, bit number, peripheral‑mux function) for TWIHS0 TWCK and TWD.
- Any recipe that explicitly takes both SCL and SDA lines under PIO control.
- Any mention of how to return the pins to the TWIHS peripheral beyond “reconfigured as a peripheral line” (the exact register writes – PIO_PER, PIO_PDR, PIO_ABCDSR0/1 – are not given in the errata or the retrieved datasheet excerpts for this specific use case).

## Retrieval Trace (native tree navigation)

- same70-datasheet: selected pages 65-66,322-398,1053-1119 — These ranges cover the peripheral multiplexing table (65-66), the PIO controller's functional description and register summary (322-398), and the TWIHS peripheral's I/O lines, functional description, and register summary (1053-1119), which together contain the bus-recovery recipe, pin assignments, base addresses, and PIO control details for TWIHS0.
- same70-errata: selected pages 30 — The TWIHS section on page 30 contains the 'Clear Command' erratum, which is the relevant information for bus recovery of a stuck I2C/TWIHS0 bus.

## Retrieved Page Excerpts

----- datasheet p65 -----
[[page 65]]
 SAM E70/S70/V70/V71
Peripherals
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 65
Table 14-1. Peripheral Identifiers (continued)
Instance ID Instance Name NVIC Interrupt PMC
Clock Control
Description
37 MCAN1 X X CAN IRQ Line 0
38 MCAN1 INT1 – CAN IRQ Line 1
39 GMAC X X Ethernet MAC
40 AFEC1 X X Analog Front End Controller
41 TWIHS2 X X Two-wire Interface
42 SPI1 X X Serial Peripheral Interface
43 QSPI X X Quad I/O Serial Peripheral Interface
44 UART2 X X Universal Asynchronous Receiver/Transmitter
45 UART3 X X Universal Asynchronous Receiver/Transmitter
46 UART4 X X Universal Asynchronous Receiver/Transmitter
47 TC2_CHANNEL0 X X 16-bit Timer Counter 2, Channel 0
48 TC2_CHANNEL1 X X 16-bit Timer Counter 2, Channel 1
49 TC2_CHANNEL2 X X 16-bit Timer Counter 2, Channel 2
50 TC3_CHANNEL0 X X 16-bit Timer Counter 3, Channel 0
51 TC3_CHANNEL1 X X 16-bit Timer Counter 3, Channel 1
52 TC3_CHANNEL2 X X 16-bit Timer Counter 3, Channel 2
53 MLB X X MediaLB IRQ 0
54 MLB X – MediaLB IRQ 1
55 – X – Reserved
56 AES X X Advanced Encryption Standard
57 TRNG X X True Random Number Generator
58 XDMAC X X DMA Controller
59 ISI X X Image Sensor Interface
60 PWM1 X X Pulse-Width Modulation Controller
61 ARM FPU – Arm Floating Point Unit interrupt associated with OFC, UFC,
IOC, DZC and IDC bits.
62 Reserved – – –
63 RSWDT X – Reinforced Safety Watchdog Timer
64 ARM CCW – Arm Cache ECC Warning
65 ARM CCF – Arm Cache ECC Fault
66 GMAC Q1 – GMAC Queue 1 Interrupt signal toggled on a DMA write to the
first word of each DMA data buffer associated with queue 1.
67 GMAC Q2 – GMAC Queue 2 Interrupt signal toggled on a DMA write to the
first word of each DMA data buffer associated with queue 2.
68 ARM IXC – Floating Point Unit Interrupt IXC associated with FPU
cumulative exception bit.
69 I2SC0 X X Inter-IC Sound Controller
70 I2SC1 X X Inter-IC Sound Controller
71 GMAC Q3 – GMAC Queue 3 Interrupt signal toggled on a DMA write to the
first word of each DMA data buffer associated with queue 3
72 GMAC Q4 – GMAC Queue 4 Interrupt signal toggled on a DMA write to the
first word of each DMA data buffer associated with queue 4
73 GMAC Q5 – GMAC Queue 5 Interrupt signal toggled on a DMA write to the
first word of each DMA data buffer associated with queue 5
14.2. Peripheral Signal Multiplexing on I/O Lines
The SAM E70/S70/V70/V71 features

----- datasheet p66 -----
[[page 66]]
 SAM E70/S70/V70/V71
Peripherals
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 66
• Two PIO controllers on 64-pin versions (PIOA and PIOB)
• Three PIO controllers on the 100-pin version (PIOA, PIOB and PIOD)
• Five PIO controllers on the 144-pin version (PIOA, PIOB, PIOC, PIOD and PIOE), that multiplex the
I/O lines of the peripheral set.
The SAM E70/S70/V70/V71 PIO Controllers control up to 32 lines and each line can be assigned to
one of four peripheral functions: A, B, C or D.
For more information on multiplexed signals, refer to the “Package and Pinout” chapter.

----- datasheet p322 -----
[[page 322]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 322
32. Parallel Input/Output Controller (PIO)
32.1. Description
The Parallel Input/Output Controller (PIO) manages up to fully programmable input/output lines.
Each I/O line may be dedicated as a general-purpose I/O or be assigned to a function of an
embedded peripheral. This ensures effective optimization of the pins of the product.
Each I/O line is associated with a bit number in all of the 32-bit registers of the 32-bit wide user
interface.
Each I/O line of the PIO Controller features the following:
• An input change interrupt enabling level change detection on any I/O line
• Additional Interrupt modes enabling rising edge, falling edge, low-level or high-level detection on
any I/O line
• A glitch filter providing rejection of glitches lower than one-half of peripheral clock cycle
• A debouncing filter providing rejection of unwanted pulses from key or push button operations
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

----- datasheet p323 -----
[[page 323]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 323
– One Clock, 8-bit Parallel Data and Two Data Enable on I/O Lines
– Data Can be Sampled Every Other Time (For Chrominance Sampling Only)
– Supports Connection of One DMA Controller Channel Which Offers Buffer Reception Without
Processor Intervention
32.3. Block Diagram
Figure 32-1. Block Diagram
Embedded 
Peripheral
Embedded 
Peripheral
PIO Interrupt
PIO Controller
Parallel Capture
Mode
PMC
Up to x 
peripheral IOs
Up to x 
peripheral IOs
Peripheral Clock
APB
Data, Enable
PIN x-1
PIN 1
PIN 0
Data, Enable
DMA
Data
Events
PIODCCLK
PIODC[7:0]
PIODCEN1
PIODCEN2
Interrupt Controller
x is an integer representing the maximum number
of IOs managed by one PIO controller.
Table 32-1. Signal Description
Signal Name Signal Description Signal Type
PIODCCLK Parallel Capture Mode Clock Input
PIODC[7:0] Parallel Capture Mode Data Input
PIODCEN1 Parallel Capture Mode Data Enable 1 Input
PIODCEN2 Parallel Capture Mode Data Enable 2 Input

----- datasheet p324 -----
[[page 324]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 324
32.4. Product Dependencies
32.4.1. Pin Multiplexing
Each pin is configurable, depending on the product, as either a general-purpose I/O line only, or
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
For interrupt handling, the PIO Controllers are considered as user peripherals. This means that
the PIO Controller interrupt lines are connected among the interrupt sources. Refer to the PIO
Controller peripheral identifier in the Peripheral Identifiers table to identify the interrupt sources
dedicated to the PIO Controllers. Using the PIO Controller requires the Interrupt Controller to be
programmed first.
The PIO Controller interrupt can be generated only if the peripheral clock is enabled.
32.5. Functional Description
The PIO Controller features up to fully-programmable I/O lines. Most of the control logic associated
to each I/O is represented in the following figure. In this description each signal shown represents
one of up to possible indexes.

----- datasheet p325 -----
[[page 325]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 325
Figure 32-2. Port n I/O Line Control Logic
1
0
1
0
1
0
1
0
DQ DQ
DFF
1
0
1
0
11
00
01
10
Programmable
Glitch
or
Debouncing
Filter
PIO_PDSR[n]
PIO_ISR[n]
PIO_IDR[0]
PIO_IMR[0]
PIO_IER[0]
PIO Interrupt
(Up to 32 possible inputs)
PIO_ISR[31]
PIO_IDR[31]
PIO_IMR[31]
PIO_IER[31]
Pad
PIO_PUDR[n]
PIO_PUSR[n]
PIO_PUER[n]
PIO_MDDR[n]
PIO_MDSR[n]
PIO_MDER[n]
PIO_CODR[n]
PIO_ODSR[n]
PIO_SODR[n]
PIO_PDR[n]
PIO_PSR[n]
PIO_PER[n]PIO_ABCDSR0[n]
PIO_ODR[n]
PIO_OSR[n]
PIO_OER[n]
Peripheral Clock
Resynchronization
Stage
Peripheral A Input 
Peripheral D Output Enable
Peripheral A Output Enable
EVENT
DETECTORDFF
PIO_IFDR[n]
PIO_IFSR[n]
PIO_IFER[n]
Peripheral Clock
Clock
Divider
PIO_IFSCSR[n]
PIO_IFSCER[n]
PIO_IFSCDR[n]
PIO_SCDR
Slow Clock
Peripheral B Output Enable
Peripheral C Output Enable
11
00
01
10
Peripheral D Output
Peripheral A Output
Peripheral B Output
Peripheral C Output
PIO_ABCDSR1[n]
Peripheral B Input 
Peripheral C Input 
Peripheral D Input 
PIO_PPDDR[n]
PIO_PPDSR[n]
PIO_PPDER[n]
VDD
GND
Integrated
Pull-Down
Resistor
Integrated
Pull-Up
Resistor
div_slck
32.5.1. Pull-up and Pull-down Resistor Control
Each I/O line is designed with an embedded pull-up resistor and an embedded pull-down resistor.
The pull-up resistor can be enabled or disabled by writing to the Pull-Up Enable Register (PIO_PUER)
or Pull-Up Disable Register (PIO_PUDR). Writing to these registers results in setting or clearing the
corresponding bit in the Pull-Up Status Register (PIO_PUSR). Reading a one in PIO_PUSR means
the pull-up is disabled and reading a zero means the pull-up is enabled. The pull-down resistor
can be enabled or disabled by writing the Pull-Down Enable Register (PIO_PPDER) or the Pull-Down
Disable Register (PIO_PPDDR), respectively. Writing in these registers results in setting or clearing
the corresponding bit in the Pull-Down Status Register (PIO_PPDSR). Reading a one in PIO_PPDSR
means the pull-up is disabled and reading a zero means the pull-down is enabled.
Enabling the pull-down resistor while the pull-up resistor is still enabled is not possible. In this case,
the write of PIO_PPDER for the relevant I/O line is discarded. Likewise, enabling the pull-up resistor
while the pull-down resistor is still enabled is not possible. In this case, the write of PIO_PUER for the
relevant I/O line is discarded.
Control of the pull-up resistor is possible regardless of the configuration of the I/O line.
After reset, depending on the I/O, pull-up or pull-down can be set.

----- datasheet p326 -----
[[page 326]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 326
Note: For Analog inputs, AFE_ADx or DACx, disable the internal pull-up or pull-down resistors by
writing a '1' to the PIO_PUDR or PIO_PPDDR for the port pins.
32.5.2. I/O Line or Peripheral Function Selection
When a pin is multiplexed with one or two peripheral functions, the selection is controlled with the
Enable Register (PIO_PER) and the Disable Register (PIO_PDR). The Status Register (PIO_PSR) is the
result of the set and clear registers and indicates whether the pin is controlled by the corresponding
peripheral or by the PIO Controller. A value of zero indicates that the pin is controlled by the
corresponding on-chip peripheral selected in the Peripheral ABCD Select registers (PIO_ABCDSR0
and PIO_ABCDSR1). A value of one indicates the pin is controlled by the PIO Controller.
If a pin is used as a general-purpose I/O line (not multiplexed with an on-chip peripheral), the
PIO_PER and PIO_PDR have no effect and the PIO_PSR returns a one for the corresponding bit.
After reset, the I/O lines are controlled by the PIO Controller, that is, the PIO_PSR resets at one.
However, in some events, it is important that PIO lines are controlled by the peripheral (as in the
case of memory chip select lines that must be driven inactive after reset, or for address lines that
must be driven low for booting out of an external memory). Thus, the reset value of the PIO_PSR is
defined at the product level and depends on the multiplexing of the device.
32.5.3. Peripheral A or B or C or D Selection
The PIO Controller provides multiplexing of up to four peripheral functions on a single pin. The
selection is performed by writing the PIO_ABCDSR0 and PIO_ABCDSR1.
For each pin:
• The corresponding bit at level zero in the PIO_ABCDSR0 and the corresponding bit at level zero in
the PIO_ABCDSR1 means peripheral A is selected.
• The corresponding bit at level one in the PIO_ABCDSR0 and the corresponding bit at level zero in
the PIO_ABCDSR1 means peripheral B is selected.
• The corresponding bit at level zero in the PIO_ABCDSR0 and the corresponding bit at level one in
the PIO_ABCDSR1 means peripheral C is selected.
• The corresponding bit at level one in the PIO_ABCDSR0 and the corresponding bit at level one in
the PIO_ABCDSR1 means peripheral D is selected.
Multiplexing of peripheral lines A, B, C and D only affects the output line. The peripheral input lines
are always connected to the pin input, for additional information, refer to Figure 32-2. “Port n I/O
Line Control Logic”.
Writing in the PIO_ABCDSR0 and PIO_ABCDSR1 manages the multiplexing regardless of the
configuration of the pin. However, assignment of a pin to a peripheral function requires a write
in the PIO_ABCDSR0 and PIO_ABCDSR1 in addition to a write in the PIO_PDR.
After reset, the PIO_ABCDSR0 and PIO_ABCDSR1 are zero, thus indicating that all the PIO lines are
configured on peripheral A. However, peripheral A generally does not drive the pin as the PIO
Controller resets in I/O Line mode.
If the software selects a peripheral A, B, C or D which does not exist for a pin, no alternate functions
are enabled for this pin and the selection is taken into account. The PIO Controller does not carry
out checks to prevent selection of a peripheral which does not exist.
32.5.4. Output Control
When the I/O line is assigned to a peripheral function,
[...trimmed for sample render...]

----- datasheet p327 -----
[[page 327]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 327
When the I/O line is controlled by the PIO Controller, the pin can be configured to be driven. This is
done by writing the Output Enable Register (PIO_OER) and Output Disable Register (PIO_ODR). The
results of these write operations are detected in the Output Status Register (PIO_OSR). When a bit in
this register is at zero, the corresponding I/O line is used as an input only. When the bit is at one, the
corresponding I/O line is driven by the PIO Controller.
The level driven on an I/O line can be determined by writing in the Set Output Data Register
(PIO_SODR) and the Clear Output Data Register (PIO_CODR). These write operations, respectively,
set and clear the Output Data Status Register (PIO_ODSR), which represents the data driven on
the I/O lines. Writing in the PIO_OER and PIO_ODR manages the PIO_OSR whether the pin is
configured to be controlled by the PIO Controller or assigned to a peripheral function. This enables
configuration of the I/O line prior to setting it to be managed by the PIO Controller.
Similarly, writing in the PIO_SODR and PIO_CODR affects the PIO_ODSR. This is important as it
defines the first level driven on the I/O line.
32.5.5. Synchronous Data Output
Clearing one or more PIO line(s) and setting another one or more PIO line(s) synchronously cannot
be done by using PIO_SODR and PIO_CODR. It requires two successive write operations into two
different registers. To overcome this, the PIO Controller offers a direct control of PIO outputs
by single write access to PIO_ODSR. Only bits unmasked by the Output Write Status Register
(PIO_OWSR) are written. The mask bits in PIO_OWSR are set by writing to the Output Write Enable
Register (PIO_OWER) and cleared by writing to the Output Write Disable Register (PIO_OWDR).
After reset, the synchronous data output is disabled on all the I/O lines as PIO_OWSR resets at 0x0.
32.5.6. Multi-Drive Control (Open Drain)
Each I/O can be independently programmed in open drain by using the multi-drive feature. This
feature permits several drivers to be connected on the I/O line which is driven low only by
each device. An external pullup resistor (or enabling of the internal one) is generally required to
guarantee a high level on the line.
The multi-drive feature is controlled by the Multi-driver Enable Register (PIO_MDER) and the
Multi-driver Disable Register (PIO_MDDR). The multi-drive can be selected whether the I/O line
is controlled by the PIO Controller or assigned to a peripheral function. The Multi-driver Status
Register (PIO_MDSR) indicates the pins that are configured to support external drivers.
After reset, the multi-drive feature is disabled on all pins, i.e., PIO_MDSR resets at value 0x0.
32.5.7. Output Line Timings
The following figure shows how the outputs are driven either by writing PIO_SODR or PIO_CODR,
or by directly writing PIO_ODSR. This last case is valid only if the corresponding bit in PIO_OWSR is
set. The Output Line Timings figure also shows when the feedback in the Pin Data Status Register
(PIO_PDSR) is available.

----- datasheet p328 -----
[[page 328]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 328
Figure 32-3. Output Line Timings
2 cycles
APB Access
2 cycles
APB Access
Peripheral clock
Write PIO_SODR
Write PIO_ODSR at 1
PIO_ODSR
PIO_PDSR
Write PIO_CODR
Write PIO_ODSR at 0
32.5.8. Inputs
The level on each I/O line can be read through PIO_PDSR. This register indicates the level of the I/O
lines regardless of their configuration, whether uniquely as an input, or driven by the PIO Controller,
or driven by a peripheral.
Reading the I/O line levels requires the clock of the PIO Controller to be enabled, otherwise
PIO_PDSR reads the levels present on the I/O line at the time the clock was disabled.
32.5.9. Input Glitch and Debouncing Filters
Optional input glitch and debouncing filters are independently programmable on each I/O line.
The glitch filter can filter a glitch with a duration of less than 1/2 peripheral clock and the
debouncing filter can filter a pulse of less than 1/2 period of a programmable divided slow clock.
The selection between glitch filtering or debounce filtering is done by writing in the PIO Input
Filter Slow Clock Disable Register (PIO_IFSCDR) and the PIO Input Filter Slow Clock Enable Register
(PIO_IFSCER). Writing PIO_IFSCDR and PIO_IFSCER, respectively, sets and clears bits in the Input Filter
Slow Clock Status Register (PIO_IFSCSR).
The current selection status can be checked by reading the PIO_IFSCSR.
• If PIO_IFSCSR[i] = 0: The glitch filter can filter a glitch with a duration of less than 1/2 Host clock
period.
• If PIO_IFSCSR[i] = 1: The debouncing filter can filter a pulse with a duration of less than 1/2
programmable divided slow clock period.
For the debouncing filter, the period of the divided slow clock is defined by writing in the DIV field of
the Slow Clock Divider Debouncing Register (PIO_SCDR):
tdiv_slck = ((DIV + 1) × 2) × tslck
When the glitch or debouncing filter is enabled, a glitch or pulse with a duration of less than 1/2
selected clock cycle (selected clock represents peripheral clock or divided slow clock depending on
PIO_IFSCDR and PIO_IFSCER programming) is automatically rejected, while a pulse with a duration
of one selected clock (peripheral clock or divided slow clock) cycle or more is accepted. For pulse
durations between 1/2 selected clock cycle and one selected clock cycle, the pulse may or may not
be taken into account, depending on the precise timing of its occurrence. Thus for a pulse to be
visible, it must exceed one selected clock cycle, whereas for a glitch to be reliably filtered out, its
duration must not exceed 1/2 selected clock cycle.
The filters also introduce some latencies, illustrated in the following two figures.

----- datasheet p329 -----
[[page 329]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 329
The glitch filters are controlled by the Input Filter Enable Register (PIO_IFER), the Input Filter Disable
Register (PIO_IFDR) and the Input Filter Status Register (PIO_IFSR). Writing PIO_IFER and PIO_IFDR
respectively sets and clears bits in PIO_IFSR. This last register enables the glitch filter on the I/O lines.
When the glitch and/or debouncing filter is enabled, it does not modify the behavior of the inputs
on the peripherals. It acts only on the value read in PIO_PDSR and on the input change interrupt
detection. The glitch and debouncing filters require that the peripheral clock is enabled.
Figure 32-4. Input Glitch Filter Timing
Peripheral clcok
Pin Level
PIO_PDSR
if PIO_IFSR = 0
PIO_PDSR
if PIO_IFSR = 1
1 cycle 1 cycle 1 cycle
up to 1.5 cycles
2 cycles
up to 2.5 cycles
up to 2 cycles
1 cycle
1 cycle
PIO_IFCSR = 0
Figure 32-5. Input Debouncing Filter Timing
Divided Slow Clock
(div_slck)
Pin Level
PIO_PDSR
if PIO_IFSR = 0
PIO_PDSR
if PIO_IFSR = 1
1 cycle tdiv_slck
up to 1.5 cycles tdiv_slck
1 cycle tdiv_slck
up to 2 cycles tperipheral clock up to 2 cycles tperipheral clock
up to 2 cycles tperipheral clockup to 2 cycles tperipheral clock
up to 1.5 cycles tdiv_slck
PIO_IFCSR = 1
32.5.10. Input Edge/Level Interrupt
The PIO Controller can be programmed to generate an interrupt when it detects an edge or a level
on an I/O line. The Input Edge/Level interrupt is controlled by writing the Interrupt Enable Register
(PIO_IER) and the Interrupt Disable Register (PIO_IDR), which enable and disable the input change
interrupt respectively by setting and clearing the corresponding bit in the Interrupt Mask Register
(PIO_IMR). As input change detection is possible only by comparing two successive samplings of the
input of the I/O line, the peripheral clock must be enabled. The Input Change interrupt is available
regardless of the configuration of the I/O line, i.e., configured as an input only, controlled by the PIO
Controller or assigned to a peripheral function.
By default, the interrupt can be generated at any time an edge is detected on the input.
Some additional interrupt modes can be enabled/disabled by writing in the Additional Interrupt
Modes Enable Register (PIO_AIMER) and Additional Interrupt Modes Disable Register (PIO_AIMDR).
The current state of this selection can be read through the Additional Interrupt Modes Mask Register
(PIO_AIMMR).
These additional modes are:

----- datasheet p330 -----
[[page 330]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 330
• Rising edge detection
• Falling edge detection
• Low-level detection
• High-level detection
In order to select an additional interrupt mode:
• The type of event detection (edge or level) must be selected by writing in the Edge Select
Register (PIO_ESR) and Level Select Register (PIO_LSR) which select, respectively, the edge and
level detection. The current status of this selection is accessible through the Edge/Level Status
Register (PIO_ELSR).
• The polarity of the event detection (rising/falling edge or high/low-level) must be selected by
writing in the Falling Edge/Low-Level Select Register (PIO_FELLSR) and Rising Edge/High-Level
Select Register (PIO_REHLSR) which allow to select falling or rising edge (if edge is selected in
PIO_ELSR) edge or high- or low-level detection (if level is selected in PIO_ELSR). The current status
of this selection is accessible through the Fall/Rise - Low/High Status Register (PIO_FRLHSR).
When an input edge or level is detected on an I/O line, the corresponding bit in the Interrupt Status
Register (PIO_ISR) is set. If the corresponding bit in PIO_IMR is set, the PIO Controller interrupt line
is asserted. The interrupt signals of the channels are ORed-wired together to generate a single
interrupt signal to the interrupt controller.
When the software reads PIO_ISR, all the interrupts are automatically cleared. This signifies that
all the interrupts that are pending when PIO_ISR is read must be handled. When an Interrupt is
enabled on a “level”, the interrupt is generated as long as the interrupt source is not cleared, even if
some read accesses in PIO_ISR are performed.
Figure 32-6. Event Detector on Input Lines (Figure Represents Line 0)
Event Detector
0
1
0
1
1
0
0
1
Edge
Detector
Falling Edge
Detector
Rising Edge
Detector
PIO_FELLSR[0]
PIO_FRLHSR[0]
PIO_REHLSR[0]
Low Level
Detector
High Level
Detector
PIO_ESR[0]
PIO_ELSR[0]
PIO_LSR[0]
PIO_AIMDR[0]
PIO_AIMMR[0]
PIO_AIMER[0]
Event detection on line 0
Resynchronized input on line 0
Example of interrupt generation on following lines:
• Rising edge on PIO line 0
• Falling edge on PIO line 1
• Rising edge on PIO line 2
• Low-level on PIO line 3
• High-level on PIO line 4
• High-level on PIO line 5

----- datasheet p331 -----
[[page 331]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 331
• Falling edge on PIO line 6
• Rising edge on PIO line 7
• Any edge on the other lines
The following table provides the required configuration for this example.
Table 32-2. Configuration for Example Interrupt Generation
Configuration Description
Interrupt Mode All the interrupt sources are enabled by writing 32’hFFFF_FFFF in PIO_IER.
Then the additional Interrupt mode is enabled for lines 0 to 7 by writing 32’h0000_00FF in
PIO_AIMER.
Edge or Level Detection Lines 3, 4 and 5 are configured in level detection by writing 32’h0000_0038 in PIO_LSR.
The other lines are configured in edge detection by default, if they have not been previously
configured. Otherwise, lines 0, 1, 2, 6 and 7 must be configured in edge detection by writing
32’h0000_00C7 in PIO_ESR.
Falling/Rising Edge
or Low/High-Level
Detection
Lines 0, 2, 4, 5 and 7 are configured in rising edge or high-level detection by writing 32’h0000_00B5
in PIO_REHLSR.
The other lines are configured in falling edge or low-level detection by default if they have not
been previously configured. Otherwise, lines 1, 3 and 6 must be configured in falling edge/low-level
detection by writing 32’h0000_004A in PIO_FELLSR.
Figure 32-7. Input Change Interrupt Timings When No Additional Interrupt Modes
Peripheral clock
Pin Level
Read PIO_ISR APB Access
PIO_ISR
APB Access
32.5.11. I/O Lines Lock
When an I/O line is controlled by a peripheral (particularly the Pulse-Width Modulation (PWM)
Controller), it can become locked by the action of this peripheral through an input of the PIO
Controller. When an I/O line is locked, the write of the corresponding bit in the PIO_PER, PIO_PDR,
PIO_MDER, PIO_MDDR, PIO_PUDR, PIO_PUER, PIO_ABCDSR0 and PIO_ABCDSR1 is discarded to lock
its configuration. The user can know at any time which I/O line is locked by reading the PIO Lock
Status Register (PIO_LOCKSR). Once an I/O line is locked, the only way to unlock it is to apply a
hardware reset to the PIO Controller.
32.5.12. Programmable I/O Drive
It is possible to configure the I/O drive for pads . Refer to the section “Electrical Characteristics”.
32.5.13. Programmable Schmitt Trigger
It is possible to configure each input for the Schmitt trigger. By default the Schmitt trigger is active.
Disabling the Schmitt trigger is requested when using the QTouch® Library.
32.5.14. Parallel Capture Mode
32.5.14.1. Overview
The PIO Controller integrates an interface able to read data from a CMOS digital image sensor,
a high-speed parallel ADC, a DSP synchronous port in Synchronous mode, etc. For better

----- datasheet p332 -----
[[page 332]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 332
understanding and to ease reading, the following description uses an example with a CMOS digital
image sensor.
32.5.14.2. Functional Description
The CMOS digital image sensor provides a sensor clock, an 8-bit data synchronous with the sensor
clock and two data enables which are also synchronous with the sensor clock.
Figure 32-8. PIO Controller Connection with CMOS Digital Image Sensor
PIO Controller
Parallel Capture
Mode CMOS Digital
Image Sensor
DMA
Data
Events
PIODCCLK
PIODC[7:0]
PIODCEN1
PIODCEN2
PCLK
DATA[7:0]
VSYNC
HSYNC
Figure 32-9. PIO Controller Connection with CMOS Digital Image Sensor
PIO Controller
Parallel Capture
Mode CMOS Digital
Image Sensor
PDC
Data
Status
PIODCCLK
PIODC[7:0]
PIODCEN1
PIODCEN2
PCLK
DATA[7:0]
VSYNC
HSYNC
Events
As soon as the Parallel Capture mode is enabled by writing a one to the PCEN bit in PIO_PCMR, the
I/O lines connected to the sensor clock (PIODCCLK), the sensor data (PIODC[7:0]) and the sensor
data enable signals (PIODCEN1 and PIODCEN2) are configured automatically as inputs. To know
which I/O lines are associated with the sensor clock, the sensor data and the sensor data enable
signals, refer to the I/O multiplexing table(s) in the section “Package and Pinout”.
Once enabled, the Parallel Capture mode samples the data at rising edge of the sensor clock and
resynchronizes it with the peripheral clock domain.
The size of the data which can be read in PIO_PCRHR can be programmed using the DSIZE field in
PIO_PCMR. If this data size is larger than 8 bits, then the Parallel Capture mode samples several
sensor data to form a concatenated data of size defined by DSIZE. Then this data is stored in
PIO_PCRHR and the flag DRDY is set to one in PIO_PCISR.
The Parallel Capture mode can be associated with a reception channel of the DMA Controller.
This performs reception transfer from Parallel Capture mode to a memory buffer without any
intervention from the CPU.
The Parallel Capture mode can be associated with a reception channel of the Peripheral DMA
Controller (PDC). This performs reception transfer from Parallel Capture mode to a memory buffer

----- datasheet p333 -----
[[page 333]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 333
without any intervention from the CPU. Transfer status signals from PDC are available in PIO_PCISR
through the flags ENDRX and RXBUFF.
The Parallel Capture mode can take into account the sensor data enable signals or not. If the bit
ALWYS is set to zero in PIO_PCMR, the Parallel Capture mode samples the sensor data at the rising
edge of the sensor clock only if both data enable signals are active (at one). If the bit ALWYS is set
to one, the Parallel Capture mode samples the sensor data at the rising edge of the sensor clock
whichever the data enable signals are.
The Parallel Capture mode can sample the sensor data only one time out of two. This is particularly
useful when the user wants only to sample the luminance Y of a CMOS digital image sensor which
outputs a YUV422 data stream. If the HALFS bit is set to zero in PIO_PCMR, the Parallel Capture
mode samples the sensor data in the conditions described above. If the HALFS bit is set to one in
PIO_PCMR, the Parallel Capture mode samples the sensor data in the conditions described above,
but only one time out of two. Depending on the FRSTS bit in PIO_PCMR, the sensor can either
sample the even or odd sensor data. If sensor data are numbered in the order that they are
received with an index from zero to n, if FRSTS equals zero then only data with an even index
are sampled. If FRSTS equals one, then only data with an odd index are sampled. If data is ready
in PIO_PCRHR and it is not read before a new data is stored in PIO_PCRHR, then an overrun
error occurs. The previous data is lost and the OVRE flag in PIO_PCISR is set to one. This flag is
automatically reset when PIO_PCISR is read (reset after read).
The flags DRDY and OVRE can be a source of the PIO interrupt.
The flags DRDY, OVRE, ENDRX and RXBUFF can be a source of the PIO interrupt.
Figure 32-10. Parallel Capture Mode Waveforms (DSIZE = 2, ALWYS = 0, HALFS = 0)
0x23 0x34 0x450x12 0x56 0x67 0x78 0x89
0x5645_3423
0x01
PIODCLK
PIODC[7:0]
PIODCEN1
PIODCEN2
DRDY (PIO_PCISR)
RDATA (PIO_PCRHR)
Read of  PIO_PCISR
MCK

----- datasheet p334 -----
[[page 334]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 334
Figure 32-11. Parallel Capture Mode Waveforms (DSIZE = 2, ALWYS = 1, HALFS = 0)
0x23 0x34 0x450x12 0x56 0x67 0x78 0x89
0x3423_1201
0x01
0x7867_5645
PIODCLK
PIODC[7:0]
PIODCEN1
PIODCEN2
DRDY (PIO_PCISR)
RDATA (PIO_PCRHR)
Read of  PIO_PCISR
MCK
Figure 32-12. Parallel Capture Mode Waveforms (DSIZE = 2, ALWYS = 0, HALFS = 1, FRSTS = 0)
0x23 0x34 0x450x12 0x56 0x67 0x78 0x89
0x6745_2301
PIODCLK
PIODC[7:0]
PIODCEN1
PIODCEN2
DRDY (PIO_PCISR)
RDATA (PIO_PCRHR)
0x01
Read of  PIO_PCISR
MCK
Figure 32-13. Parallel Capture Mode Waveforms (DSIZE = 2, ALWYS = 0, HALFS = 1, FRSTS = 1)
0x23 0x34 0x450x12 0x56 0x67 0x78 0x89
0x7856_3412
0x01
PIODCLK
PIODC[7:0]
PIODCEN1
PIODCEN2
DRDY (PIO_PCISR)
RDATA (PIO_PCRHR)
Read of  PIO_PCISR
MCK
32.5.14.3. Restrictions
• Configuration fields DSIZE, ALWYS, HALFS and FRSTS in PIO_PCMR can be changed ONLY if the
Parallel Capture mode is disabled at this time (PCEN = 0 in PIO_PCMR).

----- datasheet p335 -----
[[page 335]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 335
• The frequency of peripheral clock must be strictly superior to two times the frequency of the
clock of the device which generates the parallel data.
32.5.14.4. Programming Sequence
32.5.14.4.1. Without DMA
1. Write PIO_PCIDR and PIO_PCIER in order to configure the Parallel Capture mode interrupt mask.
2. Write PIO_PCMR to set the fields DSIZE, ALWYS, HALFS and FRSTS in order to configure the
Parallel Capture mode WITHOUT enabling the Parallel Capture mode.
3. Write PIO_PCMR to set the PCEN bit to one in order to enable the Parallel Capture mode
WITHOUT changing the previous configuration.
4. Wait for a data ready by polling the DRDY flag in PIO_PCISR or by waiting for the corresponding
interrupt.
5. Check OVRE flag in PIO_PCISR.
6. Read the data in PIO_PCRHR.
7. If new data are expected, go to step 4.
8. Write PIO_PCMR to set the PCEN bit to zero in order to disable the Parallel Capture mode
WITHOUT changing the previous configuration.
32.5.14.4.2. With DMA
1. Write PIO_PCIDR and PIO_PCIER in order to configure the Parallel Capture mode interrupt mask.
2. Configure DMA transfer in DMA registers.
3. Write PIO_PCMR to set the fields DSIZE, ALWYS, HALFS and FRSTS in order to configure the
Parallel Capture mode WITHOUT enabling the Parallel Capture mode.
4. Write PIO_PCMR to set PCEN bit to one in order to enable the Parallel Capture mode WITHOUT
changing the previous configuration.
5. Wait for the DMA status flag to indicate that the buffer transfer is complete.
6. Check OVRE flag in PIO_PCISR.
7. If a new buffer transfer is expected, go to step 5.
8. Write PIO_PCMR to set the PCEN bit to zero in order to disable the Parallel Capture mode
WITHOUT changing the previous configuration.
32.5.15. I/O Lines Programming Example
The programming example shown in the following table is used to obtain the following
configuration:
• 4-bit output port on I/O lines 0 to 3 (should be written in a single write operation), open-drain,
with pullup resistor
• Four output signals on I/O lines 4 to 7 (to drive LEDs for example), driven high and low, no pullup
resistor, no pulldown resistor
• Four input signals on I/O lines 8 to 11 (to read push-button states for example), with pullup
resistors, glitch filters and input change interrupts
• Four input signals on I/O line 12 to 15 to read an external device status (polled, thus no input
change interrupt), no pullup resistor, no glitch filter
• I/O lines 16 to 19 assigned to peripheral A functions with pullup resistor
• I/O lines 20 to 23 assigned to peripheral B functions with pulldown resistor
• I/O lines 24 to 27 assigned to peripheral C with input change interrupt, no pullup resistor and no
pulldown resistor

----- datasheet p336 -----
[[page 336]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 336
• I/O lines 28 to 31 assigned to peripheral D, no pullup resistor and no pulldown resistor
Table 32-3. Programming Example
Register Value to be Written
PIO_PER 0x0000_FFFF
PIO_PDR 0xFFFF_0000
PIO_OER 0x0000_00FF
PIO_ODR 0xFFFF_FF00
PIO_IFER 0x0000_0F00
PIO_IFDR 0xFFFF_F0FF
PIO_SODR 0x0000_0000
PIO_CODR 0x0FFF_FFFF
PIO_IER 0x0F00_0F00
PIO_IDR 0xF0FF_F0FF
PIO_MDER 0x0000_000F
PIO_MDDR 0xFFFF_FFF0
PIO_PUDR 0xFFF0_00F0
PIO_PUER 0x000F_FF0F
PIO_PPDDR 0xFF0F_FFFF
PIO_PPDER 0x00F0_0000
PIO_ABCDSR0 0xF0F0_0000
PIO_ABCDSR1 0xFF00_0000
PIO_OWER 0x0000_000F
PIO_OWDR 0x0FFF_FFF0
32.5.16. Register Write Protection
To prevent any single software error from corrupting PIO behavior, certain registers in the address
space can be write-protected by setting the WPEN bit in the PIO Write Protection Mode Register
(PIO_WPMR).
If a write access to a write-protected register is detected, the WPVS flag in the PIO Write Protection
Status Register (PIO_WPSR) is set and the field WPVSRC indicates the register in which the write
access has been attempted.
The WPVS bit is automatically cleared after reading the PIO_WPSR.
The following registers can be write-protected:
• PIO Enable Register
• PIO Disable Register
• PIO Output Enable Register
• PIO Output Disable Register
• PIO Input Filter Enable Register
• PIO Input Filter Disable Register
• PIO Multi-driver Enable Register
• PIO Multi-driver Disable Register
• PIO Pull-Up Disable Register
• PIO Pull-Up Enable Register
• PIO Peripheral ABCD Select Register 1

----- datasheet p337 -----
[[page 337]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 337
• PIO Peripheral ABCD Select Register 2
• PIO Output Write Enable Register
• PIO Output Write Disable Register
• PIO Pad Pull-Down Disable Register
• PIO Pad Pull-Down Enable Register
• PIO Parallel Capture Mode Register

----- datasheet p338 -----
[[page 338]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 338
32.6. Register Summary
Each I/O line controlled by the PIO Controller is associated with a bit in each of the PIO Controller
User Interface registers. Each register is 32 bits wide. If a parallel I/O line is not defined, writing to
the corresponding bits has no effect. Undefined bits read zero. If the I/O line is not multiplexed
with any peripheral, the I/O line is controlled by the PIO Controller and PIO_PSR returns one
systematically.
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x00 PIO_PER
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x04 PIO_PDR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x08 PIO_PSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x0C
...
0x0F
Reserved                  
0x10 PIO_OER
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x14 PIO_ODR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x18 PIO_OSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x1C
...
0x1F
Reserved                  
0x20 PIO_IFER
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x24 PIO_IFDR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x28 PIO_IFSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x2C
...
0x2F
Reserved                  
0x30 PIO_SODR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x34 PIO_CODR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24

----- datasheet p339 -----
[[page 339]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 339
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x38 PIO_ODSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x3C PIO_PDSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x40 PIO_IER
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x44 PIO_IDR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x48 PIO_IMR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x4C PIO_ISR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x50 PIO_MDER
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x54 PIO_MDDR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x58 PIO_MDSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x5C
...
0x5F
Reserved                  
0x60 PIO_PUDR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x64 PIO_PUER
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x68 PIO_PUSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x6C
...
0x6F
Reserved                  
0x70 PIO_ABCDSR0
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24

----- datasheet p340 -----
[[page 340]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 340
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x74 PIO_ABCDSR1
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x78
...
0x7F
Reserved                  
0x80 PIO_IFSCDR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x84 PIO_IFSCER
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x88 PIO_IFSCSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x8C PIO_SCDR
7:0 DIV[7:0]
15:8     DIV[13:8]
23:16                
31:24                
0x90 PIO_PPDDR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x94 PIO_PPDER
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x98 PIO_PPDSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0x9C
...
0x9F
Reserved                  
0xA0 PIO_OWER
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xA4 PIO_OWDR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xA8 PIO_OWSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xAC
...
0xAF
Reserved                  
0xB0 PIO_AIMER
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24

----- datasheet p341 -----
[[page 341]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 341
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0xB4 PIO_AIMDR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xB8 PIO_AIMMR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xBC
...
0xBF
Reserved                  
0xC0 PIO_ESR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xC4 PIO_LSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xC8 PIO_ELSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xCC
...
0xCF
Reserved                  
0xD0 PIO_FELLSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xD4 PIO_REHLSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xD8 PIO_FRLHSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xDC
...
0xDF
Reserved                  
0xE0 PIO_LOCKSR
7:0 P7 P6 P5 P4 P3 P2 P1 P0
15:8 P15 P14 P13 P12 P11 P10 P9 P8
23:16 P23 P22 P21 P20 P19 P18 P17 P16
31:24 P31 P30 P29 P28 P27 P26 P25 P24
0xE4 PIO_WPMR
7:0               WPEN
15:8 WPKEY[7:0]
23:16 WPKEY[15:8]
31:24 WPKEY[23:16]
0xE8 PIO_WPSR
7:0               WPVS
15:8 WPVSRC[7:0]
23:16 WPVSRC[15:8]
31:24                
0xEC
...
0xFF
Reserved                  
0x0100 PIO_SCHMITT
7:0 SCHMITT7 SCHMITT6 SCHMITT5 SCHMITT4 SCHMITT3 SCHMITT2 SCHMITT1 SCHMITT0
15:8 SCHMITT15 SCHMITT14 SCHMITT13 SCHMITT12 SCHMITT11 SCHMITT10 SCHMITT9 SCHMITT8
23:16 SCHMITT23 SCHMITT22 SCHMITT21 SCHMITT20 SCHMITT19 SCHMITT18 SCHMITT17 SCHMITT16
31:24 SCHMITT31 SCHMITT30 SCHMITT29 SCHMITT28 SCHMITT27 SCHMITT26 SCHMITT25 SCHMITT24

----- datasheet p342 -----
[[page 342]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 342
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x0104
...
0x0117
Reserved                  
0x0118 PIO_DRIVER
7:0 LINE7 LINE6 LINE5 LINE4 LINE3 LINE2 LINE1 LINE0
15:8 LINE15 LINE14 LINE13 LINE12 LINE11 LINE10 LINE9 LINE8
23:16 LINE23 LINE22 LINE21 LINE20 LINE19 LINE18 LINE17 LINE16
31:24 LINE31 LINE30 LINE29 LINE28 LINE27 LINE26 LINE25 LINE24
0x011C
...
0x014F
Reserved                  
0x0150 PIO_PCMR
7:0     DSIZE[1:0]       PCEN
15:8         FRSTS HALFS ALWYS  
23:16                
31:24                
0x0154 PIO_PCIER
7:0         RXBUFF ENDRX OVRE DRDY
15:8                
23:16                
31:24                
0x0158 PIO_PCIDR
7:0         RXBUFF ENDRX OVRE DRDY
15:8                
23:16                
31:24                
0x015C PIO_PCIMR
7:0         RXBUFF ENDRX OVRE DRDY
15:8                
23:16                
31:24                
0x0160 PIO_PCISR
7:0             OVRE DRDY
15:8                
23:16                
31:24                
0x0164 PIO_PCRHR
7:0 RDATA[7:0]
15:8 RDATA[15:8]
23:16 RDATA[23:16]
31:24 RDATA[31:24]

----- datasheet p343 -----
[[page 343]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 343
32.6.1. PIO Enable Register
Name:  PIO_PER
Offset:  0x0000
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Enable
Value Description
0 No effect.
1 Enables the PIO to control the corresponding pin (disables peripheral control of the pin).

----- datasheet p344 -----
[[page 344]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 344
32.6.2. PIO Disable Register
Name:  PIO_PDR
Offset:  0x0004
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Disable
Value Description
0 No effect.
1 Disables the PIO from controlling the corresponding pin (enables peripheral control of the pin).

----- datasheet p345 -----
[[page 345]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 345
32.6.3. PIO Status Register
Name:  PIO_PSR
Offset:  0x0008
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Status
Value Description
0 PIO is inactive on the corresponding I/O line (peripheral is active).
1 PIO is active on the corresponding I/O line (peripheral is inactive).

----- datasheet p346 -----
[[page 346]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 346
32.6.4. PIO Output Enable Register
Name:  PIO_OER
Offset:  0x0010
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Output Enable
Value Description
0 No effect.
1 Enables the output on the I/O line.

----- datasheet p347 -----
[[page 347]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 347
32.6.5. PIO Output Disable Register
Name:  PIO_ODR
Offset:  0x0014
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Output Disable
Value Description
0 No effect.
1 Disables the output on the I/O line.

----- datasheet p348 -----
[[page 348]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 348
32.6.6. PIO Output Status Register
Name:  PIO_OSR
Offset:  0x0018
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Output Status
Value Description
0 The I/O line is a pure input.
1 The I/O line is enabled in output.

----- datasheet p349 -----
[[page 349]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 349
32.6.7. PIO Input Filter Enable Register
Name:  PIO_IFER
Offset:  0x0020
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Input Filter Enable
Value Description
0 No effect.
1 Enables the input glitch filter on the I/O line.

----- datasheet p350 -----
[[page 350]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 350
32.6.8. PIO Input Filter Disable Register
Name:  PIO_IFDR
Offset:  0x0024
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Input Filter Disable
Value Description
0 No effect.
1 Disables the input glitch filter on the I/O line.

----- datasheet p351 -----
[[page 351]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 351
32.6.9. PIO Input Filter Status Register
Name:  PIO_IFSR
Offset:  0x0028
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Input Filter Status
Value Description
0 The input glitch filter is disabled on the I/O line.
1 The input glitch filter is enabled on the I/O line.

----- datasheet p352 -----
[[page 352]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 352
32.6.10. PIO Set Output Data Register
Name:  PIO_SODR
Offset:  0x0030
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Set Output Data
Value Description
0 No effect.
1 Sets the data to be driven on the I/O line.

----- datasheet p353 -----
[[page 353]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 353
32.6.11. PIO Clear Output Data Register
Name:  PIO_CODR
Offset:  0x0034
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Clear Output Data
Value Description
0 No effect.
1 Clears the data to be driven on the I/O line.

----- datasheet p354 -----
[[page 354]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 354
32.6.12. PIO Output Data Status Register
Name:  PIO_ODSR
Offset:  0x0038
Property:  Read-only
or Read/Write
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access   
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access   
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Output Data Status
Value Description
0 The data to be driven on the I/O line is 0.
1 The data to be driven on the I/O line is 1.

----- datasheet p355 -----
[[page 355]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 355
32.6.13. PIO Pin Data Status Register
Name:  PIO_PDSR
Offset:  0x003C
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Output Data Status
Value Description
0 The I/O line is at level 0.
1 The I/O line is at level 1.

----- datasheet p356 -----
[[page 356]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 356
32.6.14. PIO Interrupt Enable Register
Name:  PIO_IER
Offset:  0x0040
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Input Change Interrupt Enable
Value Description
0 No effect.
1 Enables the input change interrupt on the I/O line.

----- datasheet p357 -----
[[page 357]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 357
32.6.15. PIO Interrupt Disable Register
Name:  PIO_IDR
Offset:  0x0044
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Input Change Interrupt Disable
Value Description
0 No effect.
1 Disables the input change interrupt on the I/O line.

----- datasheet p358 -----
[[page 358]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 358
32.6.16. PIO Interrupt Mask Register
Name:  PIO_IMR
Offset:  0x0048
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Input Change Interrupt Mask
Value Description
0 Input change interrupt is disabled on the I/O line.
1 Input change interrupt is enabled on the I/O line.

----- datasheet p359 -----
[[page 359]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 359
32.6.17. PIO Interrupt Status Register
Name:  PIO_ISR
Offset:  0x004C
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Input Change Interrupt Status
Value Description
0 No input change has been detected on the I/O line since PIO_ISR was last read or since reset.
1 At least one input change has been detected on the I/O line since PIO_ISR was last read or since reset.

----- datasheet p360 -----
[[page 360]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 360
32.6.18. PIO Multi-driver Enable Register
Name:  PIO_MDER
Offset:  0x0050
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Multi-drive Enable
Value Description
0 No effect.
1 Enables multi-drive on the I/O line.

----- datasheet p361 -----
[[page 361]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 361
32.6.19. PIO Multi-driver Disable Register
Name:  PIO_MDDR
Offset:  0x0054
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Multi-drive Disable
Value Description
0 No effect.
1 Disables multi-drive on the I/O line.

----- datasheet p362 -----
[[page 362]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 362
32.6.20. PIO Multi-driver Status Register
Name:  PIO_MDSR
Offset:  0x0058
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Multi-drive Status
Value Description
0 The multi-drive is disabled on the I/O line. The pin is driven at high- and low-level.
1 The multi-drive is enabled on the I/O line. The pin is driven at low-level only.

----- datasheet p363 -----
[[page 363]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 363
32.6.21. PIO Pull-Up Disable Register
Name:  PIO_PUDR
Offset:  0x0060
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Pull-Up Disable
Value Description
0 No effect.
1 Disables the pullup resistor on the I/O line.

----- datasheet p364 -----
[[page 364]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 364
32.6.22. PIO Pull-Up Enable Register
Name:  PIO_PUER
Offset:  0x0064
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Pull-Up Enable
Value Description
0 No effect.
1 Enables the pullup resistor on the I/O line.

----- datasheet p365 -----
[[page 365]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 365
32.6.23. PIO Pull-Up Status Register
Name:  PIO_PUSR
Offset:  0x0068
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Pull-Up Status
Value Description
0 Pullup resistor is enabled on the I/O line.
1 Pullup resistor is disabled on the I/O line.

----- datasheet p366 -----
[[page 366]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 366
32.6.24. PIO Peripheral ABCD Select Register 0
Name:  PIO_ABCDSR0
Offset:  0x0070
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Peripheral Select
If the same bit is set to '0' in PIO_ABCDSR1:
0: Assigns the I/O line to the Peripheral A function.
1: Assigns the I/O line to the Peripheral B function.
If the same bit is set to '1' in PIO_ABCDSR1:
0: Assigns the I/O line to the Peripheral C function.
1: Assigns the I/O line to the Peripheral D function.

----- datasheet p367 -----
[[page 367]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 367
32.6.25. PIO Peripheral ABCD Select Register 1
Name:  PIO_ABCDSR1
Offset:  0x0074
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Peripheral Select
If the same bit is set to '0' in PIO_ABCDSR0:
0: Assigns the I/O line to the Peripheral A function.
1: Assigns the I/O line to the Peripheral C function.
If the same bit is set to '1' in PIO_ABCDSR0:
0: Assigns the I/O line to the Peripheral B function.
1: Assigns the I/O line to the Peripheral D function.

----- datasheet p368 -----
[[page 368]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 368
32.6.26. PIO Input Filter Slow Clock Disable Register
Name:  PIO_IFSCDR
Offset:  0x0080
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Peripheral Clock Glitch Filtering Select
Value Description
0 No effect.
1 The glitch filter is able to filter glitches with a duration < tperipheral clock/2.

----- datasheet p369 -----
[[page 369]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 369
32.6.27. PIO Input Filter Slow Clock Enable Register
Name:  PIO_IFSCER
Offset:  0x0084
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Slow Clock Debouncing Filtering Select
Value Description
0 No effect.
1 The debouncing filter is able to filter pulses with a duration < tdiv_slck/2.

----- datasheet p370 -----
[[page 370]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 370
32.6.28. PIO Input Filter Slow Clock Status Register
Name:  PIO_IFSCSR
Offset:  0x0088
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Glitch or Debouncing Filter Selection Status
Value Description
0 The glitch filter is able to filter glitches with a duration < tperipheral clock/2.
1 The debouncing filter is able to filter pulses with a duration < tdiv_slck/2.

----- datasheet p371 -----
[[page 371]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 371
32.6.29. PIO Slow Clock Divider Debouncing Register
Name:  PIO_SCDR
Offset:  0x008C
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
      DIV[13:8]  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  DIV[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 13:0 – DIV[13:0] Slow Clock Divider Selection for Debouncing
tdiv_slck = ((DIV + 1) × 2) × tslck

----- datasheet p372 -----
[[page 372]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 372
32.6.30. PIO Pad Pull-Down Disable Register
Name:  PIO_PPDDR
Offset:  0x0090
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Pull-Down Disable
Value Description
0 No effect.
1 Disables the pull-down resistor on the I/O line.

----- datasheet p373 -----
[[page 373]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 373
32.6.31. PIO Pad Pull-Down Enable Register
Name:  PIO_PPDER
Offset:  0x0094
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Pull-Down Enable
Value Description
0 No effect.
1 Enables the pull-down resistor on the I/O line.

----- datasheet p374 -----
[[page 374]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 374
32.6.32. PIO Pad Pull-Down Status Register
Name:  PIO_PPDSR
Offset:  0x0098
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Pull-Down Status
Value Description
0 Pull-down resistor is enabled on the I/O line.
1 Pull-down resistor is disabled on the I/O line.

----- datasheet p375 -----
[[page 375]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 375
32.6.33. PIO Output Write Enable Register
Name:  PIO_OWER
Offset:  0x00A0
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Output Write Enable
Value Description
0 No effect.
1 Enables writing PIO_ODSR for the I/O line.

----- datasheet p376 -----
[[page 376]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 376
32.6.34. PIO Output Write Disable Register
Name:  PIO_OWDR
Offset:  0x00A4
Property:  Write-only
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Output Write Disable
Value Description
0 No effect.
1 Disables writing PIO_ODSR for the I/O line.

----- datasheet p377 -----
[[page 377]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 377
32.6.35. PIO Output Write Status Register
Name:  PIO_OWSR
Offset:  0x00A8
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Output Write Status
Value Description
0 Writing PIO_ODSR does not affect the I/O line.
1 Writing PIO_ODSR affects the I/O line.

----- datasheet p378 -----
[[page 378]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 378
32.6.36. PIO Additional Interrupt Modes Enable Register
Name:  PIO_AIMER
Offset:  0x00B0
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Additional Interrupt Modes Enable
Value Description
0 No effect.
1 The interrupt source is the event described in PIO_ELSR and PIO_FRLHSR.

----- datasheet p379 -----
[[page 379]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 379
32.6.37. PIO Additional Interrupt Modes Disable Register
Name:  PIO_AIMDR
Offset:  0x00B4
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Additional Interrupt Modes Disable
Value Description
0 No effect.
1 The Interrupt mode is set to the default Interrupt mode (Both-edge Detection).

----- datasheet p380 -----
[[page 380]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 380
32.6.38. PIO Additional Interrupt Modes Mask Register
Name:  PIO_AIMMR
Offset:  0x00B8
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO I/O Line Index
Selects the I/O event type triggering an interrupt.
Value Description
0 The interrupt source is a both-edge detection event.
1 The interrupt source is described by the registers PIO_ELSR and PIO_FRLHSR.

----- datasheet p381 -----
[[page 381]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 381
32.6.39. PIO Edge Select Register
Name:  PIO_ESR
Offset:  0x00C0
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Edge Interrupt Selection
Value Description
0 No effect.
1 The interrupt source is an edge-detection event.

----- datasheet p382 -----
[[page 382]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 382
32.6.40. PIO Level Select Register
Name:  PIO_LSR
Offset:  0x00C4
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Level Interrupt Selection
Value Description
0 No effect.
1 The interrupt source is a level-detection event.

----- datasheet p383 -----
[[page 383]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 383
32.6.41. PIO Edge/Level Status Register
Name:  PIO_ELSR
Offset:  0x00C8
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Edge/Level Interrupt Source Selection
Value Description
0 The interrupt source is an edge-detection event.
1 The interrupt source is a level-detection event.

----- datasheet p384 -----
[[page 384]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 384
32.6.42. PIO Falling Edge/Low-Level Select Register
Name:  PIO_FELLSR
Offset:  0x00D0
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Falling Edge/Low-Level Interrupt Selection
Value Description
0 No effect.
1 The interrupt source is set to a falling edge detection or low-level detection event, depending on PIO_ELSR.

----- datasheet p385 -----
[[page 385]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 385
32.6.43. PIO Rising Edge/High-Level Select Register
Name:  PIO_REHLSR
Offset:  0x00D4
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  W W W W W W W W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  W W W W W W W W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  W W W W W W W W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  W W W W W W W W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Rising Edge/High-Level Interrupt Selection
Value Description
0 No effect.
1 The interrupt source is set to a rising edge detection or high-level detection event, depending on PIO_ELSR.

----- datasheet p386 -----
[[page 386]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 386
32.6.44. PIO Fall/Rise - Low/High Status Register
Name:  PIO_FRLHSR
Offset:  0x00D8
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Edge/Level Interrupt Source Selection
Value Description
0 The interrupt source is a falling edge detection (if PIO_ELSR = 0) or low-level detection event (if PIO_ELSR = 1).
1 The interrupt source is a rising edge detection (if PIO_ELSR = 0) or high-level detection event (if PIO_ELSR = 1).

----- datasheet p387 -----
[[page 387]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 387
32.6.45. PIO Lock Status Register
Name:  PIO_LOCKSR
Offset:  0x00E0
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  P31 P30 P29 P28 P27 P26 P25 P24  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  P23 P22 P21 P20 P19 P18 P17 P16  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  P15 P14 P13 P12 P11 P10 P9 P8  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  P7 P6 P5 P4 P3 P2 P1 P0  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
P PIO Lock Status
Value Description
0 The I/O line is not locked.
1 The I/O line is locked.

----- datasheet p388 -----
[[page 388]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 388
32.6.46. PIO Write Protection Mode Register
Name:  PIO_WPMR
Offset:  0x00E4
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  WPKEY[23:16]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  WPKEY[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  WPKEY[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
                WPEN  
Access  R/W  
Reset  0  
Bits 31:8 – WPKEY[23:0] Write Protection Key
Value Name Description
0x50494F PASSWD Writing any other value in this field aborts the write operation of the WPEN bit.
Always reads as 0.
Bit 0 – WPEN Write Protection Enable
Refer to “Register Write Protection” for the list of registers that can be protected.
Value Description
0 Disables the write protection if WPKEY corresponds to 0x50494F (“PIO” in ASCII).
1 Enables the write protection if WPKEY corresponds to 0x50494F (“PIO” in ASCII).

----- datasheet p389 -----
[[page 389]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 389
32.6.47. PIO Write Protection Status Register
Name:  PIO_WPSR
Offset:  0x00E8
Reset:  0x00000000
Property:  Read-only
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
0 No write protection violation has occurred since the last read of the PIO_WPSR.
1 A write protection violation has occurred since the last read of the PIO_WPSR. If this violation is an
unauthorized attempt to write a protected register, the associated violation is reported into field WPVSRC.

----- datasheet p390 -----
[[page 390]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 390
32.6.48. PIO Schmitt Trigger Register
Name:  PIO_SCHMITT
Offset:  0x0100
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  SCHMITT31 SCHMITT30 SCHMITT29 SCHMITT28 SCHMITT27 SCHMITT26 SCHMITT25 SCHMITT24  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  SCHMITT23 SCHMITT22 SCHMITT21 SCHMITT20 SCHMITT19 SCHMITT18 SCHMITT17 SCHMITT16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  SCHMITT15 SCHMITT14 SCHMITT13 SCHMITT12 SCHMITT11 SCHMITT10 SCHMITT9 SCHMITT8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  SCHMITT7 SCHMITT6 SCHMITT5 SCHMITT4 SCHMITT3 SCHMITT2 SCHMITT1 SCHMITT0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
SCHMITT PIO Schmitt Trigger Control
Value Description
0 Schmitt trigger is enabled.
1 Schmitt trigger is disabled.

----- datasheet p391 -----
[[page 391]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 391
32.6.49. PIO I/O Drive Register
Name:  PIO_DRIVER
Offset:  0x0118
Property:  Read/Write
Register Reset value: 0x000000000xAAAAAAAA
Bit  31 30 29 28 27 26 25 24  
  LINE31 LINE30 LINE29 LINE28 LINE27 LINE26 LINE25 LINE24  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset   
Bit  23 22 21 20 19 18 17 16  
  LINE23 LINE22 LINE21 LINE20 LINE19 LINE18 LINE17 LINE16  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset   
Bit  15 14 13 12 11 10 9 8  
  LINE15 LINE14 LINE13 LINE12 LINE11 LINE10 LINE9 LINE8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset   
Bit  7 6 5 4 3 2 1 0  
  LINE7 LINE6 LINE5 LINE4 LINE3 LINE2 LINE1 LINE0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset   
Bits 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31 –
LINE Drive of PIO Line
Value Name Description
0 LOW_DRIVE Lowest drive
1 HIGH_DRIVE Highest drive

----- datasheet p392 -----
[[page 392]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 392
32.6.50. PIO Parallel Capture Mode Register
Name:  PIO_PCMR
Offset:  0x0150
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the WPEN bit is cleared in the PIO Write Protection Mode Register.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
          FRSTS HALFS ALWYS    
Access  R/W R/W R/W  
Reset  0 0 0  
Bit  7 6 5 4 3 2 1 0  
      DSIZE[1:0]       PCEN  
Access  R/W R/W R/W  
Reset  0 0 0  
Bit 11 – FRSTS Parallel Capture Mode First Sample
This bit is useful only if the HALFS bit is set to 1. If data are numbered in the order that they are
received with an index from 0 to n:
Value Description
0 Only data with an even index are sampled.
1 Only data with an odd index are sampled.
Bit 10 – HALFS Parallel Capture Mode Half Sampling
Independently from the ALWYS bit:
Value Description
0 The Parallel Capture mode samples all the data.
1 The Parallel Capture mode samples the data only every other time.
Bit 9 – ALWYS Parallel Capture Mode Always Sampling
Value Description
0 The Parallel Capture mode samples the data when both data enables are active.
1 The Parallel Capture mode samples the data whatever the data enables are.
Bits 5:4 – DSIZE[1:0] Parallel Capture Mode Data Size
Value Name Description
0 BYTE The reception data in the PIO_PCRHR is a byte (8-bit)
1 HALF-WORD The reception data in the PIO_PCRHR is a half-word (16-bit)
2 WORD The reception data in the PIO_PCRHR is a word (32-bit)

----- datasheet p393 -----
[[page 393]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 393
Value Name Description
3 Reserved Reserved
Bit 0 – PCEN Parallel Capture Mode Enable
Value Description
0 The Parallel Capture mode is disabled.
1 The Parallel Capture mode is enabled.

----- datasheet p394 -----
[[page 394]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 394
32.6.51. PIO Parallel Capture Interrupt Enable Register
Name:  PIO_PCIER
Offset:  0x0154
Property:  Write-only
The following configuration values are valid for all listed bit names of this register:
0: No effect
1: Enables the corresponding interrupt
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
          RXBUFF ENDRX OVRE DRDY  
Access  W W W W  
Reset   
Bit 3 – RXBUFF Reception Buffer Full Interrupt Enable
Bit 2 – ENDRX End of Reception Transfer Interrupt Enable
Bit 1 – OVRE Parallel Capture Mode Overrun Error Interrupt Enable
Bit 0 – DRDY Parallel Capture Mode Data Ready Interrupt Enable

----- datasheet p395 -----
[[page 395]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 395
32.6.52. PIO Parallel Capture Interrupt Disable Register
Name:  PIO_PCIDR
Offset:  0x0158
Property:  Write-only
The following configuration values are valid for all listed bit names of this register:
0: No effect
1: Disables the corresponding interrupt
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
          RXBUFF ENDRX OVRE DRDY  
Access  W W W W  
Reset   
Bit 3 – RXBUFF Reception Buffer Full Interrupt Disable
Bit 2 – ENDRX End of Reception Transfer Interrupt Disable
Bit 1 – OVRE Parallel Capture Mode Overrun Error Interrupt Disable
Bit 0 – DRDY Parallel Capture Mode Data Ready Interrupt Disable

----- datasheet p396 -----
[[page 396]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 396
32.6.53. PIO Parallel Capture Interrupt Mask Register
Name:  PIO_PCIMR
Offset:  0x015C
Reset:  0x00000000
Property:  Read-only
The following configuration values are valid for all listed bit names of this register:
0: Corresponding interrupt is not enabled.
1: Corresponding interrupt is enabled.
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
          RXBUFF ENDRX OVRE DRDY  
Access  R R R R  
Reset  0 0 0 0  
Bit 3 – RXBUFF Reception Buffer Full Interrupt Mask
Bit 2 – ENDRX End of Reception Transfer Interrupt Mask
Bit 1 – OVRE Parallel Capture Mode Overrun Error Interrupt Mask
Bit 0 – DRDY Parallel Capture Mode Data Ready Interrupt Mask

----- datasheet p397 -----
[[page 397]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 397
32.6.54. PIO Parallel Capture Interrupt Status Register
Name:  PIO_PCISR
Offset:  0x0160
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
              OVRE DRDY  
Access  R R  
Reset  0 0  
Bit 1 – OVRE Parallel Capture Mode Overrun Error
The OVRE flag is automatically reset when this register is read or when the Parallel Capture mode is
disabled.
Value Description
0 No overrun error occurred since the last read of this register.
1 At least one overrun error occurred since the last read of this register.
Bit 0 – DRDY Parallel Capture Mode Data Ready
The DRDY flag is automatically reset when PIO_PCRHR is read or when the Parallel Capture mode is
disabled.
Value Description
0 No new data is ready to be read since the last read of PIO_PCRHR.
1 A new data is ready to be read since the last read of PIO_PCRHR.

----- datasheet p398 -----
[[page 398]]
 SAM E70/S70/V70/V71
Parallel Input/Output Controller (PIO)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 398
32.6.55. PIO Parallel Capture Reception Holding Register
Name:  PIO_PCRHR
Offset:  0x0164
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  RDATA[31:24]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  RDATA[23:16]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  RDATA[15:8]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  RDATA[7:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 31:0 – RDATA[31:0] Parallel Capture Mode Reception Data
If DSIZE = 0 in PIO_PCMR, only the 8 LSBs of RDATA are useful.
If DSIZE = 1 in PIO_PCMR, only the 16 LSBs of RDATA are useful.

----- datasheet p1053 -----
[[page 1053]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1053
Note: 
See TWI Compatibility with I2C Standard for details on compatibility with I²C Standard.
42.3. List of Abbreviations
Table 42-2. Abbreviations
Abbreviation Description
TWI Two-wire Interface
A Acknowledge
NA Non Acknowledge
P Stop
S Start
Sr Repeated Start
SADR Client Address
ADR Any address except SADR
R Read
W Write
42.4. Block Diagram
Figure 42-1. Block Diagram
APB Bridge
PMC
Peripheral Clock
Two-wire
Interface
PIO
Interrupt
Controller
TWIHS
Interrupt
TWCK
TWD
42.5. I/O Lines Description
Table 42-3. I/O Lines Description
Pin Name Pin Description Type
TWD Two-wire Serial Data Input/Output
TWCK Two-wire Serial Clock Input/Output
42.6. Product Dependencies
42.6.1. I/O Lines
Both TWD and TWCK are bidirectional lines, connected to a positive supply voltage via a current
source or pullup resistor. When the bus is free, both lines are high. The output stages of devices
connected to the bus must have an open-drain or open-collector to perform the wired-AND
function.

----- datasheet p1054 -----
[[page 1054]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1054
TWD and TWCK pins may be multiplexed with PIO lines. To enable the TWIHS, the user must
program the PIO Controller to dedicate TWD and TWCK as peripheral lines. When High-speed Client
mode is enabled, the analog pad filter must be enabled.
The user must not program TWD and TWCK as open-drain. This is already done by the hardware.
42.6.2. Power Management
Enable the peripheral clock.
The TWIHS may be clocked through the Power Management Controller (PMC), thus the user must
first configure the PMC to enable the TWIHS clock.
42.6.3. Interrupt Sources
The TWIHS has an interrupt line connected to the Interrupt Controller. In order to handle interrupts,
the Interrupt Controller must be programmed before configuring the TWIHS.
42.7. Functional Description
42.7.1. Transfer Format
The data put on the TWD line must be 8 bits long. Data is transferred MSB first; each byte must be
followed by an acknowledgement. The number of bytes per transfer is unlimited, shown in Transfer
Format.
Each transfer begins with a START condition and terminates with a STOP condition, as shown in
Figure 42-2.
• A high-to-low transition on the TWD line while TWCK is high defines the START condition.
• A low-to-high transition on the TWD line while TWCK is high defines the STOP condition.
Figure 42-2. START and STOP Conditions
TWD
TWCK
Start Stop
Figure 42-3. Transfer Format
TWD
TWCK
Start Address R/W Ack Data Ack Data Ack Stop
42.7.2. Modes of Operation
The TWIHS has different modes of operation:
• Host Transmitter mode (Standard and Fast modes only)
• Host Receiver mode (Standard and Fast modes only)
• Multihost Transmitter mode (Standard and Fast modes only)
• Multihost Receiver mode (Standard and Fast modes only)

----- datasheet p1055 -----
[[page 1055]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1055
• Client Transmitter mode (Standard, Fast and High-speed modes)
• Client Receiver mode (Standard, Fast and High-speed modes)
These modes are described in the following sections.
42.7.3. Host Mode
42.7.3.1. Definition
The Host is the device that starts a transfer, generates a clock and stops it. This operating mode is
not available if High-speed mode is selected.
42.7.3.2. Programming Host Mode
The following registers must be programmed before entering Host mode:
1. TWIHS_MMR.DADR (+ IADRSZ + IADR if a 10-bit device is addressed): The device address is used
to access Client devices in Read or Write mode.
2. TWIHS_CWGR.CKDIV + CHDIV + CLDIV: Clock Waveform register
3. TWIHS_CR.SVDIS: Disables the Client mode
4. TWIHS_CR.MSEN: Enables the Host mode
Note: If the TWIHS is already in Host mode, the device address (DADR) can be configured without
disabling the Host mode.
42.7.3.3. Host Transmitter Mode
This operating mode is not available if High-speed mode is selected.
After the Host initiates a START condition when writing into the Transmit Holding register
(TWIHS_THR), it sends a 7-bit Client address, configured in the Host Mode register (DADR in
TWIHS_MMR), to notify the Client device. The bit following the Client address indicates the transfer
direction, 0 in this case (MREAD = 0 in TWIHS_MMR).
The TWIHS transfers require the Client to acknowledge each received byte. During the acknowledge
clock pulse (9th pulse), the Host releases the data line (HIGH), enabling the Client to pull it down
in order to generate the acknowledge. If the Client does not acknowledge the byte, then the Not
Acknowledge flag (NACK) is set in the TWIHS Status Register (TWIHS_SR) of the Host and a STOP
condition is sent. The NACK flag must be cleared by reading TWIHS_SR before the next write into
TWIHS_THR. As with the other status bits, an interrupt can be generated if enabled in the Interrupt
Enable register (TWIHS_IER). If the Client acknowledges the byte, the data written in the TWIHS_THR
is then shifted in the internal shifter and transferred. When an acknowledge is detected, the TXRDY
bit is set until a new write in the TWIHS_THR.
TXRDY is used as Transmit Ready for the DMA transmit channel.
While no new data is written in the TWIHS_THR, the serial clock line is tied low. When new data is
written in the TWIHS_THR, the SCL is released and the data is sent. Setting the STOP bit in TWIHS_CR
generates a STOP condition.
After a Host write transfer, the serial clock line is stretched (tied low) as long as no new data is
written in the TWIHS_THR or until a STOP command is performed.
To clear the TXRDY flag, first set the bit TWIHS_CR.MSDIS, then set the bit TWIHS_CR.MSEN.
See the figures below.

----- datasheet p1056 -----
[[page 1056]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1056
Figure 42-4. Host Write with One Data Byte
TXCOMP
TXRDY
Write THR (DATA)
STOP Command sent (write in TWIHS_CR) 
TWD AD A T AAS DADR W P
Figure 42-5. Host Write with Multiple Data Bytes
A DATA n AS DADR W DATA n+1 A P DATA n+2 A
TXCOMP
TXRDY
Write THR (Data n)
Write THR (Data n+1) Write THR (Data n+2)
Last data sent 
STOP command performed 
(by writing in TWIHS_CR)
TWD
TWCK
Figure 42-6. Host Write with One-Byte Internal Address and Multiple Data Bytes
A DATA n AS DADR W DATA n+1 A P DATA n+2 A
TXCOMP
TXRDY
Write THR (Data n)
Write THR (Data n+1) Write THR (Data n+2)
Last data sent 
STOP command performed 
(by writing in TWIHS_CR)
TWD IADR A
TWCK
42.7.3.4. Host Receiver Mode
Host Receiver mode is not available if High-speed mode is selected.

----- datasheet p1057 -----
[[page 1057]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1057
The read sequence begins by setting the START bit. After the START condition has been sent, the
Host sends a 7-bit Client address to notify the Client device. The bit following the Client address
indicates the transfer direction, 1 in this case (MREAD = 1 in TWIHS_MMR). During the acknowledge
clock pulse (9th pulse), the Host releases the data line (HIGH), enabling the Client to pull it down
in order to generate the acknowledge. The Host polls the data line during this clock pulse and sets
TWIHS_SR.NACK if the Client does not acknowledge the byte.
If an acknowledge is received, the Host is then ready to receive data from the Client. After data has
been received, the Host sends an acknowledge condition to notify the Client that the data has been
received except for the last data (see Host Read with One Data Byte). When TWIHS_SR.RXRDY is set,
a character has been received in the Receive Holding register (TWIHS_RHR). The RXRDY bit is reset
when reading the TWIHS_RHR.
When a single data byte read is performed, with or without internal address (IADR), the START and
STOP bits must be set at the same time. See Host Read with One Data Byte. When a multiple data
byte read is performed, with or without internal address (IADR), the STOP bit must be set after the
next-to-last data received (same condition applies for START bit to generate a REPEATED START). See
Host Read with Multiple Data Bytes. For internal address usage, see Internal Address.
If TWIHS_RHR is full (RXRDY high) and the Host is receiving data, the serial clock line is tied low
before receiving the last bit of the data and until the TWIHS_RHR is read. Once the TWIHS_RHR is
read, the Host stops stretching the serial clock line and ends the data reception. See Host Read
Clock Stretching with Multiple Data Bytes.
When receiving multiple bytes in Host Read mode, if the next-to-last access is
not read (the RXRDY flag remains high), the last access is not completed until
TWIHS_RHR is read. The last access stops on the next-to-last bit (clock stretching).
When the TWIHS_RHR is read, there is only half a bit period to send the STOP (or
START) command, else another read access might occur (spurious access).
A possible workaround is to set the STOP (or START) bit before reading the TWIHS_RHR on the
next-to-last access (within IT handler).
Figure 42-7. Host Read with One Data Byte
AS DADR R DATA N P
TXCOMP
Write START & 
STOP Bit
RXRDY
Read RHR
TWD

----- datasheet p1058 -----
[[page 1058]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1058
Figure 42-8. Host Read with Multiple Data Bytes
NAS DADR R DATA n A A DATA (n+1) A DATA (n+m)DATA (n+m)-1 PTWD
TXCOMP
Write START Bit
RXRDY
Write STOP Bit
after next-to-last data read
Read RHR
DATA n
Read RHR
DATA (n+1)
Read RHR
DATA (n+m)-1
Read RHR
DATA (n+m)
Figure 42-9. Host Read Clock Stretching with Multiple Data Bytes
AD A T A  nAS DADR W DATA n+1 A P DATA n+2 A
TXCOMP
RXRDY
Read RHR (Data n)
STOP command performed 
(by writing in TWIHS_CR)
TWD
TWCK
Read RHR (Data n+1) Read RHR (Data n+2)
Clock Streching
RXRDY is used as receive ready for the DMA receive channel.
42.7.3.5. Internal Address
The TWIHS can perform transfers with 7-bit Client address devices and with 10-bit Client address
devices.
42.7.3.5.1. 7-bit Client Addressing
When addressing 7-bit Client devices, the internal address bytes are used to perform random
address (read or write) accesses to reach one or more data bytes, e.g. within a memory page
location in a serial memory. When performing read operations with an internal address, the TWIHS
performs a write operation to set the internal address into the Client device, and then switch to Host
Receiver mode. Note that the second START condition (after sending the IADR) is sometimes called
“repeated start” (Sr) in I2C fully-compatible devices. See Host Read with One-, Two- or Three-Byte
Internal Address and One Data Byte.
See Host Write with One-, Two- or Three-Byte Internal Address and One Data Byte and Internal
Address Usage for the Host write operation with internal address.
The three internal address bytes are configurable through TWIHS_MMR.
If the Client device supports only a 7-bit address, i.e., no internal address, IADRSZ must be set to 0.
The table below shows the abbreviations used in the figures below.

----- datasheet p1059 -----
[[page 1059]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1059
Table 42-4. Abbreviations
Abbreviation Definition
S Start
Sr Repeated Start
P Stop
W Write
R Read
A Acknowledge
NA Not Acknowledge
DADR Device Address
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

----- datasheet p1060 -----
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
system bus latency conditions during the end of the buffer transfer period.
1. Initialize the DMA (channels, memory pointers, buffer size -1, and so on).
2. Configure the Host mode (DADR, CKDIV, MREAD = 0, and so on) or client mode.
3. Enable the DMA.
4. Wait for the DMA status flag indicating that the buffer transfer is complete.
5. Disable the DMA.
6. Wait for the TXRDY flag in TWIHS_SR.
7. Set TWIHS_CR.STOP.
8. Write the last character in TWIHS_THR.
9. Wait for the TXCOMP flag to be raised in TWIHS_SR (only if peripheral clock must be disabled).
42.7.3.8.2. Data Receive with the DMA in Host Mode
The DMA transfer size must be defined with the buffer size -2. The two remaining characters must
be managed without DMA to ensure that the exact number of bytes are received regardless of
system bus latency conditions encountered during the end of buffer transfer period.
1. Initialize the DMA (channels, memory pointers, buffer size -2, and so on).
2. Configure the Host mode (DADR, CKDIV, MREAD = 1, and so on) or Client mode.

----- datasheet p1061 -----
[[page 1061]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1061
3. Enable the DMA.
4. Write TWIHS_CR.START to start the transfer (Host only).
5. Wait for the DMA status flag indicating that the buffer transfer is complete.
6. Disable the DMA.
7. Wait for the RXRDY flag in the TWIHS_SR.
8. Set TWIHS_CR.STOP.
9. Read the penultimate character in TWIHS_RHR.
10. Wait for the RXRDY flag in the TWIHS_SR.
11. Read the last character in TWIHS_RHR.
12. Wait for the TXCOMP flag to be raised in TWIHS_SR (only if peripheral clock must be disabled).
42.7.3.9. SMBus Quick Command (Host Mode Only)
The TWIHS can perform a quick command by following these steps:
1. Configure the Host mode (DADR, CKDIV, and so on).
2. Write TWIHS_MMR.MREAD at the value of the one-bit command to be sent.
3. Start the transfer by setting TWIHS_CR.QUICK.
Figure 42-13. SMBus Quick Command
TXCOMP
TXRDY
Write QUICK command in TWIHS_CR
TWD AS DADR R/W P
42.7.3.10. Read/Write Flowcharts
The flowcharts give examples for read and write operations. A polling or interrupt method can be
used to check the status bits. The interrupt method requires that TWIHS_IER be configured first.

----- datasheet p1062 -----
[[page 1062]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1062
Figure 42-14. TWIHS Write Operation with Single Data Byte without Internal Address
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)
Set the Control register:
- Host enable
TWIHS_CR = MSEN + SVDIS
Set the Host Mode register:
- Device client address (DADR) 
- Transfer direction bit
Write ==> bit MREAD = 0
Load Transmit register
TWIHS_THR = Data to send
Read Status register
TXRDY = 1?
Read Status register
TXCOMP = 1?
Transfer finished
Yes
Yes
BEGIN
No
No
Write STOP Command
TWIHS_CR = STOP

----- datasheet p1063 -----
[[page 1063]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1063
Figure 42-15. TWIHS Write Operation with Single Data Byte and Internal Address
BEGIN
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)
Set the Control register:
- Host enable
TWIHS_CR = MSEN + SVDIS
Set the Host Mode register:
- Device client address (DADR) - 
Internal address size (IADRSZ) - 
Transfer direction bit
Write ==> bit MREAD = 0
Load transmit register
TWIHS_THR = Data to send
Read Status register
TXRDY = 1?
Read Status register
TXCOMP = 1?
Transfer finished
Set the internal address
TWIHS_IADR = address
Yes
Yes
No
No
Write STOP command
TWIHS_CR = STOP

----- datasheet p1064 -----
[[page 1064]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1064
Figure 42-16. TWIHS Write Operation with Multiple Data Bytes with or without Internal Address
Set the Control register:
- Host enable
TWIHS_CR = MSEN + SVDIS
Set the Host Mode register:
- Device client address
- Internal address size (if IADR used)
- Transfer direction bit
Write ==> bit MREAD = 0
Internal address size = 0?
Load Transmit register
TWIHS_THR = Data to send
Read Status register
TXRDY = 1?
Data to send?
Read Status register
TXCOMP = 1?
END
BEGIN
Set the internal address
TWIHS_IADR = addressYes
TWIHS_THR = data to send
Yes
Yes
Yes
No
No
No
Write STOP Command
TWIHS_CR = STOP
No
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)

----- datasheet p1065 -----
[[page 1065]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1065
Figure 42-17. SMBus Write Operation with Multiple Data Bytes with or without Internal Address and PEC Sending
Set the Control register:
- Host enable
TWIHS_CR = MSEN + SVDIS + SMBEN + PECEN
Set the Host Mode register:
- Device client address
- Internal address size (if IADR used)
- Transfer direction bit
Write ==> bit MREAD = 0
Internal address size = 0?
Load Transmit register
TWIHS_THR = Data to send
Read Status register
TXRDY = 1?
Data to send?
Read Status register
TXCOMP = 1?
END
BEGIN
Set the internal address
TWIHS_IADR = address
Yes
TWIHS_THR = data to send
Yes
Yes
Yes
No
No
No
Write PECRQ Command
Write STOP Command
TWIHS_CR = STOP & PECRQ 
No
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)

----- datasheet p1066 -----
[[page 1066]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1066
Figure 42-18. SMBus Write Operation with Multiple Data Bytes with PEC and Alternative Command Mode
Set the Control register:
TWIHS_CR = MSEN + SVDIS + ACMEN + SMBEN + PECEN
Set the Host Mode register:
- Device client address
Set the Alternative Command Register:
- DATAL, DIR, PEC
Load Transmit register
TWIHS_THR = Data to send
Read Status register
TXRDY = 1?
Data to send?
Read Status register
TXCOMP = 1?
END
BEGIN
TWIHS_THR = data to send
Yes
Yes
Yes
No
No
No
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)

----- datasheet p1067 -----
[[page 1067]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1067
Figure 42-19. TWIHS Write Operation with Multiple Data Bytes and Read Operation with Multiple Data Bytes (Sr)
Internal address size = 0?
Set the internal address
TWIHS_IADR = address
Yes
Set the Control register:
- Host enable
TWIHS_CR = MSEN + SVDIS
Set the Host Mode register:
- Device client address
- Internal address size (if IADR used)
- Transfer direction bit
Read ==> bit MREAD = 0
BEGIN
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)
Load Transmit register
TWIHS_THR = Data to send
Read Status register
TXRDY = 1?
Data to send ?
Yes
No
No
Start the transfer
TWIHS_CR = START
Read Status register
RXRDY = 1?
Last data to read
but one?
Yes
Yes
No
Read Receive Holding register (TWIHS_RHR)
Set the Host Mode register:
- Device client address
- Internal address size (if IADR used)
- TWIHS_IADR = address (if Internal address size = 0)
- Transfer direction bit
Read ==> bit MREAD = 1
No
Read Status register
RXRDY = 1?
Yes
Read Receive Holding register (TWIHS_RHR)
No
Stop the transfer
TWIHS_CR = STOP
Read status register
TXCOMP = 1?
END
Yes
No
TWIHS_THR = data to send
Yes
Set the next transfer
parameters and
send the repeated start
command
No

----- datasheet p1068 -----
[[page 1068]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1068
Figure 42-20. TWIHS Write Operation with Multiple Data Bytes + Read Operation and Alternative Command Mode
+ PEC
Set the Control register:
TWIHS_CR = MSEN + SVDIS + ACMEN + SMBEN + PECEN
Set the Host Mode register:
- Device client address
Set the Alternative Command Register:
- DATAL, DIR, PEC
Load Transmit register
TWIHS_THR = Data to send
Read Status register
TXRDY = 1?
Data to send?
Read Status register
TXCOMP = 1?
END
BEGIN
TWIHS_THR = data to send
Yes
Yes
Yes
No
No
No
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)

----- datasheet p1069 -----
[[page 1069]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1069
Figure 42-21. TWIHS Read Operation with Single Data Byte without Internal Address
Set the Control register:
- Host enable
TWIHS_CR = MSEN + SVDIS
Set the Host Mode register:
-  Device client address
- Transfer direction bit
Read ==> bit MREAD = 1
Start the transfer
TWIHS_CR = START | STOP
Read status register
RXRDY = 1?
Read Status register
TXCOMP = 1?
END
BEGIN
Yes
Yes
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)
Read Receive Holding Register
No
No

----- datasheet p1070 -----
[[page 1070]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1070
Figure 42-22. TWIHS Read Operation with Single Data Byte and Internal Address
Set the Control register:
- Host enable
TWIHS_CR = MSEN + SVDIS
Set the Host Mode register:
- Device client address
- Internal address size (IADRSZ) 
- Transfer direction bit
Read ==> bit MREAD = 1
Read Status register
TXCOMP = 1?
END
BEGIN
Yes
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)
Yes
Set the internal address
TWIHS_IADR = address
Start the transfer
TWIHS_CR = START | STOP
Read Status register
RXRDY = 1?
Read Receive Holding register
No
No

----- datasheet p1071 -----
[[page 1071]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1071
Figure 42-23. TWIHS Read Operation with Multiple Data Bytes with or without Internal Address
Internal address size = 0?
Start the transfer
TWIHS_CR = START
Stop the transfer
TWIHS_CR = STOP
Read Status register
RXRDY = 1?
Last data to read
but one?
Read status register
TXCOMP = 1?
END
Set the internal address
TWIHS_IADR = address
Yes
Ye s
Yes
No
Yes
Read Receive Holding register (TWIHS_RHR)
No
Set the Control register:
- Host enable
TWIHS_CR = MSEN + SVDIS
Set the Host Mode register:
- Device client address
- Internal address size (if IADR used)
- Transfer direction bit
Read ==> bit MREAD = 1
BEGIN
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)
No
Read Status register
RXRDY = 1?
Yes
Read Receive Holding register (TWIHS_RHR)
No
No

----- datasheet p1072 -----
[[page 1072]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1072
Figure 42-24. TWIHS Read Operation with Multiple Data Bytes with or without Internal Address with PEC
Internal address size = 0?
Start the transfer
TWIHS_CR = START
Check PEC and Stop the transfer
TWIHS_CR = STOP & PECRQ
Read Status register
RXRDY = 1?
Last data to read
but one ?
Read status register
TXCOMP = 1?
END
Set the internal address
TWIHS_IADR = address
Yes
Yes
Yes
No
Yes
Read Receive Holding register (TWIHS_RHR)
No
Set the Control register:
TWIHS_CR = MSEN + SVDIS + SMBEN + PECEN
Set the Host Mode register:
- Device client address
- Internal address size (if IADR used)
- Transfer direction bit
Read ==> bit MREAD = 1
BEGIN
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)
No
Read Status register
RXRDY = 1?
Yes
Read Receive Holding register (TWIHS_RHR)
No
No

----- datasheet p1073 -----
[[page 1073]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1073
Figure 42-25. TWIHS Read Operation with Multiple Data Bytes with Alternative Command Mode with PEC
Start the transfer
TWIHS_CR = START
Read Status register
RXRDY = 1?
Last data to read ?
Read status register
TXCOMP = 1?
END
Yes
No
Yes
Read Receive Holding register (TWIHS_RHR)
No
Set the Control register:
TWIHS_CR = MSEN + SVDIS + SMBEN + ACMEN + PECEN
Set the Host Mode register:
- Device client address
Set the Alternative Command Register:
- DATAL, DIR, PEC
BEGIN
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)
Yes
No
Read Status register
RXRDY = 1?
Yes
Read the received PEC:
Read Receive Holding register (TWIHS_RHR)
No

----- datasheet p1074 -----
[[page 1074]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1074
Figure 42-26. TWIHS Read Operation with Multiple Data Bytes + Write Operation with Multiple Data Bytes (Sr)
Internal address size = 0?
Start the transfer
TWIHS_CR = START
Start the transfer (Sr)
TWIHS_CR = START
Read Status register
RXRDY = 1?
Last data to read
but one?
Read status register
TXCOMP = 1?
END
Set the internal address
TWIHS_IADR = address
Yes
Yes
Yes
No
Yes
Read Receive Holding register (TWIHS_RHR)
No
Set the Control register:
- Host enable
TWIHS_CR = MSEN + SVDIS
Set the Host Mode register:
- Device client address
- Internal address size (if IADR used)
- Transfer direction bit
Read ==> bit MREAD = 1
BEGIN
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)
No
No
Read Status register
RXRDY = 1?
Yes
Read Receive Holding register (TWIHS_RHR)
No
Set the Host Mode register:
- Device client address
- Internal address size (if IADR used)
-TWIHS_IADR = address (if Internal address size = 0)
- Transfer direction bit
Read ==> bit MREAD = 0
Read Status register
TXRDY = 1?
Data to send ?
TWIHS_THR = data to send
Stop the transfer
TWIHS_CR = STOP
Yes
No
Yes
Set the next transfer
parameters and
send the repeated start
command
Read the last byte
of the first read transfer
No

----- datasheet p1075 -----
[[page 1075]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1075
Figure 42-27. TWIHS Read Operation with Multiple Data Bytes + Write with Alternative Command Mode with PEC
Start the transfer
TWIHS_CR = START
Read Status register
RXRDY = 1?
Last data to read ?
Read status register
TXCOMP = 1?
END
Yes
No
Yes
Read Receive Holding register (TWIHS_RHR)
No
Set the Control register:
- Host enable
TWIHS_CR = MSEN + SVDIS + ACMEN
Set the Host Mode register:
- Device client address
Set the Alternative Command Register:
- DATAL, PEC, NDATAL, NPEC
- DIR = READ
- NDIR = WRITE
BEGIN
Set TWIHS clock
(CLDIV, CHDIV, CKDIV) in TWIHS_CWGR
(Needed only once)
No
Yes
No
Read Status register
TXRDY = 1?
Data to send ?
TWIHS_THR = data to send
Yes
No
Yes
42.7.4. Multihost Mode
42.7.4.1. Definition
In Multihost mode, more than one Host may handle the bus at the same time without data
corruption by using arbitration.

----- datasheet p1076 -----
[[page 1076]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1076
Arbitration starts as soon as two or more Hosts place information on the bus at the same time, and
stops (arbitration is lost) for the Host that intends to send a logical one while the other Host sends a
logical zero.
As soon as arbitration is lost by a Host, it stops sending data and listens to the bus in order to detect
a stop. When the stop is detected, the Host that has lost arbitration may put its data on the bus by
respecting arbitration.
Arbitration is illustrated in Arbitration Cases.
42.7.4.2. Different Multihost Modes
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
5. As soon as the transfer is initiated and until a STOP condition is sent, the arbitration becomes
relevant and the user must monitor the ARBLST flag.
6. If the arbitration is lost (ARBLST is set to 1), the user must program the TWIHS in Client mode in
case the Host that won the arbitration needs to access the TWIHS.
7. If the TWIHS has to be set in Client mode, wait until the TXCOMP flag is at 1 and then program
the Client mode.
Note: If the arbitration is lost and the TWIHS is addressed, the TWIHS does not acknowledge, even if
it is programmed in Client mode as soon as ARBLST is set to 1. Then the Host must repeat SADR.

----- datasheet p1077 -----
[[page 1077]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1077
Figure 42-28. User Sends Data While the Bus is Busy
TWCK
TWD DATA sent by a host
STOP sent by the host START sent by the TWIHS
DATA sent by the TWIHS
Bus is busy
Bus is free
A transfer is programmed
(DADR + W + START + Write THR) Transfer is initiated
TWIHS DATA transfer Transfer is kept
Bus is considered as free
Figure 42-29. Arbitration Cases
TWCK
Bus is busy Bus is free
A transfer is programmed
(DADR + W + START + Write THR) Transfer is initiated
TWIHS DATA transfer Transfer is kept
Bus is considered as free
Data from a Host
Data from TWIHS S 0
S0 0
1
1
1
ARBLST
S 0
S 0 0
1
1
1
TWD S0 01
1 1
1 1
Arbitration is lost
TWIHS stops sending data
P
S 01P 0
1 1
1 1Data from the host Data from the TWIHS
Arbitration is lost
The host stops sending 
data
Transfer is stopped
Transfer is programmed again
(DADR + W + START + Write THR)
TWCK
TWD
The flowchart below gives an example of read and write operations in Multihost mode.

----- datasheet p1078 -----
[[page 1078]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1078
Figure 42-30. Multihost Flowchart
Program Client mode: 
SADR + MSDIS + SVEN
SVACC = 1 ?
TXCOMP = 1 ?
GACC = 1 ?
Decoding of the 
programming sequence
Prog seq
OK ?
Change SADR 
SVREAD = 1 ?
Read Status Register
RXRDY= 1 ?
Read TWIHS_RHR
TXRDY= 1 ?EOSACC = 1 ?
Write in TWIHS_THR
Need to perform
a host access ?
Program Host mode
DADR + SVDIS + MSEN + CLK + R / W
Read Status Register
ARBLST = 1 ?
MREAD = 1 ?
TXRDY= 0 ?
Write in TWIHS_THRData to send ?
RXRDY= 0 ?
Read TWIHS_RHR Data to read?
Read Status Register
TXCOMP = 0 ?
GENERAL CALL TREATMENT
Yes
Yes
Yes
Yes
Yes
Yes
Yes
Yes
Yes
Yes
Yes
Yes
Yes
Yes
Stop Transfer
TWIHS_CR = STOP
No
No No
No
No
No
No
No
No
No
No No
No
No No
No
START

----- datasheet p1079 -----
[[page 1079]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1079
42.7.5. Client Mode
42.7.5.1. Definition
Client mode is defined as a mode where the device receives the clock and the address from another
device called the Host.
In this mode, the device never initiates and never completes the transmission (START,
REPEATED_START and STOP conditions are always provided by the Host).
42.7.5.2. Programming Client Mode
The following fields must be programmed before entering Client mode:
1. TWIHS_SMR.SADR: The Client device address is used in order to be accessed by Host devices in
Read or Write mode.
2. (Optional) TWIHS_SMR.MASK can be set to mask some SADR address bits and thus allow
multiple address matching.
3. TWIHS_CR.MSDIS: Disables the Host mode.
4. TWIHS_CR.SVEN: Enables the Client mode.
As the device receives the clock, values written in TWIHS_CWGR are ignored.
42.7.5.3. Receiving Data
After a START or REPEATED START condition is detected, and if the address sent by the Host matches
the Client address programmed in the SADR (Client Address) field, the SVACC (Client Access) flag is
set and SVREAD (Client Read) indicates the direction of the transfer.
SVACC remains high until a STOP condition or a REPEATED START is detected. When such a condition
is detected, the EOSACC (End Of Client Access) flag is set.
42.7.5.3.1. Read Sequence
In the case of a read sequence (SVREAD is high), the TWIHS transfers data written in the TWIHS_THR
until a STOP condition or a REPEATED_START + an address different from SADR is detected. Note
that at the end of the read sequence TXCOMP (Transmission Complete) flag is set and SVACC reset.
As soon as data is written in the TWIHS_THR, TXRDY (Transmit Holding Register Ready) flag is reset,
and it is set when the internal shifter is empty and the sent data acknowledged or not. If the data is
not acknowledged, the NACK flag is set.
Note that a STOP or a REPEATED START always follows a NACK.
To clear the TXRDY flag, first set TWIHS_CR.SVDIS, then set TWIHS_CR.SVEN.
See Read Access Ordered by a Host.
42.7.5.3.2. Write Sequence
In the case of a write sequence (SVREAD is low), the RXRDY (Receive Holding Register Ready) flag
is set as soon as a character has been received in TWIHS_RHR. RXRDY is reset when reading
TWIHS_RHR.
The TWIHS continues receiving data until a STOP condition or a REPEATED_START + an address
different from SADR is detected. Note that at the end of the write sequence, the TXCOMP flag is set
and SVACC is reset.
See Write Access Ordered by a Host.
42.7.5.3.3. Clock Stretching Sequence
If TWIHS_THR or TWIHS_RHR is not written/read in time, the TWIHS performs a clock stretching.
Clock stretching information is given by the SCLWS (Clock Wait State) bit.
See Clock Stretching in Read Mode and Clock Stretching in Write Mode.

----- datasheet p1080 -----
[[page 1080]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1080
Note: Clock stretching can be disabled by configuring the SCLWSDIS bit in TWIHS_SMR. In that case,
the UNRE and OVRE flags indicate an underrun (when TWIHS_THR is not filled on time) or an overrun
(when TWIHS_RHR is not read on time).
42.7.5.3.4. General Call
In the case where a GENERAL CALL is performed, the GACC (General Call Access) flag is set.
After GACC is set, the user must interpret the meaning of the GENERAL CALL and decode the new
address programming sequence.
See Host Performs a General Call.
42.7.5.4. Data Transfer
42.7.5.4.1. Read Operation
The Read mode is defined as a data requirement from the Host.
After a START or a REPEATED START condition is detected, the decoding of the address starts. If the
Client address (SADR) is decoded, SVACC is set and SVREAD indicates the direction of the transfer.
Until a STOP or REPEATED START condition is detected, the TWIHS continues sending data loaded in
TWIHS_THR.
If a STOP condition or a REPEATED START + an address different from SADR is detected, SVACC is
reset.
The figure below describes the read operation.
Figure 42-31. Read Access Ordered by a Host
Write THR Read RHR
SVREAD has to be taken into account only while SVACC is active
TWD
TXRDY
NACK
SVACC
SVREAD
EOSACC
SADRS ADR R NA R A DATA A A DATA NA S/SrDATA NA P/S/Sr
SADR matches,
TWIHS answers with an ACKSADR does not match,
TWIHS answers with a NACK ACK/NACK from the Host
Notes: 
1. When SVACC is low, the state of SVREAD becomes irrelevant.
2. TXRDY is reset when data has been transmitted from TWIHS_THR to the internal shifter and set
when this data has been acknowledged or non acknowledged.
42.7.5.4.2. Write Operation
The Write mode is defined as a data transmission from the Host.
After a START or a REPEATED START, the decoding of the address starts. If the Client address is
decoded, SVACC is set and SVREAD indicates the direction of the transfer (SVREAD is low in this
case).
Until a STOP or REPEATED START condition is detected, the TWIHS stores the received data in
TWIHS_RHR.
If a STOP condition or a REPEATED START + an address different from SADR is detected, SVACC is
reset.

----- datasheet p1081 -----
[[page 1081]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1081
The figure below describes the write operation.
Figure 42-32. Write Access Ordered by a Host
RXRDY
Read RHR
SVREAD has to be taken into account only while SVACC is active
TWD
SVACC
SVREAD
EOSACC
SADR does not match,
TWIHS answers with a NACK
SADRS ADR W NA W A DATA A A DATA NA S/SrDATA NA P/S/Sr
SADR matches,
TWIHS answers with an ACK
Notes: 
1. When SVACC is low, the state of SVREAD becomes irrelevant.
2. RXRDY is set when data has been transmitted from the internal shifter to TWIHS_RHR and reset
when this data is read.
42.7.5.4.3. General Call
The general call is performed in order to change the address of the client.
If a GENERAL CALL is detected, GACC is set.
After the detection of general call, decode the commands that follow.
In case of a WRITE command, decode the programming sequence and program a new SADR if the
programming sequence matches.
The following figure describes the general call access.
Figure 42-33. Host Performs a General Call
0000000 + W
GENERAL CALL PS AGENERAL CALL Reset or write DADD A New SADRDATA1 A DATA2 AA
New SADR
Programming sequence
TXD
GACC
SVACC
RESET command = 00000110X
WRITE command = 00000100X
Reset after read
Note: This method enables the user to create a personal programming sequence by choosing the
programming bytes and their number. The programming sequence has to be provided to the Host.
42.7.5.4.4. Clock Stretching
In both Read and Write modes, it may occur that TWIHS_THR/TWIHS_RHR buffer is not filled/
emptied before the transmission/reception of a new character. In this case, to avoid sending/
receiving undesired data, a clock stretching mechanism is implemented.
Note: Clock stretching can be disabled by setting TWIHS_SMR.SCLWSDIS. In that case the UNRE
and OVRE flags indicate an underrun (when TWIHS_THR is not filled on time) or an overrun (when
TWIHS_RHR is not read on time).
Clock Stretching in Read Mode
The clock is tied low if the internal shifter is empty and if a STOP or REPEATED START condition was
not detected. It is tied low until the internal shifter is loaded.

----- datasheet p1082 -----
[[page 1082]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1082
The following figure describes the clock stretching in Read mode.
Figure 42-34. Clock Stretching in Read Mode
DATA1
The clock is stretched after the ACK, the state of TWD is undefined during clock stretching
SCLWS
SVACC
SVREAD
TXRDY
TWCK
TWIHS_THR
TXCOMP
The data is memorized in TWIHS_THR until a new value is written
TWIHS_THR is transmitted to the internal shifter Ack or Nack from the host
DATA0 DATA0 DATA2
1
2
1
CLOCK is tied low by the TWIHS
as long as THR is empty
S SADRS R DATA0A A DATA1 A DATA2 NA SXXXXXXX
2
Write THR
As soon as a START is detected
Notes: 
1. TXRDY is reset when data has been written in TWIHS_THR to the internal shifter and set when
this data has been acknowledged or non acknowledged.
2. At the end of the read sequence, TXCOMP is set after a STOP or after a REPEATED_START + an
address different from SADR.
3. SCLWS is automatically set when the clock stretching mechanism is started.
Clock Stretching in Write Mode
The clock is tied low if the internal shifter and TWIHS_RHR is full. If a STOP or REPEATED_START
condition was not detected, it is tied low until TWIHS_RHR is read.
The following figure describes the clock stretching in Write mode.
Figure 42-35. Clock Stretching in Write Mode
Rd DATA0 Rd DATA1 Rd DATA2
SVACC
SVREAD
RXRDY
SCLWS
TXCOMP
DATA1 DATA2
SCL is stretched after the acknowledge of DATA1
As soon as a START is detected
TWCK
TWD
TWIHS_RHR
CLOCK is tied low by the TWIHS as long as RHR is full
DATA0 is not read in the RHR
ADRS SADR W A DATA0A A DATA2DATA1 S NA

----- datasheet p1083 -----
[[page 1083]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1083
Notes: 
1. At the end of the read sequence, TXCOMP is set after a STOP or after a REPEATED_START + an
address different from SADR.
2. SCLWS is automatically set when the clock stretching mechanism is started and automatically
reset when the mechanism is finished.
42.7.5.4.5. Reversal after a Repeated Start
Reversal of Read to Write
The Host initiates the communication by a read command and finishes it by a write command.
The figure below describes the REPEATED START and the reversal from Read mode to Write mode.
Figure 42-36. Repeated Start and Reversal from Read Mode to Write Mode
S SADR R A DATA0A DATA1 SADRSrNA W A DATA2 A DATA3 A P
Cleared after read
DATA0 DATA1
DATA2 DATA3
SVACC
SVREAD
TWD
TWIHS_THR
TWIHS_RHR
EOSACC
TXRDY
RXRDY
TXCOMP As soon as a START is detected
Note: TXCOMP is only set at the end of the transmission. This is because after the REPEATED START,
SADR is detected again.
Reversal of Write to Read
The Host initiates the communication by a write command and finishes it by a read command. The
figure below describes the REPEATED START and the reversal from Write mode to Read mode.
Figure 42-37. Repeated Start and Reversal from Write Mode to Read Mode
S SADR W A DATA0A DATA1 SADRSrA R A DATA2 A DATA3 NA P
Cleared after read
DATA0
DATA2 DATA3
DATA1
TXCOMP
TXRDY
RXRDY
As soon as a START is detected
Read TWIHS_RHR
SVACC
SVREAD
TWD
TWIHS_RHR
TWIHS_THR
EOSACC
Notes: 
1. In this case, if TWIHS_THR has not been written at the end of the read command, the clock is
automatically stretched before the ACK.
2. TXCOMP is only set at the end of the transmission. This is because after the REPEATED START,
SADR is detected again.

----- datasheet p1084 -----
[[page 1084]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1084
42.7.5.5. Using the DMA Controller (DMAC) in Client Mode
The use of the DMAC significantly reduces the CPU load.
42.7.5.5.1. Data Transmit with the DMA in Client Mode
The following procedure shows an example to transmit data with DMA.
1. Initialize the transmit DMA (memory pointers, transfer size, etc).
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
TWIHS_CR.PECEN will send/check the PEC field in the current transfer. The PEC generator is always
updated on every bit transmitted or received, so that PEC handling on the following linked transfers
is correct.
In Client Receiver mode, the Host calculates a PEC value and transmits it to the Client after all data
bytes have been transmitted. Upon reception of this PEC byte, the Client compares it to the PEC
value it has computed itself. If the values match, the data was received correctly, and the Client
returns an ACK to the Host. If the PEC values differ, data was corrupted, and the Client returns a
NACK value. TWIHS_SR.PECERR is set automatically if a PEC error occurred.
In Client Transmitter mode, the Client calculates a PEC value and transmits it to the Host after all
data bytes have been transmitted. Upon reception of this PEC byte, the Host compares it to the PEC
value it has computed itself. If the values match, the data was received correctly. If the PEC values
differ, data was corrupted, and the Host must take appropriate action.
See Client Read Write Flowcharts for detailed flowcharts.

----- datasheet p1085 -----
[[page 1085]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1085
42.7.5.6.2. Timeouts
The TWIHS SMBus Timing Register (TWIHS_SMBTR) configures the SMBus timeout values. If a
timeout occurs, the Client leaves the bus. The TOUT bit is also set in TWIHS_SR.
42.7.5.7. High-Speed Client Mode
High-speed mode is enabled when a one is written to TWIHS_CR.HSEN. Furthermore, the analog
pad filter must be enabled, a one must be written to TWIHS_FILTR.PADFEN and the FILT bit must
be cleared. TWIHS High-speed mode operation is similar to TWIHS operation with the following
exceptions:
1. A Host code is received first at normal speed before entering High-speed mode period.
2. When TWIHS High-speed mode is active, clock stretching is only allowed after acknowledge
(ACK), not-acknowledge (NACK), START (S) or REPEATED START (Sr) (as consequence OVF may
happen).
TWIHS High-speed mode allows transfers of up to 3.4 Mbit/s.
The TWIHS Client in High-speed mode requires that Client clock stretching is disabled (SCLWSDIS bit
at ‘1’). The peripheral clock must run at a minimum of 11 MHz (assuming the system has no latency).
Note: When Client clock stretching is disabled, the TWIHS_RHR must always be read before
receiving the next data (Host write frame). It is strongly recommended to use either the polling
method on the RXRDY flag in TWIHS_SR, or the DMA. If the receive is managed by an interrupt, the
TWIHS interrupt priority must be set to the right level and its latency minimized to avoid receive
overrun.
Note: When Client clock stretching is disabled, the TWIHS_THR must be filled with the first data to
send before the beginning of the frame (Host read frame). It is strongly recommended to use either
the polling method on the TXRDY flag in TWIHS_SR, or the DMA. If the transmit is managed by an
interrupt, the TWIHS interrupt priority must be set to the right level and its latency minimized to
avoid transmit underrun.
42.7.5.7.1. Read/Write Operation
A TWIHS high-speed frame always begins with the following sequence:
1. START condition (S)
2. Host Code (0000 1XXX)
3. Not-acknowledge (NACK)
When the TWIHS is programmed in Client mode and TWIHS High-speed mode is activated, Host
code matching is activated and internal timings are set to match the TWIHS High-speed mode
requirements.
Figure 42-38. High-Speed Mode Read/Write
SADR R/WS HOST CODE NA DATA A/NA PSr A
SADR R/WS HOST CODE NA DATA A/NA SrSr A SADR P
F/S Mode
F/S Mode HS Mode
HS Mode
F/S Mode
F/S Mode

----- datasheet p1086 -----
[[page 1086]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1086
42.7.5.7.2. Usage
TWIHS High-speed mode usage is the same as the standard TWIHS (See Read/Write Flowcharts).
42.7.5.8. Asynchronous Partial Wakeup (SleepWalking)
The TWIHS includes an asynchronous start condition detector. It is capable of waking the device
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
TWIHS_SWMR.DATAM configures the data to match on the first received byte.
When the system is in Active mode and the TWIHS enters Asynchronous Partial Wakeup mode, the
flag SVACC must be programmed as the unique source of the TWIHS interrupt and the data match
comparison must be disabled.
When the system exits Wait mode as the result of a matching condition, the SVACC flag is used to
determine if the TWIHS is the source of exit.
Figure 42-39. Address Match Only (Data Matching Disabled)
SADR R/W DATA A/NA PS A
Address Matching Area
A/NA DATA
Clock
Stretching
PClk
Startup
PClk_request
PClk
SystemWakeUp_req

----- datasheet p1087 -----
[[page 1087]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1087
Figure 42-40. No Address Match (Data Matching Disabled)
SADR R/W PSN A
Address Matching Area
Clock
Stretching
PClk
Startup
PClk_request
PClk
SystemWakeUp_req
Figure 42-41. Address Match and Data Match (Data Matching Enabled)
SADR W DATA A/NA PS A
Address Matching + Data Matching Area
A DATA
Clock
Stretching
PClk
Startup
PClk_request
PClk
SystemWakeUp_req
Figure 42-42. Address Match and No Data Match (Data Matching Enabled)
SADR W DATA NA PSA
Address Matching + Data Matching Area
NA DATA
Clock
Stretching
PClk
Startup
PClk_request
PClk
SystemWakeUp_req

----- datasheet p1088 -----
[[page 1088]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1088
42.7.5.9. Client Read Write Flowcharts
The flowchart below illustrates an example of read and write operations in Client mode. A polling
or interrupt method can be used to check the status bits. The interrupt method requires that
TWIHS_IER be configured first.
Figure 42-43. Read Write Flowchart in Client Mode
Set the CLIENT mode: 
SADR + MSDIS + SVEN
SVACC = 1 ?
TXCOMP = 1 ?
GACC = 1 ?
Decoding of the 
programming sequence
Prog seq
OK ?
Change SADR 
SVREAD = 1 ?
Read Status Register
RXRDY= 1 ?
Read TWIHS_RHR
TXRDY= 1 ?EOSACC = 1 ?
Write in TWIHS_THR
END
GENERAL CALL TREATMENT
No
No
No
No
No
No
No
No

----- datasheet p1089 -----
[[page 1089]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1089
Figure 42-44. Read Write Flowchart in Client Mode with SMBus PEC
Set CLIENT mode:
SADR + MSDIS + SVEN + SMBEN + PECEN
SVACC = 1 ?
TXCOMP = 1 ?
GACC = 1 ?
Decoding of the 
programming sequence
Prog seq
OK ?
Change SADR 
SVREAD = 1 ?
Read Status Register
RXRDY= 1 ?
Read TWIHS_RHR
TXRDY= 1 ?EOSACC = 1 ?
Write in TWIHS_THR
END
GENERAL CALL TREATMENT
No
No
No
No
No
No
No
Last data to read ?
Write in PECRQ
Last data sent ?
No
Write in PECRQ
No

----- datasheet p1090 -----
[[page 1090]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1090
Figure 42-45. Read Write Flowchart in Client Mode with SMBus PEC and Alternative Command Mode
Set CLIENT mode:
SADR + MSDIS + SVEN + SMBEN + PECEN + ACMEN
SVACC = 1 ?
TXCOMP = 1 ?
GACC = 1 ?
Decoding of the 
programming sequence
Prog seq
OK ?
Change SADR 
SVREAD = 1 ?
Read Status Register
RXRDY= 1 ?
Read TWIHS_RHR
TXRDY= 1 ?EOSACC = 1 ?
Write in TWIHS_THR
END
GENERAL CALL TREATMENT
No
No
No
No
No
No
No
No
42.7.6. TWIHS Comparison Function on Received Character
The comparison function differs if asynchronous partial wakeup (SleepWalking) is enabled or not.
If asynchronous partial wakeup is disabled (see the section “Power Management Controller (PMC)”),
the TWIHS can extend the address matching on up to three Client addresses. The SADR1EN,
SADR2EN and SADR3EN bits in TWIHS_SMR enable address matching on additional addresses which
can be configured through SADR1, SADR2 and SADR3 fields in the TWIHS_SWMR. The DATAMEN bit
in the TWIHS_SMR has no effect.
The SVACC bit is set when there is a comparison match with the received Client address.
42.7.7. Register Write Protection
To prevent any single software error from corrupting TWIHS behavior, certain registers in the
address space can be write-protected by setting the WPEN bit in the TWIHS Write Protection Mode
Register (TWIHS_WPMR).

----- datasheet p1091 -----
[[page 1091]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1091
If a write access to a write-protected register is detected, the WPVS bit in the TWIHS Write Protection
Status Register (TWIHS_WPSR) is set and the field WPVSRC indicates the register in which the write
access has been attempted.
The WPVS bit is automatically cleared after reading TWIHS_WPSR.
The following registers can be write-protected:
• TWIHS Clock Waveform Generator Register

----- datasheet p1092 -----
[[page 1092]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1092
42.8. Register Summary
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x00 TWIHS_CR
7:0 SWRST QUICK SVDIS SVEN MSDIS MSEN STOP START
15:8 CLEAR PECRQ PECDIS PECEN SMBDIS SMBEN HSDIS HSEN
23:16             ACMDIS ACMEN
31:24     FIFODIS FIFOEN   LOCKCLR   THRCLR
0x04 TWIHS_MMR
7:0                
15:8       MREAD     IADRSZ[1:0]
23:16   DADR[6:0]
31:24                
0x08 TWIHS_SMR
7:0   SCLWSDIS     SMHH SMDA   NACKEN
15:8   MASK[6:0]
23:16   SADR[6:0]
31:24 DATAMEN SADR3EN SADR2EN SADR1EN        
0x0C TWIHS_IADR
7:0 IADR[7:0]
15:8 IADR[15:8]
23:16 IADR[23:16]
31:24                
0x10 TWIHS_CWGR
7:0 CLDIV[7:0]
15:8 CHDIV[7:0]
23:16           CKDIV[2:0]
31:24     HOLD[5:0]
0x14
...
0x1F
Reserved                  
0x20 TWIHS_SR
7:0 UNRE OVRE GACC SVACC SVREAD TXRDY RXRDY TXCOMP
15:8         EOSACC SCLWS ARBLST NACK
23:16     SMBHHM SMBDAM PECERR TOUT   MCACK
31:24             SDA SCL
0x24 TWIHS_IER
7:0 UNRE OVRE GACC SVACC   TXRDY RXRDY TXCOMP
15:8         EOSACC SCL_WS ARBLST NACK
23:16     SMBHHM SMBDAM PECERR TOUT   MCACK
31:24                
0x28 TWIHS_IDR
7:0 UNRE OVRE GACC SVACC   TXRDY RXRDY TXCOMP
15:8         EOSACC SCL_WS ARBLST NACK
23:16     SMBHHM SMBDAM PECERR TOUT   MCACK
31:24                
0x2C TWIHS_IMR
7:0 UNRE OVRE GACC SVACC   TXRDY RXRDY TXCOMP
15:8         EOSACC SCL_WS ARBLST NACK
23:16     SMBHHM SMBDAM PECERR TOUT   MCACK
31:24                
0x30 TWIHS_RHR
7:0 RXDATA[7:0]
15:8                
23:16                
31:24                
0x34 TWIHS_THR
7:0 TXDATA[7:0]
15:8                
23:16                
31:24                
0x38 TWIHS_SMBTR
7:0         PRESC[3:0]
15:8 TLOWS[7:0]
23:16 TLOWM[7:0]
31:24 THMAX[7:0]
0x3C
...
0x43
Reserved                  
0x44 TWIHS_FILTR
7:0           PADFCFG PADFEN FILT
15:8           THRES[2:0]
23:16                
31:24

----- datasheet p1093 -----
[[page 1093]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1093
Register Summary (continued)
Offset Name Bit Pos. 7 6 5 4 3 2 1 0
0x48
...
0x4B
Reserved                  
0x4C TWIHS_SWMR
7:0   SADR1[6:0]
15:8   SADR2[6:0]
23:16   SADR3[6:0]
31:24 DATAM[7:0]
0x50
...
0xE3
Reserved                  
0xE4 TWIHS_WPMR
7:0               WPEN
15:8 WPKEY[7:0]
23:16 WPKEY[15:8]
31:24 WPKEY[23:16]
0xE8 TWIHS_WPSR
7:0               WPVS
15:8 WPVSRC[7:0]
23:16 WPVSRC[15:8]
31:24 WPVSRC[23:16]

----- datasheet p1094 -----
[[page 1094]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1094
42.8.1. TWIHS Control Register
Name:  TWIHS_CR
Offset:  0x00
Reset:  –
Property:  Write-only
Bit  31 30 29 28 27 26 25 24  
      FIFODIS FIFOEN   LOCKCLR   THRCLR  
Access  W W W W  
Reset  – – – –  
Bit  23 22 21 20 19 18 17 16  
              ACMDIS ACMEN  
Access  W W  
Reset  – –  
Bit  15 14 13 12 11 10 9 8  
  CLEAR PECRQ PECDIS PECEN SMBDIS SMBEN HSDIS HSEN  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit  7 6 5 4 3 2 1 0  
  SWRST QUICK SVDIS SVEN MSDIS MSEN STOP START  
Access  W W W W W W W W  
Reset  – – – – – – – –  
Bit 29 – FIFODIS FIFO Disable
Value Description
0 No effect.
1 Disables the Transmit and Receive FIFOs.
Bit 28 – FIFOEN FIFO Enable
Value Description
0 No effect.
1 Enables the Transmit and Receive FIFOs.
Bit 26 – LOCKCLR Lock Clear
Value Description
0 No effect.
1 Clears the TWIHS FSM lock.
Bit 24 – THRCLR Transmit Holding Register Clear
Value Description
0 No effect.
1 Clears the Transmit Holding Register and sets TXRDY, TXCOMP flags.
Bit 17 – ACMDIS Alternative Command Mode Disable
Value Description
0 No effect.

----- datasheet p1095 -----
[[page 1095]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1095
Value Description
1 Alternative Command mode disabled.
Bit 16 – ACMEN Alternative Command Mode Enable
Value Description
0 No effect.
1 Alternative Command mode enabled.
Bit 15 – CLEAR Bus CLEAR Command
Value Description
0 No effect.
1 If Host mode is enabled, sends a bus clear command.
Bit 14 – PECRQ PEC Request
Value Description
0 No effect.
1 A PEC check or transmission is requested.
Bit 13 – PECDIS Packet Error Checking Disable
Value Description
0 No effect.
1 SMBus PEC (CRC) generation and check disabled.
Bit 12 – PECEN Packet Error Checking Enable
Value Description
0 No effect.
1 SMBus PEC (CRC) generation and check enabled.
Bit 11 – SMBDIS SMBus Mode Disabled
Value Description
0 No effect.
1 SMBus mode disabled.
Bit 10 – SMBEN SMBus Mode Enabled
Value Description
0 No effect.
1 If SMBDIS = 0, SMBus mode enabled.
Bit 9 – HSDIS TWIHS High-Speed Mode Disabled
Value Description
0 No effect.
1 High-speed mode disabled.
Bit 8 – HSEN TWIHS High-Speed Mode Enabled
Value Description
0 No effect.
1 High-speed mode enabled.
Bit 7 – SWRST Software Reset

----- datasheet p1096 -----
[[page 1096]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1096
Value Description
0 No effect.
1 Equivalent to a system reset.
Bit 6 – QUICK SMBus Quick Command
Value Description
0 No effect.
1 If Host mode is enabled, a SMBus Quick Command is sent.
Bit 5 – SVDIS TWIHS Client Mode Disabled
Value Description
0 No effect.
1 The Client mode is disabled. The shifter and holding characters (if it contains data) are transmitted in case
of read operation. In write operation, the character being transferred must be completely received before
disabling.
Bit 4 – SVEN TWIHS Client Mode Enabled
Switching from Host to Client mode is only permitted when TXCOMP = 1.
Value Description
0 No effect.
1 Enables the Client mode (SVDIS must be written to 0).
Bit 3 – MSDIS TWIHS Host Mode Disabled
Value Description
0 No effect.
1 The Host mode is disabled, all pending data is transmitted. The shifter and holding characters (if it contains
data) are transmitted in case of write operation. In read operation, the character being transferred must be
completely received before disabling.
Bit 2 – MSEN TWIHS Host Mode Enabled
Switching from Client to Host mode is only permitted when TXCOMP = 1.
Value Description
0 No effect.
1 Enables the Host mode (MSDIS must be written to 0).
Bit 1 – STOP Send a STOP Condition
Value Description
0 No effect.
1 STOP condition is sent just after completing the current byte transmission in Host Read mode.
• In single data byte Host read, both START and STOP must be set.
• In multiple data bytes Host read, the STOP must be set after the last data received but one.
• In Host Read mode, if a NACK bit is received, the STOP is automatically performed.
• In Host data write operation, a STOP condition will be sent after the transmission of the current data is
finished.
Bit 0 – START Send a START Condition
This action is necessary when the TWIHS peripheral needs to read data from a Client. When
configured in Host mode with a write operation, a frame is sent as soon as the user writes a
character in the Transmit Holding Register (TWIHS_THR).
Value Description
0 No effect.

----- datasheet p1097 -----
[[page 1097]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1097
Value Description
1 A frame beginning with a START bit is transmitted according to the features defined in the TWIHS Host Mode
Register (TWIHS_MMR).

----- datasheet p1098 -----
[[page 1098]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1098
42.8.2. TWIHS Host Mode Register
Name:  TWIHS_MMR
Offset:  0x04
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
    DADR[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
        MREAD     IADRSZ[1:0]  
Access  R/W R/W R/W  
Reset  0 0 0  
Bit  7 6 5 4 3 2 1 0  
                   
Access   
Reset   
Bits 22:16 – DADR[6:0] Device Address
The device address is used to access Client devices in Read or Write mode. These bits are only used
in Host mode.
Bit 12 – MREAD Host Read Direction
Value Description
0 Host write direction.
1 Host read direction.
Bits 9:8 – IADRSZ[1:0] Internal Device Address Size
Value Name Description
0 NONE No internal device address
1 1_BYTE One-byte internal device address
2 2_BYTE Two-byte internal device address
3 3_BYTE Three-byte internal device address

----- datasheet p1099 -----
[[page 1099]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1099
42.8.3. TWIHS Client Mode Register
Name:  TWIHS_SMR
Offset:  0x08
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  DATAMEN SADR3EN SADR2EN SADR1EN          
Access  R/W R/W R/W R/W  
Reset  0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
    SADR[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
    MASK[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
    SCLWSDIS     SMHH SMDA   NACKEN  
Access  R/W R/W R/W R/W  
Reset  0 0 0 0  
Bit 31 – DATAMEN Data Matching Enable
Value Description
0 Data matching on first received data is disabled.
1 Data matching on first received data is enabled.
Bit 30 – SADR3EN Client Address 3 Enable
Value Description
0 Client address 3 matching is disabled.
1 Client address 3 matching is enabled.
Bit 29 – SADR2EN Client Address 2 Enable
Value Description
0 Client address 2 matching is disabled.
1 Client address 2 matching is enabled.
Bit 28 – SADR1EN Client Address 1 Enable
Value Description
0 Client address 1 matching is disabled.
1 Client address 1 matching is enabled.
Bits 22:16 – SADR[6:0] Client Address
The Client device address is used in Client mode in order to be accessed by Host devices in Read or
Write mode.

----- datasheet p1100 -----
[[page 1100]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1100
SADR must be programmed before enabling the Client mode or after a general call. Writes at other
times have no effect.
Bits 14:8 – MASK[6:0] Client Address Mask
A mask can be applied on the Client device address in Client mode in order to allow multiple
address answer. For each bit of the MASK field set to 1, the corresponding SADR bit is masked.
If the MASK field value is 0, no mask is applied to the SADR field.
Bit 6 – SCLWSDIS Clock Wait State Disable
Value Description
0 No effect.
1 Clock stretching disabled in Client mode, OVRE and UNRE indicate an overrun/underrun.
Bit 3 – SMHH SMBus Host Header
Value Description
0 Acknowledge of the SMBus host header disabled.
1 Acknowledge of the SMBus host header enabled.
Bit 2 – SMDA SMBus Default Address
Value Description
0 Acknowledge of the SMBus default address disabled.
1 Acknowledge of the SMBus default address enabled.
Bit 0 – NACKEN Client Receiver Data Phase NACK enable
Value Description
0 Normal value to be returned in the ACK cycle of the data phase in Client Receiver mode.
1 NACK value to be returned in the ACK cycle of the data phase in Client Receiver mode.

----- datasheet p1101 -----
[[page 1101]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1101
42.8.4. TWIHS Internal Address Register
Name:  TWIHS_IADR
Offset:  0x0C
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
  IADR[23:16]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  IADR[15:8]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  IADR[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 23:0 – IADR[23:0] Internal Address
0, 1, 2 or 3 bytes depending on IADRSZ.

----- datasheet p1102 -----
[[page 1102]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1102
42.8.5. TWIHS Clock Waveform Generator Register
Name:  TWIHS_CWGR
Offset:  0x10
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the WPEN bit is cleared in the TWIHS Write Protection Mode
Register.
TWIHS_CWGR is used in Host mode only.
Bit  31 30 29 28 27 26 25 24  
      HOLD[5:0]  
Access  R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
            CKDIV[2:0]  
Access  R/W R/W R/W  
Reset  0 0 0  
Bit  15 14 13 12 11 10 9 8  
  CHDIV[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  CLDIV[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bits 29:24 – HOLD[5:0] TWD Hold Time Versus TWCK Falling
If High-speed mode is selected TWD is internally modified on the TWCK falling edge to meet the I2C
specified maximum hold time, else if High-speed mode is not configured TWD is kept unchanged
after TWCK falling edge for a period of (HOLD + 3) × tperipheral clock.
Bits 18:16 – CKDIV[2:0] Clock Divider
The CKDIV is used to increase both SCL high and low periods.
Bits 15:8 – CHDIV[7:0] Clock High Divider
The SCL high period is defined as follows:
thigh = ((CHDIV × 2CKDIV) + 3) × tperipheral clock
Bits 7:0 – CLDIV[7:0] Clock Low Divider
The SCL low period is defined as follows:
tlow = ((CLDIV × 2CKDIV) + 3) × tperipheral clock

----- datasheet p1103 -----
[[page 1103]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1103
42.8.6. TWIHS Status Register
Name:  TWIHS_SR
Offset:  0x20
Reset:  0x03000009
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
              SDA SCL  
Access  R R  
Reset  1 1  
Bit  23 22 21 20 19 18 17 16  
      SMBHHM SMBDAM PECERR TOUT   MCACK  
Access  R R R R R  
Reset  0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
          EOSACC SCLWS ARBLST NACK  
Access  R R R R  
Reset  0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  UNRE OVRE GACC SVACC SVREAD TXRDY RXRDY TXCOMP  
Access  R R R R R R R R  
Reset  0 0 0 0 1 0 0 1  
Bit 25 – SDA SDA Line Value
Value Description
0 SDA line sampled value is ‘0’.
1 SDA line sampled value is ‘1’.
Bit 24 – SCL SCL Line Value
Value Description
0 SCL line sampled value is ‘0’.
1 SCL line sampled value is ‘1.’
Bit 21 – SMBHHM SMBus Host Header Address Match (cleared on read)
Value Description
0 No SMBus Host Header Address received since the last read of TWIHS_SR.
1 An SMBus Host Header Address was received since the last read of TWIHS_SR.
Bit 20 – SMBDAM SMBus Default Address Match (cleared on read)
Value Description
0 No SMBus Default Address received since the last read of TWIHS_SR.
1 An SMBus Default Address was received since the last read of TWIHS_SR.
Bit 19 – PECERR PEC Error (cleared on read)
Value Description
0 No SMBus PEC error occurred since the last read of TWIHS_SR.

----- datasheet p1104 -----
[[page 1104]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1104
Value Description
1 An SMBus PEC error occurred since the last read of TWIHS_SR.
Bit 18 – TOUT Timeout Error (cleared on read)
Value Description
0 No SMBus timeout occurred since the last read of TWIHS_SR.
1 An SMBus timeout occurred since the last read of TWIHS_SR.
Bit 16 – MCACK Host Code Acknowledge (cleared on read)
MACK used in Client mode:
Value Description
0 No Host Code has been received since the last read of TWIHS_SR.
1 A Host Code has been received since the last read of TWIHS_SR.
Bit 11 – EOSACC End Of Client Access (cleared on read)
This bit is used in Client mode only.
EOSACC behavior can be seen in Repeated Start and Reversal from Read Mode to Write Mode and
Repeated Start and Reversal from Write Mode to Read Mode.
Value Description
0 A Client access is being performing.
1 The Client Access is finished. End Of Client Access is automatically set as soon as SVACC is reset.
Bit 10 – SCLWS Clock Wait State
This bit is used in Client mode only.
SCLWS behavior can be seen in the figures, Clock Stretching in Read Mode and Clock Stretching in
Write Mode.
Value Description
0 The clock is not stretched.
1 The clock is stretched. TWIHS_THR / TWIHS_RHR buffer is not filled / emptied before the transmission /
reception of a new character.
Bit 9 – ARBLST Arbitration Lost (cleared on read)
This bit is used in Host mode only.
Value Description
0 Arbitration won.
1 Arbitration lost. Another Host of the TWIHS bus has won the multiHost arbitration. TXCOMP is set at the same
time.
Bit 8 – NACK Not Acknowledged (cleared on read)
• NACK used in Host mode:
0: Each data byte has been correctly received by the far-end side TWIHS Client component.
1: A data or address byte has not been acknowledged by the Client component. Set at the same time
as TXCOMP.
• NACK used in Client Read mode:
0: Each data byte has been correctly received by the Host.
1: In Read mode, a data byte has not been acknowledged by the Host. When NACK is set, the user
must not fill TWIHS_THR even if TXRDY is set, because it means that the Host stops the data transfer
or re-initiate it.
Note: In Client Write mode, all data are acknowledged by the TWIHS.

----- datasheet p1105 -----
[[page 1105]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1105
Bit 7 – UNRE Underrun Error (cleared on read)
This bit is used only if clock stretching is disabled.
Value Description
0 TWIHS_THR has been filled on time.
1 TWIHS_THR has not been filled on time.
Bit 6 – OVRE Overrun Error (cleared on read)
This bit is used only if clock stretching is disabled.
Value Description
0 TWIHS_RHR has not been loaded while RXRDY was set.
1 TWIHS_RHR has been loaded while RXRDY was set. Reset by read in TWIHS_SR when TXCOMP is set.
Bit 5 – GACC General Call Access (cleared on read)
This bit is used in Client mode only.
GACC behavior can be seen in Host Performs a General Call.
Value Description
0 No general call has been detected.
1 A general call has been detected. After the detection of general call, if need be, the user may acknowledge this
access and decode the following bytes and respond according to the value of the bytes.
Bit 4 – SVACC Client Access
This bit is used in Client mode only.
SVACC behavior can be seen in Read Access Ordered by a Host, Clock Stretching in Read Mode,
Repeated Start and Reversal from Read Mode to Write Mode and Repeated Start and Reversal from
Write Mode to Read Mode.
Value Description
0 TWIHS is not addressed. SVACC is automatically cleared after a NACK or a STOP condition is detected.
1 Indicates that the address decoding sequence has matched (A Host has sent SADR). SVACC remains high until a
NACK or a STOP condition is detected.
Bit 3 – SVREAD Client Read
This bit is used in Client mode only. When SVACC is low (no Client access has been detected) SVREAD
is irrelevant.
SVREAD behavior can be seen in Read Access Ordered by a Host, Clock Stretching in Read Mode,
Repeated Start and Reversal from Read Mode to Write Mode and Repeated Start and Reversal from
Write Mode to Read Mode.
Value Description
0 Indicates that a write access is performed by a Host.
1 Indicates that a read access is performed by a Host.
Bit 2 – TXRDY Transmit Holding Register Ready (cleared by writing TWIHS_THR)
• TXRDY used in Host mode:
0: The transmit holding register has not been transferred into the internal shifter. Set to 0 when
writing into TWIHS_THR.
1: As soon as a data byte is transferred from TWIHS_THR to internal shifter or if a NACK error is
detected, TXRDY is set at the same time as TXCOMP and NACK. TXRDY is also set when MSEN is set
(enables TWIHS).
TXRDY behavior in Host mode can be seen in Host Write with One Data Byte, Host Write with
Multiple Data Bytes and Host Write with One-Byte Internal Address and Multiple Data Bytes.
• TXRDY used in Client mode:

----- datasheet p1106 -----
[[page 1106]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1106
0: As soon as data is written in the TWIHS_THR, until this data has been transmitted and
acknowledged (ACK or NACK).
1: Indicates that the TWIHS_THR is empty and that data has been transmitted and acknowledged.
If TXRDY is high and if a NACK has been detected, the transmission is stopped. Thus when TRDY =
NACK = 1, the user must not fill TWIHS_THR to avoid losing it.
TXRDY behavior in Client mode can be seen in Read Access Ordered by a Host, Clock Stretching in
Read Mode, Repeated Start and Reversal from Read Mode to Write Mode and Repeated Start and
Reversal from Write Mode to Read Mode.
Bit 1 – RXRDY Receive Holding Register Ready (cleared by reading TWIHS_RHR)
RXRDY behavior in Host mode can be seen in Host Read with One Data Byte, Host Read with
Multiple Data Bytes and Host Read Clock Stretching with Multiple Data Bytes.
RXRDY behavior in Client mode can be seen in Write Access Ordered by a Host, Clock Stretching in
Write Mode, Repeated Start and Reversal from Read Mode to Write Mode and Repeated Start and
Reversal from Write Mode to Read Mode.
Value Description
0 No character has been received since the last TWIHS_RHR read operation.
1 A byte has been received in the TWIHS_RHR since the last read.
Bit 0 – TXCOMP Transmission Completed (cleared by writing TWIHS_THR)
• TXCOMP used in Host mode:
0: During the length of the current frame.
1: When both holding register and internal shifter are empty and STOP condition has been sent.
TXCOMP behavior in Host mode can be seen in Host Write with One-Byte Internal Address and
Multiple Data Bytes and in Host Read with Multiple Data Bytes.
• TXCOMP used in Client mode:
0: As soon as a START is detected.
1: After a STOP or a REPEATED START + an address different from SADR is detected.
TXCOMP behavior in Client mode can be seen in Clock Stretching in Read Mode, Clock Stretching in
Write Mode, Repeated Start and Reversal from Read Mode to Write Mode and Repeated Start and
Reversal from Write Mode to Read Mode.

----- datasheet p1107 -----
[[page 1107]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1107
42.8.7. TWIHS SMBus Timing Register
Name:  TWIHS_SMBTR
Offset:  0x38
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the WPEN bit is cleared in the TWIHS Write Protection Mode
Register.
Bit  31 30 29 28 27 26 25 24  
  THMAX[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  TLOWM[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  TLOWS[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
          PRESC[3:0]  
Access  R/W R/W R/W R/W  
Reset  0 0 0 0  
Bits 31:24 – THMAX[7:0] Clock High Maximum Cycles
Clock cycles in clock high maximum count. Prescaled by PRESC. Used for bus free detection. Used to
time THIGH:MAX.
Bits 23:16 – TLOWM[7:0] Host Clock Stretch Maximum Cycles
Value Description
0 TLOW:MEXT timeout check disabled.
1–255 Clock cycles in Host maximum clock stretch count. Prescaled by PRESC. Used to time TLOW:MEXT.
Bits 15:8 – TLOWS[7:0] Client Clock Stretch Maximum Cycles
Value Description
0 TLOW:SEXT timeout check disabled.
1–255 Clock cycles in Client maximum clock stretch count. Prescaled by PRESC. Used to time TLOW:SEXT.
Bits 3:0 – PRESC[3:0] SMBus Clock Prescaler
Used to specify how to prescale the TLOWS, TLOWM and THMAX counters in SMBTR. Counters are
prescaled according to the following formula:
fPrescaled =
fperipheral clock
2 PRESC + 1

----- datasheet p1108 -----
[[page 1108]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1108
42.8.8. TWIHS Filter Register
Name:  TWIHS_FILTR
Offset:  0x44
Reset:  0x00000000
Property:  Read/Write
TWIHS digital input filtering follows a majority decision based on three samples from SDA/SCL lines
at peripheral clock frequency.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
                   
Access   
Reset   
Bit  15 14 13 12 11 10 9 8  
            THRES[2:0]  
Access  R/W R/W R/W  
Reset  0 0 0  
Bit  7 6 5 4 3 2 1 0  
            PADFCFG PADFEN FILT  
Access  R/W R/W R/W  
Reset  0 0 0  
Bits 10:8 – THRES[2:0] Digital Filter Threshold
Value Description
0 No filtering applied on TWIHS inputs.
1–7 Maximum pulse width of spikes to be suppressed by the input filter, defined in peripheral clock cycles.
Bit 2 – PADFCFG PAD Filter Config
See the electrical characteristics section for filter configuration details.
Bit 1 – PADFEN PAD Filter Enable
Value Description
0 PAD analog filter is disabled.
1 PAD analog filter is enabled. (The analog filter must be enabled if High-speed mode is enabled.)
Bit 0 – FILT RX Digital Filter
Value Description
0 No filtering applied on TWIHS inputs.
1 TWIHS input filtering is active (only in Standard and Fast modes)

----- datasheet p1109 -----
[[page 1109]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1109
42.8.9. TWIHS Interrupt Enable Register
Name:  TWIHS_IER
Offset:  0x24
Reset:  –
Property:  Write-only
The following configuration values are valid for all listed bit names of this register:
0: No effect.
1: Enables the corresponding interrupt.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
      SMBHHM SMBDAM PECERR TOUT   MCACK  
Access  W W W W W  
Reset  – – – – –  
Bit  15 14 13 12 11 10 9 8  
          EOSACC SCL_WS ARBLST NACK  
Access  W W W W  
Reset  – – – –  
Bit  7 6 5 4 3 2 1 0  
  UNRE OVRE GACC SVACC   TXRDY RXRDY TXCOMP  
Access  W W W W W W W  
Reset  – – – – – – –  
Bit 21 – SMBHHM SMBus Host Header Address Match Interrupt Enable
Bit 20 – SMBDAM SMBus Default Address Match Interrupt Enable
Bit 19 – PECERR PEC Error Interrupt Enable
Bit 18 – TOUT Timeout Error Interrupt Enable
Bit 16 – MCACK Host Code Acknowledge Interrupt Enable
Bit 11 – EOSACC End Of Client Access Interrupt Enable
Bit 10 – SCL_WS Clock Wait State Interrupt Enable
Bit 9 – ARBLST Arbitration Lost Interrupt Enable
Bit 8 – NACK Not Acknowledge Interrupt Enable
Bit 7 – UNRE Underrun Error Interrupt Enable
Bit 6 – OVRE Overrun Error Interrupt Enable

----- datasheet p1110 -----
[[page 1110]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1110
Bit 5 – GACC General Call Access Interrupt Enable
Bit 4 – SVACC Client Access Interrupt Enable
Bit 2 – TXRDY Transmit Holding Register Ready Interrupt Enable
Bit 1 – RXRDY Receive Holding Register Ready Interrupt Enable
Bit 0 – TXCOMP Transmission Completed Interrupt Enable

----- datasheet p1111 -----
[[page 1111]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1111
42.8.10. TWIHS Interrupt Disable Register
Name:  TWIHS_IDR
Offset:  0x28
Reset:  –
Property:  Write-only
The following configuration values are valid for all listed bit names of this register:
0: No effect.
1: Disables the corresponding interrupt.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
      SMBHHM SMBDAM PECERR TOUT   MCACK  
Access  W W W W W  
Reset  – – – – –  
Bit  15 14 13 12 11 10 9 8  
          EOSACC SCL_WS ARBLST NACK  
Access  W W W W  
Reset  – – – –  
Bit  7 6 5 4 3 2 1 0  
  UNRE OVRE GACC SVACC   TXRDY RXRDY TXCOMP  
Access  W W W W W W W  
Reset  – – – – – – –  
Bit 21 – SMBHHM SMBus Host Header Address Match Interrupt Disable
Bit 20 – SMBDAM SMBus Default Address Match Interrupt Disable
Bit 19 – PECERR PEC Error Interrupt Disable
Bit 18 – TOUT Timeout Error Interrupt Disable
Bit 16 – MCACK Host Code Acknowledge Interrupt Disable
Bit 11 – EOSACC End Of Client Access Interrupt Disable
Bit 10 – SCL_WS Clock Wait State Interrupt Disable
Bit 9 – ARBLST Arbitration Lost Interrupt Disable
Bit 8 – NACK Not Acknowledge Interrupt Disable
Bit 7 – UNRE Underrun Error Interrupt Disable
Bit 6 – OVRE Overrun Error Interrupt Disable

----- datasheet p1112 -----
[[page 1112]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1112
Bit 5 – GACC General Call Access Interrupt Disable
Bit 4 – SVACC Client Access Interrupt Disable
Bit 2 – TXRDY Transmit Holding Register Ready Interrupt Disable
Bit 1 – RXRDY Receive Holding Register Ready Interrupt Disable
Bit 0 – TXCOMP Transmission Completed Interrupt Disable

----- datasheet p1113 -----
[[page 1113]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1113
42.8.11. TWIHS Interrupt Mask Register
Name:  TWIHS_IMR
Offset:  0x2C
Reset:  0x00000000
Property:  Read-only
The following configuration values are valid for all listed bit names of this register:
0: The corresponding interrupt is disabled.
1: The corresponding interrupt is enabled.
Bit  31 30 29 28 27 26 25 24  
                   
Access   
Reset   
Bit  23 22 21 20 19 18 17 16  
      SMBHHM SMBDAM PECERR TOUT   MCACK  
Access  R R R R R  
Reset  0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
          EOSACC SCL_WS ARBLST NACK  
Access  R R R R  
Reset  0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  UNRE OVRE GACC SVACC   TXRDY RXRDY TXCOMP  
Access  R R R R R R R  
Reset  0 0 0 0 0 0 0  
Bit 21 – SMBHHM SMBus Host Header Address Match Interrupt Mask
Bit 20 – SMBDAM SMBus Default Address Match Interrupt Mask
Bit 19 – PECERR PEC Error Interrupt Mask
Bit 18 – TOUT Timeout Error Interrupt Mask
Bit 16 – MCACK Host Code Acknowledge Interrupt Mask
Bit 11 – EOSACC End Of Client Access Interrupt Mask
Bit 10 – SCL_WS Clock Wait State Interrupt Mask
Bit 9 – ARBLST Arbitration Lost Interrupt Mask
Bit 8 – NACK Not Acknowledge Interrupt Mask
Bit 7 – UNRE Underrun Error Interrupt Mask
Bit 6 – OVRE Overrun Error Interrupt Mask

----- datasheet p1114 -----
[[page 1114]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1114
Bit 5 – GACC General Call Access Interrupt Mask
Bit 4 – SVACC Client Access Interrupt Mask
Bit 2 – TXRDY Transmit Holding Register Ready Interrupt Mask
Bit 1 – RXRDY Receive Holding Register Ready Interrupt Mask
Bit 0 – TXCOMP Transmission Completed Interrupt Mask

----- datasheet p1115 -----
[[page 1115]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1115
42.8.12. TWIHS Receive Holding Register
Name:  TWIHS_RHR
Offset:  0x30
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
  RXDATA[7:0]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
Bits 7:0 – RXDATA[7:0] Host or Client Receive Holding Data

----- datasheet p1116 -----
[[page 1116]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1116
42.8.13. TWIHS SleepWalking Matching Register
Name:  TWIHS_SWMR
Offset:  0x4C
Reset:  0x00000000
Property:  Read/Write
This register can only be written if the WPEN bit is cleared in the TWIHS Write Protection Mode
Register.
Bit  31 30 29 28 27 26 25 24  
  DATAM[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
    SADR3[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
    SADR2[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
    SADR1[6:0]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0  
Bits 31:24 – DATAM[7:0] Data Match
The TWIHS module extends the SleepWalking matching process to the first received data, comparing
it with DATAM if DATAMEN bit is enabled.
Bits 22:16 – SADR3[6:0] Client Address 3
Client address 3. The TWIHS module matches on this additional address if SADR3EN bit is enabled.
Bits 14:8 – SADR2[6:0] Client Address 2
Client address 2. The TWIHS module matches on this additional address if SADR2EN bit is enabled.
Bits 6:0 – SADR1[6:0] Client Address 1
Client address 1. The TWIHS module matches on this additional address if SADR1EN bit is enabled.

----- datasheet p1117 -----
[[page 1117]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1117
42.8.14. TWIHS Transmit Holding Register
Name:  TWIHS_THR
Offset:  0x34
Reset:  0x00000000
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
  TXDATA[7:0]  
Access  W W W W W W W W  
Reset  0 0 0 0 0 0 0 0  
Bits 7:0 – TXDATA[7:0] Host or Client Transmit Holding Data

----- datasheet p1118 -----
[[page 1118]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1118
42.8.15. TWIHS Write Protection Mode Register
Name:  TWIHS_WPMR
Offset:  0xE4
Reset:  0x00000000
Property:  Read/Write
Bit  31 30 29 28 27 26 25 24  
  WPKEY[23:16]  
Access  W W W W W W W W  
Reset  0 0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
  WPKEY[15:8]  
Access  W W W W W W W W  
Reset  0 0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  WPKEY[7:0]  
Access  W W W W W W W W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
                WPEN  
Access  R/W  
Reset  0  
Bits 31:8 – WPKEY[23:0] Write Protection Key
Value Name Description
0x545749 PASSWD Writing any other value in this field aborts the write operation of the WPEN bit. Always reads as 0.
Bit 0 – WPEN Write Protection Enable
See Register Write Protection for the list of registers that can be write-protected.
Value Description
0 Disables the write protection if WPKEY corresponds to 0x545749 (“TWI” in ASCII).
1 Enables the write protection if WPKEY corresponds to 0x545749 (“TWI” in ASCII).

----- datasheet p1119 -----
[[page 1119]]
 SAM E70/S70/V70/V71
Two-wire Interface (TWIHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1119
42.8.16. TWIHS Write Protection Status Register
Name:  TWIHS_WPSR
Offset:  0xE8
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  WPVSRC[23:16]  
Access  R R R R R R R R  
Reset  0 0 0 0 0 0 0 0  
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
Bits 31:8 – WPVSRC[23:0] Write Protection Violation Source
When WPVS = 1, WPVSRC indicates the register address offset at which a write access has been
attempted.
Bit 0 – WPVS Write Protection Violation Status
Value Description
0 No write protection violation has occurred since the last read of the TWIHS_WPSR.
1 A write protection violation has occurred since the last read of the TWIHS_WPSR. If this violation is an
unauthorized attempt to write a protected register, the associated violation is reported into field WPVSRC.

----- errata p30 -----
[[page 30]]
19. TWI High-Speed (TWIHS)
19.1 I2C Hold Timing Incompatibility
The TWIHS module is not compatible with I2C hold timing. The divider to program the hold time is too short to
achieve the expected hold time at high frequency. The achieved time is 227 ns maximum at 150 MHz, instead of the
required 300 ns.
Workaround
None.
Affected Silicon Revisions
A B
X
19.2 Clear Command
A bus reset using the CLEAR bit of the TWIHS Control register does not work correctly during a bus busy state.
Workaround
Reconfigure the TWCK line in GPIO output and generate nine clock pulses through software to unlock the I2C device.
After that the TWCK line can be reconfigured as a peripheral line.
Affected Silicon Revisions
A B
X
 SAM E70/S70/V70/V71 Family
TWI High-Speed (TWIHS)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 30
