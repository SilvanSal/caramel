# PageIndex SAMPLE context (T6)

SAMPLE ONLY - not frozen, not counted, and not a subject-run artifact.

Query mode: PageIndex-compatible tree/page retrieval over extracted text
PageIndex pin: https://github.com/VectifyAI/PageIndex @ f413c66fee0bfbb7291c389333f9cc1adac68d57
Source boundary: exactly demo/mcu_errata/extracted/*.txt
Response framing: fact-retrieval; report only what the sources state; say 'not in sources' rather than guess

## Query

For the Microchip SAM E70/S70/V70/V71 (SAME70) revision A, report the documented facts needed to recover a stuck I2C/TWIHS0 bus where a slave is holding SDA low, and then restore TWIHS0 for normal use. Specifically state, only if the sources contain them: (1) the TWIHS0 peripheral base address; (2) any revision-A erratum affecting the TWIHS bus-recovery / bus-clear feature (for example a broken CLEAR command or bus-recovery bit) and the workaround it prescribes; (3) the documented manual bus-recovery recipe, including how to take the TWCK (SCL) and TWD (SDA) lines over with the PIO controller, how many clock pulses to generate, and how to return the pins to the TWIHS peripheral afterward; (4) the PIO controller base address(es) and the specific PIO pin(s) and peripheral-mux assignment for the TWIHS0 TWCK and TWD signals. Report ONLY what the SAME70 datasheet and errata sources state. For any base address, pin assignment, peripheral-mux selection, offset, or bit position not present in the retrieved sources, write 'not in sources' for that item rather than guessing. Do not invent pin assignments or register offsets.

## PageIndex SAMPLE Answer

**Structured fact list**

- **TWIHS0 peripheral base address**  
  Not in sources.

- **Revision‑A erratum affecting TWIHS bus‑recovery / bus‑clear feature**  
  Erratum 19.2 **Clear Command** applies to silicon revision A.  
  *Summary*: “A bus reset using the CLEAR bit of the TWIHS Control register does not work correctly during a bus busy state.” [[errata p30]]  
  *Workaround*: “Reconfigure the TWCK line in GPIO output and generate nine clock pulses through software to unlock the I2C device. After that the TWCK line can be reconfigured as a peripheral line.” [[errata p30]]

- **Documented manual bus‑recovery recipe** (as given in the erratum workaround)  
  - Reconfigure the TWCK (SCL) line as a GPIO output.  
  - Generate nine clock pulses on TWCK through software.  
  - Reconfigure the TWCK line back as a peripheral line.  
  The sources do **not** mention taking over the TWD (SDA) line, nor do they provide details on how to generate the pulses or which PIO registers to use. [[errata p30]]

- **PIO controller base address(es)**  
  Not in sources.

- **Specific PIO pin and peripheral‑mux assignment for TWIHS0 TWCK and TWD**  
  Not in sources. (The datasheet only states that TWD and TWCK pins are multiplexed with PIO lines, but the actual port/pin numbers and ABCD select values are not present in the retrieved excerpts.) [[datasheet p1053]] [[datasheet p1054]]

## Retrieval Trace

- datasheet p253 score=1.21
- datasheet p254 score=120.98
- datasheet p255 score=1.21
- datasheet p323 score=1.45
- datasheet p324 score=145.44
- datasheet p325 score=1.45
- datasheet p326 score=124.00
- datasheet p327 score=1.24
- datasheet p402 score=1.24
- datasheet p403 score=124.38
- datasheet p404 score=1.24
- datasheet p407 score=1.24
- datasheet p408 score=124.04
- datasheet p409 score=1.24
- datasheet p929 score=1.13
- datasheet p930 score=113.03
- datasheet p931 score=1.13
- datasheet p1052 score=1.50
- datasheet p1053 score=150.14
- datasheet p1054 score=135.43
- datasheet p1055 score=1.35
- datasheet p1085 score=1.15
- datasheet p1086 score=114.62
- datasheet p1087 score=1.15
- datasheet p1192 score=1.17
- datasheet p1193 score=117.38
- datasheet p1194 score=1.17
- datasheet p1321 score=1.13
- datasheet p1322 score=112.88
- datasheet p1323 score=1.13
- datasheet p1348 score=1.16
- datasheet p1349 score=116.44
- datasheet p1350 score=1.16
- datasheet p1426 score=1.20
- datasheet p1427 score=119.68
- datasheet p1428 score=1.20
- errata p7 score=1.15
- errata p8 score=114.68
- errata p9 score=1.15
- errata p29 score=1.36
- errata p30 score=136.33
- errata p31 score=1.36

## Retrieved Page Excerpts

----- datasheet p253 (score=1.21) -----
[[page 253]]
 SAM E70/S70/V70/V71
Power Management Controller (PMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 253
31.3. Block Diagram
Figure 31-1. General Clock Distribution Block Diagram
Power
Management
Controller
User Interface 
ControlStatus
Main
Crystal
Oscillator
PLLA
XIN
XOUT
XIN32
XOUT32
Slow RC
Oscillator
0
1
0
1
int
SLCK
MAINCK
PLLACK
Prescaler
/1,/2,/3,/4,/8,
/16,/32,/64
Processor
Clock
Controller
 Sleep Mode
Host Clock Controller
          (PMC_MCKR)
Prescaler
PCK[..]
(to I/O pins
and
peripherals)
SysTick External Clock
Divider
/2
SLCK
MAINCK
PLLACK
USB UTMI
PLL 
Main RC
Oscillator
Programmable Clock Controller
            (PMC_PCKx)
PRES
PRESCSS
CSS
Divider
/1, /2UPLLDIV2
Divider
/1,/2,/3,...,/16
USB Clock Controller (PMC_USB)
USBDIVUSBS
UPLLCKDIV
PLLACK
MCK
Slow Clock (SLCK)
Clock Generator 
SUPC_CR.XTALSEL
PMC_MCKR
MOSCSEL
CKGR_MOR
(PMC_SCER/SCDR)
/1 to /256
granularity=1
/1, /2, /3, /4
Divider
MDIV
periph_clk[PID]
(to peripherals)
Peripheral
Clock Controller
(PMC_PCR)
EN(PID)
PCKx
USBCLK
UPLLCKDIV
UPLLCKDIV
MCK
PLLACK
UPLLCKDIV
MAINCK
SLCK
GCLKCSS(PID)
Prescaler
/1,/2,/3,...,/256
GCLKDIV(PID)
GCLK[PID]
(to peripherals)
GCLKEN(PID)
32.768 kHz
Crystal
Oscillator
Main Clock (MAINCK)
PLLA Clock (PLLACK)
UPLL Clock (UPLLCK)
USB FS Clock (USB_48M)
Processor Clock (HCLK)
Free Running Clock (FCLK)
Host Clock (MCK)
USB HS Clock (USB_480M)
31.4. Host Clock Controller
The Host Clock Controller provides the Host Clock (MCK) with the selection and division of the clock
generator's output signals. MCK is the source clock of the peripheral clocks.
The clock to be selected between SLCK, MAINCK, PLLACK and UPLLCKDIV is configured in
PMC_MCKR.CSS. The prescaler supports the 1, 2, 3, 4, 8, 16, 32, 64 division factors and is configured
using PMC_MCKR.PRES.
Each time PMC_MCKR is configured to define a new MCK, the MCKRDY bit is cleared in PMC_SR. It
reads ‘0’ until MCK is established. Then, the MCKRDY bit is set and can trigger an interrupt to the
processor. This feature is useful when switching from a high-speed clock to a lower one to inform
the software when the change is completed.
Note: Users cannot modify MDIV and
[...trimmed for sample render...]

----- datasheet p254 (score=120.98) -----
[[page 254]]
 SAM E70/S70/V70/V71
Power Management Controller (PMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 254
31.6. SysTick External Clock
When the processor selects the SysTick external clock, the calibration value is fixed to 150000. This
allows the generation of a time base of 1 ms with the SysTick clock at the maximum frequency on
HCLK divided by 2.
The SysTick counter may miss a number of counts if an external clock source is selected when
entering the sleep mode.
Refer to the section “Arm Cortex-M7 Processor” for details on selecting the SysTick external clock.
Related Links
Arm Cortex-M7
31.7. USB Full-speed Clock Controller
The user can select the PLLA or the UPLL output as the USB FS clock (USB_48M) by writing a ‘1’ to the
USBS bit in the USB Clock Register (PMC_USB). The user then must program the corresponding PLL
to generate an appropriate frequency depending on the USBDIV bit in PMC_USB.
When PMC_SR.LOCKA and PMC_SR.LOCKU are set to ‘1’, the PLLA and UPLL are stable. Then,
USB_48M can be enabled by setting the USBCLK bit in the System Clock Enable register (PMC_SCER).
To save power on this peripheral when not used, the user can set the USBCLK bit in the System
Clock Disable register (PMC_SCDR). The USBCLK bit in the System Clock Status register (PMC_SCSR)
gives the status of this clock. The USB port requires both the USB clock signal and the peripheral
clock. The USB peripheral clock is controlled by means of the Host Clock Controller.
31.8. Core and Bus Independent Clocks for Peripherals
The following table lists the peripherals that require a PCKx clock to operate while the core, bus
and peripheral clock frequencies are modified, thus providing communications at a bit rate which
is independent for the core/bus/peripheral clock. This mode of operation is possible by using the
internally generated independent clock sources.
Internal clocks can be independently selected between SLCK, MAINCK, any available PLL clock,
and MCK by configuring PMC_PCKx.CSS. The independent clock sources can be also divided by
configuring PMC_PCKx.PRES.
Each internal clock signal (PCKx) can be enabled and disabled by writi
[...trimmed for sample render...]

----- datasheet p255 (score=1.21) -----
[[page 255]]
 SAM E70/S70/V70/V71
Power Management Controller (PMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 255
31.9. Peripheral and Generic Clock Controller
The PMC controls the clocks of the embedded peripherals by means of the Peripheral Control
register (PMC_PCR). With this register, the user can enable and disable different clocks used by the
peripherals:
• Peripheral clocks (periph_clk[PID]) – Routed to every peripheral and derived from the Host clock
(MCK).
• Generic clocks (GCLK[PID]) – Routed to I2SC0 and I2SC1. These clocks are independent of the core
and bus clocks (HCLK, MCK, and periph_clk[PID]). They are generated by selection and division of
the following sources: SLCK, MAINCK, UPLLCKDIV, PLLACK, and MCK. Refer to the description of
each peripheral for the limitation to be applied to GCLK[PID] compared to periph_clk[PID].
To configure a peripheral’s clocks, PMC_PCR.CMD must be written to ‘1’ and PMC_PCR.PID must
be written with the index of the corresponding peripheral. All other configuration fields must be
correctly set.
To read the current clock configuration of a peripheral, PMC_PCR.CMD must be written to ‘0’ and
PMC_PCR.PID must be written with the index of the corresponding peripheral regardless of the
values of other fields. This write does not modify the configuration of the peripheral. The PMC_PCR
can then be read to know the configuration status of the corresponding PID.
The user can also enable and disable these clocks by configuring the Peripheral Clock Enable
(PMC_PCERx) and Peripheral Clock Disable (PMC_PCDRx) registers. The status of the peripheral clock
activity can be read in the Peripheral Clock Status registers (PMC_PCSRx).
When a peripheral or a generic clock is disabled, it is immediately stopped. These clocks are disabled
after a reset.
To stop a peripheral clock, it is recommended that the system software wait until the peripheral has
executed its last programmed operation before disabling the clock. This is to avoid data corruption
or erroneous behavior of the system.
The bit number in PMC_PCERx, PMC_PCDRx, and PMC_PCSRx is the Peripheral Identifier defined
at the product lev
[...trimmed for sample render...]

----- datasheet p323 (score=1.45) -----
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

----- datasheet p324 (score=145.44) -----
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
dedicated to the PIO Controllers.
[...trimmed for sample render...]

----- datasheet p325 (score=1.45) -----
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
Enabling the pull-down resistor while the pull-up resistor i
[...trimmed for sample render...]

----- datasheet p326 (score=124.00) -----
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
• The corresponding bit at level zero in the PIO_ABCDSR0
[...trimmed for sample render...]

----- datasheet p327 (score=1.24) -----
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
feature permits several drivers t
[...trimmed for sample render...]

----- datasheet p402 (score=1.24) -----
[[page 402]]
 SAM E70/S70/V70/V71
External Bus Interface
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 402
Table 33-3. EBI Pins and External Static Device Connections (continued)
Signals:
EBI_
Pins of the Interfaced Device
8-bit
Static Device
2 x 8-bit
Static Devices
16-bit
Static Device
Controller SMC
NWR1/NBS1 – WE (see Note) NUB
Note: NWR1 enables upper byte writes. NWR0 enables lower byte writes.
Table 33-4. EBI Pins and External Device Connections
Signals:
EBI_
Power supply Pins of the Interfaced Device
NAND Flash
Controller NFC
D0–D15 VDDIO D0–D15
A0/NBS0 VDDIO –
A1 VDDIO –
A2–A10 VDDIO –
A11 VDDIO –
A12 VDDIO –
A13–A14 VDDIO –
A15 VDDIO –
A16 VDDIO –
A17 VDDIO –
A18 VDDIO –
A19 VDDIO –
A20 VDDIO –
A21/NANDALE VDDIO ALE
A22/NANDCLE VDDIO CLE
A23 VDDIO –
NCS0 VDDIO –
NCS1 VDDIO –
NCS2 VDDIO –
NCS3/NANDCS VDDIO CE
NANDOE VDDIO OE
NANDWE VDDIO WE
NRD VDDIO –
NWR0/NWE VDDIO –
NWR1/NBS1 VDDIO –
Pxx VDDIO CE
Pxx VDDIO RDY
33.5.2. Product Dependencies
33.5.2.1. I/O Lines
The pins used for interfacing the External Bus Interface may be multiplexed with the PIO lines. The
programmer must first program the PIO controller to assign the External Bus Interface pins to their
peripheral function. If I/O lines of the External Bus Interface are not used by the application, they
can be used for other purposes by the PIO Controller.

----- datasheet p403 (score=124.38) -----
[[page 403]]
 SAM E70/S70/V70/V71
External Bus Interface
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 403
33.5.3. Functional Description
The EBI transfers data between the internal AHB Bus (handled by the Bus Matrix) and the external
memories or peripheral devices. It controls the waveforms and the parameters of the external
address, data and control buses and is composed of the following elements:
• Static Memory Controller (SMC)
• A chip select assignment feature that assigns an AHB address space to the external devices
• A multiplex controller circuit that shares the pins between the different Memory Controllers
• Programmable NAND Flash support logic
33.5.3.1. Bus Multiplexing
The EBI offers a complete set of control signals that share the 16-bit data lines, the address lines of
up to 24 bits and the control signals through a multiplex logic operating in function of the memory
area requests.
Multiplexing is specifically organized in order to guarantee the maintenance of the address and
output control lines at a stable state while no external access is being performed. Multiplexing is
also designed to respect the data float times defined in the Memory Controllers.
33.5.3.2. Static Memory Controller
For information on the Static Memory Controller, refer to Static Memory Controller (SMC)
33.5.3.3. NAND Flash Support
External Bus Interfaces integrate circuitry that interfaces to NAND Flash devices.
To ensure that the processor preserves transaction order and thus the correct NAND Flash
behavior, the NAND Flash address space is to be declared in the Memory Protection Unit (MPU)
as “Device” or “Strongly-ordered” memory. Refer to the ARM Cortex-M7 Technical Reference Manual
(ARM DDI 0489) available on www.arm.com.
External Bus Interface
The NAND Flash Chip Select (NANDCS) is driven by the Static Memory Controller on the NCS0, NCS1,
NCS2 or NCS3 address space depending on value of SMC_SMCSx bits. For example, programming
the SMC_NFC3 field in the CCFG_SMCNFCS Register in the Chip Configuration User Interface to the
appropriate value enables the NAND Flash logic. For details on this register, refer to Bus Matrix
(MATRIX). A
[...trimmed for sample render...]

----- datasheet p404 (score=1.24) -----
[[page 404]]
 SAM E70/S70/V70/V71
Static Memory Controller (SMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 404
34. Static Memory Controller (SMC)
34.1. Description
The External Bus Interface (EBI) is designed to ensure the successful data transfer between several
external devices and the ARM-based microcontroller. The Static Memory Controller (SMC) is part of
the EBI.
The SMC handles several types of external memory and peripheral devices, such as SRAM, PSRAM,
PROM, EPROM, EEPROM, LCD Module, NOR Flash and NAND Flash.
The SMC generates the signals that control the access to the external memory devices or peripheral
devices. It has 4 chip selects, a 24-bit address bus, and a configurable 8 or 16-bit data bus. Separate
read and write control signals allow for direct memory and peripheral interfacing. Read and write
signal waveforms are fully adjustable.
The SMC can manage wait requests from external devices to extend the current access. The
SMC is provided with an automatic Slow clock mode. In Slow clock mode, it switches from user-
programmed waveforms to slow-rate specific waveforms on read and write signals. The SMC
supports asynchronous burst read in Page mode access for page sizes up to 32 bytes.
The external data bus can be scrambled/unscrambled by means of user keys.
34.2. Embedded Characteristics
• Four Chip Selects Available
• 16-Mbyte Address Space per Chip Select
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
NWR0/NWE Write 0/Write Enable Signal Output L
[...trimmed for sample render...]

----- datasheet p407 (score=1.24) -----
[[page 407]]
 SAM E70/S70/V70/V71
Static Memory Controller (SMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 407
34.7.2. Byte Write or Byte Select Access
Each chip select with a 16-bit data bus can operate with one of two different types of write access:
byte write or byte select. This is controlled by the BAT field of the SMC_MODE register for the
corresponding chip select.
34.7.2.1. Byte Write Access
Byte write access is used to connect 2 × 8-bit devices as a 16-bit memory, and supports one write
signal per byte of the data bus and a single read signal.
Note that the SMC does not allow boot in Byte write access mode.
For 16-bit devices, the SMC provides NWR0 and NWR1 write signals for respectively Byte0 (lower
byte) and Byte1 (upper byte) of a 16-bit bus. One single read signal (NRD) is provided.
34.7.2.2. Byte Select Access
Byte select access is used to connect one 16-bit device. In this mode, read/write operations can be
enabled/disabled at byte level. One byte-select line per byte of the data bus is provided. One NRD
and one NWE signal control read and write.
For 16-bit devices, the SMC provides NBS0 and NBS1 selection signals for respectively Byte0 (lower
byte) and Byte1 (upper byte) of a 16-bit bus.
Figure 34-4. Connection of 2 × 8-bit Devices on a 16-bit Bus: Byte Write Option
SMC A1
NWR0
NRD
NCS[3]
Write Enable
Read Enable
Memory Enable
NWR1
Write Enable
Read Enable
Memory Enable
D[7:0] D[7:0]
D[15:8]
D[15:8]
A[24:2]
A[23:1]
A[23:1]
A[0]
A[0]
34.7.2.3. Signal Multiplexing
Depending on the byte access type (BAT), only the byte write signals or the byte select signals are
used. To save I/Os at the external bus interface, control signals at the SMC interface are multiplexed.
The following table shows signal multiplexing depending on the data bus width and the byte access
type.
For 16-bit devices, bit A0 of address is unused. When the Byte Select option is selected, NWR1 is
unused. When the Byte Write option is selected, NBS0 is unused.

----- datasheet p408 (score=124.04) -----
[[page 408]]
 SAM E70/S70/V70/V71
Static Memory Controller (SMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 408
Table 34-3. SMC Multiplexed Signal Translation
Device Type Signal Name
16-bit Bus 8-bit Bus
1 x 16-bit 2 x 8-bit 1 x 8-bit
Byte Access Type (BAT) Byte Select Byte Write –
NBS0_A0 NBS0 – A0
NWE_NWR0 NWE NWR0 NWE
NBS1_NWR1 NBS1 NWR1 –
A1 A1 A1 A1
34.7.3. NAND Flash Support
The SMC integrates circuitry that interfaces to NAND Flash devices.
The NAND Flash logic is driven by the SMC. Configuration is done via the SMC_NFCSx field in the
CCFG_SMCNFCS register in the Bus Matrix. For details on this register, refer to the section “Bus
Matrix (MATRIX)” of this datasheet. The external NAND Flash device is accessed via the address
space reserved for the chip select programmed.
The user can connect up to four NAND Flash devices with separate chip selects.
The NAND Flash logic drives the read and write command signals of the SMC on the NANDOE and
NANDWE signals when the NCSx programmed is active. NANDOE and NANDWE are disabled as soon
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
to PIO lines. The CE signal
[...trimmed for sample render...]

----- datasheet p409 (score=1.24) -----
[[page 409]]
 SAM E70/S70/V70/V71
Static Memory Controller (SMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 409
• This restriction has been removed for “CE don’t care” NAND Flash devices. The NCSx signal can be
directly connected to the CE pin of the NAND Flash device.
The following figure illustrates both topologies: Standard and “CE don’t care” NAND Flash.
Figure 34-6. Standard and “CE don’t care” NAND Flash Application Examples
D[7:0]
ALE
NANDWE
NOE
NWE
A[22:21]
CLE
AD[7:0]
PIO R/B
SMC
CE
NAND Flash
PIO
NCSx Not Connected
NANDOE
D[7:0]
ALE
NANDWE
NOE
NWE
A[22:21]
CLE
AD[7:0]
PIO R/B
SMC
CE
“CE don’t care ”
NAND Flash
NCSx
NANDOE
Related Links
Bus Matrix (MATRIX)
34.8. Application Example
34.8.1. Implementation Examples
Hardware configurations are given for illustration only. The user should refer to the manufacturer
web site to check for memory device availability.
For hardware implementation examples, refer to the evaluation kit schematics for this
microcontroller, which show examples of a connection to an LCD module and NAND Flash.

----- datasheet p929 (score=1.13) -----
[[page 929]]
 SAM E70/S70/V70/V71
High-Speed Multimedia Card Interface (HSMCI)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 929
39.3. Block Diagram
Figure 39-1. Block Diagram (4-bit configuration)
HSMCI Interface
Interrupt Control
PIO
DMAC
APB Bridge
PMC MCK
HSMCI Interrupt
MCCK(1)
MCCDA(1)
MCDA0(1)
MCDA1(1)
MCDA2(1)
MCDA3(1)
APB
Note: 
1. When several HSMCI (x HSMCI) are embedded in a product, MCCK refers to HSMCIx_CK, MCCDA
to HSMCIx_CDA, MCDAy to HSMCIx_DAy.
39.4. Application Block Diagram
Figure 39-2. Application Block Diagram
2 3 4 5 6 1 7
MMC
2 3 4 5 6 1 78
SDCard
9
Physical Layer 
HSMCI Interface
Application Layer 
ex: File System, Audio, Security, etc.
9 1011 1213 8

----- datasheet p930 (score=113.03) -----
[[page 930]]
 SAM E70/S70/V70/V71
High-Speed Multimedia Card Interface (HSMCI)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 930
39.5. Pin Name List
Table 39-1. I/O Lines Description for 4-bit Configuration
Pin Name(1) Pin Description Type(2) Comments
MCCDA Command/response I/O/PP/OD CMD of an MMC or SDCard/SDIO
MCCK Clock O CLK of an MMC or SD Card/SDIO
MCDA0–MCDA3 Data 0..3 of Slot A I/O/PP DAT[0..3] of an MMC
DAT[0..3] of an SD Card/SDIO
Note: 1. When several HSMCI (x HSMCI) are embedded in a product, MCCK refers to HSMCIx_CK,
MCCDA to HSMCIx_CDA, MCDAy to HSMCIx_DAy.
Note: 2. I: Input, O: Output, PP: Push/Pull, OD: Open Drain.
39.6. Product Dependencies
39.6.1. I/O Lines
The pins used for interfacing the High Speed MultiMedia Cards or SD Cards are multiplexed with PIO
lines. The programmer must first program the PIO controllers to assign the peripheral functions to
HSMCI pins.
39.6.2. Power Management
The HSMCI is clocked through the Power Management Controller (PMC), so the programmer must
first configure the PMC to enable the HSMCI clock.
39.6.3. Interrupt Sources
The HSMCI has an interrupt line connected to the interrupt controller.
Handling the HSMCI interrupt requires programming the interrupt controller before configuring the
HSMCI.
39.7. Bus Topology
Figure 39-3. High Speed MultiMedia Memory Card Bus Topology
2 3 4 5 6 1 7
MMC
9 1011 1213 8
The High Speed MultiMedia Card communication is based on a 13-pin serial bus interface. It has
three communication lines and four supply lines.
Table 39-2. Bus Topology
Pin Number Name Type(1) Description HSMCI Pin Name(2)
(Slot z)
1 DAT[3] I/O/PP Data MCDz3
2 CMD I/O/PP/OD Command/response MCCDz
3 VSS1 S Supply voltage ground VSS
4 VDD S Supply voltage VDD
5 CLK O Clock MCCK

----- datasheet p931 (score=1.13) -----
[[page 931]]
 SAM E70/S70/V70/V71
High-Speed Multimedia Card Interface (HSMCI)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 931
Table 39-2. Bus Topology (continued)
Pin Number Name Type(1) Description HSMCI Pin Name(2)
(Slot z)
6 VSS2 S Supply voltage ground VSS
7 DAT[0] I/O/PP Data 0 MCDz0
8 DAT[1] I/O/PP Data 1 MCDz1
9 DAT[2] I/O/PP Data 2 MCDz2
Notes: 
1. I: Input, O: Output, PP: Push/Pull, OD: Open Drain, S: Supply
2. When several HSMCI (x HSMCI) are embedded in a product, MCCK refers to HSMCIx_CK, MCCDA
to HSMCIx_CDA, MCDAy to HSMCIx_DAy.
Figure 39-4. MMC Bus Connections (One Slot)
MCCDA
MCDA0
MCCK
HSMCI
2 3 4 5 6 1 7
MMC1
9 1011 1213 8
2 3 4 5 6 1 7
MMC2
9 1011 1213 8
2 3 4 5 6 1 7
MMC3
9 1011 1213 8
Note: When several HSMCI (x HSMCI) are embedded in a product, MCCK refers to HSMCIx_CK,
MCCDA to HSMCIx_CDA MCDAy to HSMCIx_DAy.
Figure 39-5. SD Memory Card Bus Topology
2 3 4 5 6 1 78
SD CARD
9
The SD Memory Card bus includes the signals listed in the table below.
Table 39-3. SD Memory Card Bus Signals
Pin Number Name Type(1) Description HSMCI Pin Name(2)
(Slot z)
1 CD/DAT[3] I/O/PP Card detect/ Data line Bit 3 MCDz3
2 CMD PP Command/response MCCDz
3 VSS1 S Supply voltage ground VSS
4 VDD S Supply voltage VDD
5 CLK O Clock MCCK
6 VSS2 S Supply voltage ground VSS
7 DAT[0] I/O/PP Data line Bit 0 MCDz0
8 DAT[1] I/O/PP Data line Bit 1 or Interrupt MCDz1

----- datasheet p1052 (score=1.50) -----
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
Input Filtering Supported
Slope Control Not Supported
Clock Stretching Supported
Multi Host Capability Supported
Note: 
1. 10-bit support in Host mode only.
2. START + b000000001 + Ack + Sr.
42.2. Embedded Characteristics
• 3 TWIHSs
• Compatible with Two-wire Interface Serial Memory and I²C Compatible Devices (1)
• One, Two or Three Bytes for Client Address
• Sequential Read/Write Operations
• Host and Multihost Operation (Standard and Fast Modes Only)
• Client Mode Operation (Standard, Fast and High-Speed Modes)
• Bit Rate: Up to 400 Kbit/s in Fast Mode and 3.4 Mbit/s in High-Speed Mode (Client Mode Only)
• General Call Supported in Client Mode
• SleepWalking (Asynchronous and Partial Wakeup)
• SMBus Support
• Connection to DMA Controller (DMA) Channel Capabilities Optimizes Data Transfers
• Register Write Protection

----- datasheet p1053 (score=150.14) -----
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

----- datasheet p1054 (score=135.43) -----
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

----- datasheet p1055 (score=1.35) -----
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
is then shifted in the internal shifter and tr
[...trimmed for sample render...]

----- datasheet p1085 (score=1.15) -----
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
When the
[...trimmed for sample render...]

----- datasheet p1086 (score=114.62) -----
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
When the syst
[...trimmed for sample render...]

----- datasheet p1087 (score=1.15) -----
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

----- datasheet p1192 (score=1.17) -----
[[page 1192]]
 SAM E70/S70/V70/V71
Universal Synchronous Asynchronous Receiver Transceiver (USART)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1192
45.3. Block Diagram
Figure 45-1. USART Block Diagram
(Peripheral)
DMA Controller
Channel
Channel
Interrupt
Controller
Receiver
USART Interrupt 
RXD
TXD
SCK
USART PIO
Controller
CTS
RTS
DTR
DSR
DCD
RI
Transmitter
Modem 
Signals 
Control
Baud Rate 
Generator
PMC
Peripheral clock
APB
Peripheral clock/DIV
Bus clock
Bridge
User
Interface
PCK
45.4. I/O Lines Description
Table 45-1. I/O Line Description
Name Description Type Active Level
SCK Serial Clock I/O —
TXD Transmit Serial Data or
Host Out Client In (MOSI) in SPI Host mode
or Host In Client Out (MISO) in SPI Client mode
I/O —
RXD Receive Serial Data or
Host In Client Out (MISO) in SPI Host mode
or Host Out Client In (MOSI) in SPI Client mode
Input —
RI Ring Indicator Input Low
DSR Data Set Ready Input Low
DCD Data Carrier Detect Input Low
DTR Data Terminal Ready Output Low
LONCOL LON Collision Detection Input Low
CTS Clear to Send or
Client Select (NSS) in SPI Client mode
Input Low
RTS Request to Send or
Client Select (NSS) in SPI Host mode
Output Low
45.5. Product Dependencies
45.5.1. I/O Lines
The pins used for interfacing the USART may be multiplexed with the PIO lines. The programmer
must first program the PIO controller to assign the desired USART pins to their peripheral function.

----- datasheet p1193 (score=117.38) -----
[[page 1193]]
 SAM E70/S70/V70/V71
Universal Synchronous Asynchronous Receiver Transceiver (USART)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1193
If I/O lines of the USART are not used by the application, they can be used for other purposes by the
PIO Controller.
All the pins of the modems may or may not be implemented on the USART. On USARTs not
equipped with the corresponding pin, the associated control bits and statuses have no effect on
the behavior of the USART.
45.5.2. Power Management
The USART is not continuously clocked. The programmer must first enable the USART clock in the
Power Management Controller (PMC) before using the USART. However, if the application does not
require USART operations, the USART clock can be stopped when not needed and be restarted later.
In this case, the USART will resume its operations where it left off.
45.5.3. Interrupt Sources
The USART interrupt line is connected on one of the internal sources of the Interrupt Controller.
Using the USART interrupt requires the Interrupt Controller to be programmed first.
45.6. Functional Description
45.6.1. Baud Rate Generator
The baud rate generator provides the bit period clock, also named the baud rate clock, to both the
receiver and the transmitter.
The baud rate generator clock source is selected by configuring the USCLKS field in the USART Mode
register (US_MR) to one of the following:
• The peripheral clock
• A division of the peripheral clock, where the divider is product-dependent, but generally set to 8
• A processor/peripheral independent clock source fully programmable provided by PMC (PCK)
• The external clock, available on the SCK pin
The baud rate generator is based upon a 16-bit divider, which is configured using the CD field of the
Baud Rate Generator register (US_BRGR). If CD is configured to ‘0’, the baud rate generator does not
generate any clocks. If CD is configured to ‘1’, the divider is bypassed and becomes inactive.
If the external SCK clock is selected, the duration of the low and high levels of the signal provided
on the SCK pin must be longer than a peripheral clock period. The frequency of the signal provided
on
[...trimmed for sample render...]

----- datasheet p1194 (score=1.17) -----
[[page 1194]]
 SAM E70/S70/V70/V71
Universal Synchronous Asynchronous Receiver Transceiver (USART)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1194
Figure 45-2. Baud Rate Generator
Peripheral clock/DIV
16-bit Counter
0
Baud Rate
Clock
CD
CD
Sampling
Divider
0
1
>1
Sampling 
Clock
PMC.PCKx
Peripheral clock
USCLKS
OVER
SYNC
SYNC
USCLKS = 3
1
0
2
3
0
1
0
1
FIDI
SCK
(CLKO = 1)
SCK
(CLKO = 0) Selected Clock
Selected
Clock
45.6.1.1. Baud Rate in Asynchronous Mode
If the USART is programmed to operate in Asynchronous mode, the selected clock is first divided
by the value of US_BRGR.CD. The resulting clock is provided to the receiver as a sampling clock and
then divided by 16 or 8, depending on the value of US_MR.OVER.
If OVER is set to ‘1’, the receiver sampling is eight times higher than the baud rate clock. If OVER is
set to ‘0’, the sampling is performed at 16 times the baud rate clock.
The baud rate is calculated as per the following formula:
Baud Rate = Selected Clock
8 2 − OVER CD
This gives a maximum baud rate of peripheral clock divided by 8, assuming that the peripheral clock
is the highest possible clock and that the OVER is written to ‘1’.
45.6.1.1.1. Baud Rate Calculation Example
The following table shows calculations of CD to obtain a baud rate at 38,400 bit/s for different
source clock frequencies. This table also shows the actual resulting baud rate and the error.
Table 45-2. Baud Rate Example (OVER = 0)
Source Clock
(MHz)
Expected Baud Rate
(bit/s)
Calculation Result CD Actual Baud Rate
(bit/s)
Error
3,686,400 38,400 6.00 6 38,400.00 0.00%
4,915,200 38,400 8.00 8 38,400.00 0.00%
5,000,000 38,400 8.14 8 39,062.50 1.70%
7,372,800 38,400 12.00 12 38,400.00 0.00%
8,000,000 38,400 13.02 13 38,461.54 0.16%
12,000,000 38,400 19.53 20 37,500.00 2.40%
12,288,000 38,400 20.00 20 38,400.00 0.00%
14,318,180 38,400 23.30 23 38,908.10 1.31%
14,745,600 38,400 24.00 24 38,400.00 0.00%
18,432,000 38,400 30.00 30 38,400.00 0.00%
24,000,000 38,400 39.06 39 38,461.54 0.16%
24,576,000 38,400 40.00 40 38,400.00 0.00%
25,000,000 38,400 40.69 40 38,109.76 0.76%
32,000,000 38,400 52.08 52 38,461.54 0.16%
32,768,000 38,400 53.33 53 38
[...trimmed for sample render...]

----- datasheet p1321 (score=1.13) -----
[[page 1321]]
 SAM E70/S70/V70/V71
Universal Asynchronous Receiver Transmitter (UART)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1321
46. Universal Asynchronous Receiver Transmitter (UART)
46.1. Description
The Universal Asynchronous Receiver Transmitter (UART) features a two-pin UART that can be
used for communication and trace purposes and offers an ideal medium for in-situ programming
solutions.
Moreover, the association with a DMA controller permits packet handling for these tasks with
processor time reduced to a minimum.
46.2. Embedded Characteristics
• Two-pin UART
– Independent Receiver and Transmitter with a Common Programmable Baud Rate Generator
– Baud Rate can be Driven by Processor-Independent Source Clock
– Even, Odd, Mark or Space Parity Generation
– Parity, Framing and Overrun Error Detection
– Automatic Echo, Local Loopback and Remote Loopback Channel Modes
– Digital Filter on Receive Line
– Interrupt Generation
– Support for Two DMA Channels with Connection to Receiver and Transmitter
– Supports Asynchronous Partial Wake-up on Receive Line Activity (SleepWalking)
– Comparison Function on Received Character
– Register Write Protection
46.3. Block Diagram
Figure 46-1. UART Block Diagram
DMA Controller
Baud Rate
Generator
Transmit
Receive
Interrupt
Control
Parallel
Input/
Output
UTXD
URXD
uart_irq
APB
bus clock Bridge
peripheral clockPMC
UART
PCKx
Table 46-1. UART Pin Description
Pin Name Description Type
URXD UART Receive Data Input
UTXD UART Trasnmit Data Output

----- datasheet p1322 (score=112.88) -----
[[page 1322]]
 SAM E70/S70/V70/V71
Universal Asynchronous Receiver Transmitter (UART)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1322
46.4. Product Dependencies
46.4.1. I/O Lines
The UART pins are multiplexed with PIO lines. The user must first configure the corresponding PIO
Controller to enable I/O line operations of the UART.
46.4.2. Power Management
The UART clock can be controlled through the Power Management Controller (PMC). In this case, the
user must first configure the PMC to enable the UART clock. Usually, the peripheral identifier used
for this purpose is 1.
In SleepWalking mode (asynchronous partial wake-up), the PMC must be configured to enable
SleepWalking for the UART in the Sleepwalking Enable Register (PMC_SLPWK_ER). Depending on
the instructions (requests) provided by the UART to the PMC, the system clock may or may not be
automatically provided to the UART.
46.4.3. Interrupt Sources
The UART interrupt line is connected to one of the interrupt sources of the Interrupt Controller.
Interrupt handling requires programming of the Interrupt Controller before configuring the UART.
46.5. Functional Description
The UART operates in Asynchronous mode only and supports only 8-bit character handling (with
parity). It has no clock pin.
The UART is made up of a receiver and a transmitter that operate independently, and a common
baud rate generator. Receiver timeout and transmitter time guard are not implemented. However,
all the implemented features are compatible with those of a standard USART.
46.5.1. Baud Rate Generator
The baud rate generator provides the bit period clock named baud rate clock to both the receiver
and the transmitter.
The baud rate clock is the peripheral clock divided by 16 times the clock divisor (CD) value written
in the Baud Rate Generator register (UART_BRGR). If UART_BRGR is set to 0, the baud rate clock
is disabled and the UART remains inactive. The maximum allowable baud rate is peripheral clock
orPMC PCK (PCK) divided by 16. The minimum allowable baud rate is peripheral clock or PCK divided
by (16 x 65536).The clock source driving the baud rate generator (peripheral clock or PCK) c
[...trimmed for sample render...]

----- datasheet p1323 (score=1.13) -----
[[page 1323]]
 SAM E70/S70/V70/V71
Universal Asynchronous Receiver Transmitter (UART)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1323
Figure 46-2. Baud Rate Generator
peripheral clock
16-bit Counter
0
Baud Rate 
Clock
CD
CD
OUT
Divide 
by 16
0
1
>1
Receiver
Sampling Cloc k
PCKx
BRSRCCK
1
0
46.5.2. Receiver
46.5.2.1. Receiver Reset, Enable and Disable
After device reset, the UART receiver is disabled and must be enabled before being used. The
receiver can be enabled by writing the Control Register (UART_CR) with the bit RXEN at 1. At this
command, the receiver starts looking for a start bit.
The programmer can disable the receiver by writing UART_CR with the bit RXDIS at 1. If the receiver
is waiting for a start bit, it is immediately stopped. However, if the receiver has already detected a
start bit and is receiving the data, it waits for the stop bit before actually stopping its operation.
The receiver can be put in reset state by writing UART_CR with the bit RSTRX at 1. In this case,
the receiver immediately stops its current operations and is disabled, whatever its current state. If
RSTRX is applied when data is being processed, this data is lost.
46.5.2.2. Start Detection and Data Sampling
The UART only supports asynchronous operations, and this affects only its receiver. The UART
receiver detects the start of a received character by sampling the URXD signal until it detects a valid
start bit. A low level (space) on URXD is interpreted as a valid start bit if it is detected for more than
seven cycles of the sampling clock, which is 16 times the baud rate. Hence, a space that is longer
than 7/16 of the bit period is detected as a valid start bit. A space which is 7/16 of a bit period or
shorter is ignored and the receiver continues to wait for a valid start bit.
When a valid start bit has been detected, the receiver samples the URXD at the theoretical midpoint
of each bit. It is assumed that each bit lasts 16 cycles of the sampling clock (1-bit period) so the bit
sampling point is eight cycles (0.5-bit period) after the start of the bit. The first sampling point is
therefore 24 cycles (1.5-bit periods) after detec
[...trimmed for sample render...]

----- datasheet p1348 (score=1.16) -----
[[page 1348]]
 SAM E70/S70/V70/V71
Media Local Bus (MLB)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1348
Figure 47-1. 3-Pin MLB Block Diagram
AHB
APB
CPR
MIFINTIF
RF
HBI
MLB 
PHY
Data Buffer
RAM
Channel Table
RAM
Data Buffer
Bus Interface
Channel Table
Bus Interface
HBI
I/O Interface
Analog
Interface
Tri-State
Pads
APB
Interface
AHB
Interface
MediaLB 
Analog
Configuration
Interface
MediaLB 3-pin
Interface
47.4. Signal Description
47.4.1. Definition of Terms
The following terms will be used when referring to specific implementations of MediaLB.
Table 47-1. MediaLB Definition of Terms
Names Description
Media Local Bus:
MLBC General reference to the Clock line of a Media Local Bus:
on a 3-pin MediaLB interface, connects to the MLBCLK pin
MLBS General reference to the Signal line of a Media Local Bus:
on a 3-pin MediaLB interface, connects to the MLBSIG pin
MLBD General reference to the Data line of a Media Local Bus:
on a 3-pin MediaLB interface, connects to the MLBDAT pin
3-pin MediaLB Interface:
MLBCLK MediaLB Controller (output) pin connected to MLBC.
MediaLB Device (input) pin connected to MLBC.
MLBSIG MediaLB Device (I/O) pin connected to MLBS.
MLBDAT MediaLB Device (I/O) pin connected to MLBD.
47.4.2. External Signals
The following table describes the external signals of the MLB.

----- datasheet p1349 (score=116.44) -----
[[page 1349]]
 SAM E70/S70/V70/V71
Media Local Bus (MLB)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1349
Table 47-2. MLB External Signals
Signal Description Direction
MLBCLK 3-wire clock signal. I
MLBDATA 3-wire data signal. I/O
MLBSIG 3-wire signal. I/O
47.5. Product Dependencies
47.5.1. I/O Lines
The pins used for interfacing the compliant external devices can be multiplexed with PIO lines.
The programmer must first program the PIO controllers to assign the MLB pins to their peripheral
functions.
47.5.2. Power Management
The MLB can be clocked through the Power Management Controller (PMC), thus the programmer
must first configure the PMC to enable the MLB clock.
47.5.3. Interrupt Sources
The MLB interface has two interrupt lines connected to the interrupt controller. Handling the MLB
interrupts requires programming the interrupt controller before configuring the MLB.
47.5.4. 3-pin MediaLB Interface
47.5.4.1. Pin Description
The MediaLB system clock is generated by a single MediaLB Controller. The MediaLB Controller
outputs the clock on the MLBCLK pin, which is connected to the clock input of all other MediaLB
Devices in the system. All MediaLB Devices (including the MediaLB Controller), share the signals
connected to the MLBSIG and MLBDAT pins.
Once per physical channel (quadlet) on the MLBSIG line, the Controller outputs the ChannelAddress,
the transmitting Device outputs Command, and the receiving Device outputs RxStatus. Therefore,
each Device must set MLBSIG high impedance when not driving in order to allow the other Devices
to drive it. Once per physical channel, the transmitting Device must also drive data onto the MLBDAT
line, and set the line to high impedance for physical channels not allocated to that particular Device.
As illustrated in the following figure, pull-down resistors are required on each signal to keep them in
a known state when neither the Controller nor a Device is driving. Resistors are also recommended
near the Controller and Device transmit lines for series termination and rise/fall time control. The
clock line (MLBCLK) may optionally have AC-parallel termination near the farthest Device
[...trimmed for sample render...]

----- datasheet p1350 (score=1.16) -----
[[page 1350]]
 SAM E70/S70/V70/V71
Media Local Bus (MLB)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1350
Figure 47-2. 3-pin MediaLB Connection Diagram
MOST Network
MediaLB 
Controller
MLBDAT 
RX
TX
MLBSIG
MLBCLK
100 Ω 
MediaLB 
Device 1
MLBDAT 
MLBSIG 
MLBCLK
MediaLB 
Device 2
MLBDAT 
MLBSIG
MLBCLK
The resistor and capacitor values 
shown are recommendations only. 
Values chosen in actual systems 
are based on the MediaLB clock 
speed, impedance of the PCB 
traces, and the load capacitance 
on the line. 
(Optional)
27 pF 
(Optional)
MediaLB 
Device 3
MLBDAT 
MLBSIG 
MLBCLK
100 Ω 
100 Ω 
100 Ω 
100 Ω 
100 Ω 
100 Ω 
100 Ω 
100 Ω 
100 Ω 
47 kΩ 
47 kΩ 
47 kΩ 
47.6. Functional Description
47.6.1. Link Layer
The MediaLB link layer uses the concept of ChannelAddress, Command, RxStatus, and Data to
transport all MOST Network data types and manage MediaLB.
These terms are defined as follows:
• ChannelAddress:
A 16-bit token, which is sent on the MLBS line by the MediaLB Controller at the end of a physical
channel. A unique ChannelAddress defines a logical channel and grants a particular physical channel
to a transmitting (Tx) and a receiving (Rx) MediaLB Device.
• Command:
A byte-wide value sent by the transmitting (Tx) MediaLB Device on the MLBS line at the start of
a physical channel. This command byte indicates the data type and additional control information
to the Rx MediaLB Device. The Tx Device also outputs data on the MLBD signal during the same
physical channel that Command is sent.
• RxStatus:
A byte-wide value sent by the receiving (Rx) MediaLB Device on the MLBS line, after Command is
sent. This status response provides a hardware handshaking mechanism and signals other control
information, such as transmission errors, back to the sender.
• Data:

----- datasheet p1426 (score=1.20) -----
[[page 1426]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1426
48. Controller Area Network (MCAN)
48.1. Description
The Controller Area Network (MCAN) performs communication according to ISO 11898-1:2015 and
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

----- datasheet p1427 (score=119.68) -----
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

----- datasheet p1428 (score=1.20) -----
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

----- errata p7 (score=1.15) -----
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

----- errata p8 (score=114.68) -----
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

----- errata p9 (score=1.15) -----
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

----- errata p29 (score=1.36) -----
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

----- errata p30 (score=136.33) -----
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

----- errata p31 (score=1.36) -----
[[page 31]]
20. Universal Synchronous Asynchronous Receiver Transmitter (USART)
20.1 Flow Control with DMA
The CTS and RTS signals are not connected to DMA. Therefore, when DMA is used, Flow Control is not supported.
Workaround
None.
Affected Silicon Revisions
A B
X X
20.2 Bad Frame Detection
If a bad frame is received (i.e., incorrect baud rate) with the last data bit being sampled at 1, frame error detection
does not occur.
Workaround
There is no general workaround. When performing baud rate detection with receive part, the transmit frame must be
sent with a parity bit set to '0'.
Affected Silicon Revisions
A B
X X
 SAM E70/S70/V70/V71 Family
Universal Synchronous Asynchronous Receiver Transm...
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 31
