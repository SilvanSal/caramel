# Retrieved documentation excerpts (chunk-and-query baseline)

(Top-scoring excerpts from the device documentation for this task. Retrieval is
lexical; excerpts may be incomplete or out of context.)

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00266 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 173, bm25=72.09) -----
ts subsidiaries
DS60001527J - 173
24. Watchdog Timer (WDT)
24.1. Description
The Watchdog Timer (WDT) is used to prevent system lock-up if the software becomes trapped in a
deadlock. It features a 12-bit down counter that allows a watchdog period of up to 16 seconds (slow
clock around 32 kHz). It can generate a general reset or a processor reset only. In addition, it can be
stopped while the processor is in Debug mode or Sleep mode (Idle mode).
24.2. Embedded Characteristics
• 12-bit Key-protected Programmable Counter
• Watchdog Clock is Independent from Processor Clock
• Provides Reset or Interrupt Signals to the System
• Counter May Be Stopped while the Processor is in Debug State or in Idle Mode
24.3. Block Diagram
Figure 24-1. Watchdog Timer Block Diagram
= 0
10
set
resetread WDT_SR
or
reset
wdt_fault
(to Reset Controller)
set
reset
WDFIEN
wdt_int
WDT_MR
SLCK1/128
12-bit Down
Counter
Current
Value
WDD
WDT_MR
<= WDD
WDV
WDRSTT
WDT_MR
WDT_CR
reload
WDUNF
WDERR
reload
write WDT_MR
WDT_MR
WDRSTEN
24.4. Functional Description
The Watchdog Timer is used to prevent system lock-up if the software becomes trapped in a
deadlock. It is supplied with VDDCORE. It restarts with initial values on processor reset.
The watchdog is built around a 12-bit down counter, which is loaded with the value defined in the
field WDV of the Mode Register (WDT_MR). The Watchdog Timer uses the slow clock divided by 128

[[page 174]]
 SAM E70/S70/V70/V71
Watchdog Timer (WDT)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 174
to establish the maximum watchdog

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00031 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 32, bm25=71.67) -----
ule disable (USBHS_CTRL.USBE = 0). To attach the device, enable the USB module
((USBHS_CTRL.USBE = 1) and then clear the detach bit (USBHS_DEVCTRL_DETACH = 0).
 SAM E70/S70/V70/V71 Family
USB High-Speed (USBHS)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 32

[[page 33]]
Affected Silicon Revisions
A B
X X
 SAM E70/S70/V70/V71 Family
USB High-Speed (USBHS)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 33

[[page 34]]
22. Digital-to-Analog Converter Controller (DACC)
22.1 Interpolation Mode
The Interpolation mode that allows Oversampling Ratio (OSR) of 2x, 4x, 8x, 16x, or 32x is not functional.
Workaround
None.
Affected Silicon Revisions
A B
X X
 SAM E70/S70/V70/V71 Family
Digital-to-Analog Converter Controller (DA...
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 34

[[page 35]]
23. Reset Controller (RSTC)
23.1 Watchdog Reset
With External Reset Length set to 0 (MR.ERSTL= 0) in the Reset Controller Mode register, a Watchdog Reset may
cause an Infinite Reset loop.
Workaround
To ensure a correct Watchdog Reset of the system, the ERSTL field in the Reset Controller Mode register must be
set to a non-zero value ( MR.ERSTL >= 1).
Affected Silicon Revisions
A B
X X
 SAM E70/S70/V70/V71 Family
Reset Controller (RSTC)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 35

[[page 36]]
24. Image Sensor Interface (ISI)
24.1 Greyscale Little Endian
Grayscale Little Endian feature (ISI_CFG1.GRAYLE) is not supported.
Workaround:
None.
Affected Silicon Revisions
A

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00273 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 180, bm25=71.63) -----
dog error occurred since the last read of WDT_SR.
Bit 0 – WDUNF Watchdog Underflow (cleared on read)
Value Description
0 No watchdog underflow occurred since the last read of WDT_SR.
1 At least one watchdog underflow occurred since the last read of WDT_SR.

[[page 181]]
 SAM E70/S70/V70/V71
Reinforced Safety Watchdog Timer (RSWDT)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 181
25. Reinforced Safety Watchdog Timer (RSWDT)
25.1. Description
The Reinforced Safety Watchdog Timer (RSWDT) works in parallel with the Watchdog Timer (WDT) to
reinforce safe watchdog operations.
The RSWDT can be used to reinforce the safety level provided by the WDT in order to prevent
system lock-up if the software becomes trapped in a deadlock. The RSWDT works in a fully operable
mode, independent of the WDT. The RSWDT clock source is automatically selected from either the
Slow RC oscillator clock, or from the Main RC oscillator divided clock to get an equivalent Slow RC
oscillator clock. If the WDT clock source (for example, the 32 kHz crystal oscillator) fails, the system
lock-up is no longer monitored by the WDT because the RSWDT performs the monitoring. Thus,
there is no lack of safety regardless of the external operating conditions. The RSWDT shares the
same features as the WDT (i.e., a 12-bit down counter that allows a watchdog period of up to 16
seconds with slow clock at 32.768 kHz). It can generate a general reset or a processor reset only. In
addition, it can be stopped while the processor is in Debug mode or Idle mode.
25.2. Embedded Character

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00267 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 173, bm25=70.63) -----
k divided by 128

[[page 174]]
 SAM E70/S70/V70/V71
Watchdog Timer (WDT)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 174
to establish the maximum watchdog period to be 16 seconds (with a typical slow clock of 32.768
kHz).
After a processor reset, the value of WDV is 0xFFF, corresponding to the maximum value of the
counter with the external reset generation enabled (field WDRSTEN at 1 after a backup reset). This
means that a default watchdog is running at reset, i.e., at power-up. The user can either disable the
WDT by setting bit WDT_MR.WDDIS or reprogram the WDT to meet the maximum watchdog period
the application requires.
When setting the WDDIS bit, and while it is set, the fields WDV and WDD must not be modified.
If the watchdog is restarted by writing into the Control Register (WDT_CR), WDT_MR must not be
programmed during a period of time of three slow clock periods following the WDT_CR write access.
In any case, programming a new value in WDT_MR automatically initiates a restart instruction.
WDT_MR can be written only once. Only a processor reset resets it. Writing WDT_MR reloads the
timer with the newly programmed mode parameters.
In normal operation, the user reloads the watchdog at regular intervals before the timer underflow
occurs, by setting bit WDT_CR.WDRSTT. The watchdog counter is then immediately reloaded
from WDT_MR and restarted, and the slow clock 128 divider is reset and restarted. WDT_CR is
write-protected. As a result, writing WDT_CR without the correct hard-coded key has no effect.
If an underflow does occu

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00275 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 182, bm25=68.64) -----
clock is selected if the Main RC oscillator is already enabled by the
application (CKGR_MOR.MOSCRCEN = 1) or if the WDT is driven by the Slow RC oscillator.
The RSWDT is built around a 12-bit down counter, which is loaded with a slow clock value other than
that of the slow clock in the WDT, defined in the WDV (Watchdog Counter Value) field of the Mode
Register (RSWDT_MR). The RSWDT uses the slow clock divided by 128 to establish the maximum
watchdog period to be 16 seconds (with a typical slow clock of 32.768 kHz).
After a processor reset, the value of the RSWDT_MR.WDV is 0xFFF, corresponding to the maximum
value of the counter with the external reset generation enabled (RSWDT_MR.WDRSTEN = 1 after a
backup reset). This means that a default watchdog is running at reset, that is, at power up.
If the watchdog is restarted by writing into the Control Register (RSWDT_CR), the RSWDT_MR
must not be programmed during a period of time of three slow clock periods following the
RSWDT_CR write access. Programming a new value in the RSWDT_MR, automatically initiates a
restart instruction.
The RSWDT_MR can be written only once. Only a processor reset resets it. Writing the RSWDT_MR
reloads the timer with the newly programmed mode parameters.

[[page 183]]
 SAM E70/S70/V70/V71
Reinforced Safety Watchdog Timer (RSWDT)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 183
In normal operation, the user reloads the watchdog at regular intervals before the timer underflow
occurs, by setting the RSWDT_CR.WDRSTT bit. The watchdog counter is then immediately

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00284 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 191, bm25=67.77) -----
lue 0x0.
The following figure illustrates how the general reset affects the reset signals.
Note: To ensure a correct Watchdog Timer (WDT) reset of the system, the ERSTL field in the Reset
Controller Mode Register must be set to a non-zero value ( RSTC_MR_ERSTL >= 1).
Figure 26-3. General Reset Timing Diagram
(no ext.drive assumed)
26.4.3.2. Backup Reset
A backup reset occurs when the chip exits from Backup mode. While exiting Backup mode, the
vddcore_nreset signal is asserted by the Supply Controller.
Field RSTC_SR.RSTTYP is updated to report a backup reset.

[[page 192]]
 SAM E70/S70/V70/V71
Reset Controller (RSTC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 192
26.4.3.3. Watchdog Reset
The watchdog reset is entered when a watchdog fault occurs. This reset lasts three SLCK cycles.
When in watchdog reset, the processor reset and the peripheral reset are asserted. The NRST line is
also asserted, depending on the value of RSTC_MR.ERSTL. However, the resulting low level on NRST
does not result in a user reset state.
The Watchdog Timer is reset by the proc_nreset signal. As the watchdog fault always causes a
processor reset if WDT_MR.WDRSTEN is written to ‘1’, the Watchdog Timer is always reset after a
watchdog reset, and the Watchdog is enabled by default and with a period set to a maximum.
When WDT_MR.WDRSTEN is written to ‘0’, the watchdog fault has no impact on the RSTC.
After a watchdog overflow occurs, the report on the RSTC_SR.RSTTYP may differ (either WDT_RST
or USER_RST) depending on the external components driving the NRST

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00033 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 38, bm25=65.35) -----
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

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00272 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 179, bm25=64.67) -----
page 179]]
 SAM E70/S70/V70/V71
Watchdog Timer (WDT)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 179
Value Description
0 Enables the Watchdog Timer.
1 Disables the Watchdog Timer.
Bit 13 – WDRSTEN Watchdog Reset Enable
Value Description
0 A watchdog fault (underflow or error) has no effect on the resets.
1 A watchdog fault (underflow or error) triggers a watchdog reset.
Bit 12 – WDFIEN Watchdog Fault Interrupt Enable
Value Description
0 A watchdog fault (underflow or error) has no effect on interrupt.
1 A watchdog fault (underflow or error) asserts interrupt.
Bits 11:0 – WDV[11:0] Watchdog Counter Value
Defines the value loaded in the 12-bit watchdog counter.

[[page 180]]
 SAM E70/S70/V70/V71
Watchdog Timer (WDT)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 180
24.5.3. Watchdog Timer Status Register
Name:  WDT_SR
Offset:  0x08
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
              WDERR WDUNF  
Access  R R  
Reset  0 0  
Bit 1 – WDERR Watchdog Error (cleared on read)
Value Description
0 No watchdog error occurred since the last read of WDT_SR.
1 At least one watchdog error occurred since the last read of WDT_SR.
Bit 0 – WDUNF Watchdog Underflow (cleared on read)
Value Description
0 No watchdog underflow occurred since the last read of WDT_SR.
1 At least one wa

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01252 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1059, bm25=64.24) -----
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

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00278 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 185, bm25=63.91) -----
4 – KEY[7:0] Password
Value Name Description
0xC4 PASSWD Writing any other value in this field aborts the write operation.
Bit 0 – WDRSTT Watchdog Restart
Value Description
0 No effect.
1 Restarts the watchdog.

[[page 186]]
 SAM E70/S70/V70/V71
Reinforced Safety Watchdog Timer (RSWDT)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 186
25.5.2. Reinforced Safety Watchdog Timer Mode Register
Name:  RSWDT_MR
Offset:  0x04
Reset:  0x3FFFAFFF
Property:  Read/Write Once
Note: The first write access prevents any further modification of the value of this register; read
accesses remain possible. The WDV value must not be modified within three slow clock periods
following a restart of the watchdog performed by means of a write access in the RSWDT_CR, else the
watchdog may trigger an end of period earlier than expected.
Bit  31 30 29 28 27 26 25 24  
      WDIDLEHLT WDDBGHLT ALLONES[11:8]  
Access   
Reset  1 1 1 1 1 1  
Bit  23 22 21 20 19 18 17 16  
  ALLONES[7:0]  
Access   
Reset  1 1 1 1 1 1 1 1  
Bit  15 14 13 12 11 10 9 8  
  WDDIS   WDRSTEN WDFIEN WDV[11:8]  
Access   
Reset  1 1 0 1 1 1 1  
Bit  7 6 5 4 3 2 1 0  
  WDV[7:0]  
Access   
Reset  1 1 1 1 1 1 1 1  
Bit 29 – WDIDLEHLT Watchdog Idle Halt
Value Description
0 The RSWDT runs when the system is in idle mode.
1 The RSWDT stops when the system is in idle state.
Bit 28 – WDDBGHLT Watchdog Debug Halt
Value Description
0 The RSWDT runs when the processor is in debug state.
1 The RSWDT stops when the processor is in debug state.
Bits 27:16 – ALLONES[11:0] Must Always Be Written with 0

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00279 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 186, bm25=63.49) -----
dog Debug Halt
Value Description
0 The RSWDT runs when the processor is in debug state.
1 The RSWDT stops when the processor is in debug state.
Bits 27:16 – ALLONES[11:0] Must Always Be Written with 0xFFF
Bit 15 – WDDIS Watchdog Disable
Value Description
0 Enables the RSWDT.
1 Disables the RSWDT.
Bit 13 – WDRSTEN Watchdog Reset Enable
Value Description
0 A Watchdog fault (underflow or error) has no effect on the resets.

[[page 187]]
 SAM E70/S70/V70/V71
Reinforced Safety Watchdog Timer (RSWDT)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 187
Value Description
1 A Watchdog fault (underflow or error) triggers a watchdog reset.
Bit 12 – WDFIEN Watchdog Fault Interrupt Enable
Value Description
0 A Watchdog fault (underflow or error) has no effect on interrupt.
1 A Watchdog fault (underflow or error) asserts interrupt.
Bits 11:0 – WDV[11:0] Watchdog Counter Value
Defines the value loaded in the 12-bit watchdog counter.

[[page 188]]
 SAM E70/S70/V70/V71
Reinforced Safety Watchdog Timer (RSWDT)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 188
25.5.3. Reinforced Safety Watchdog Timer Status Register
Name:  RSWDT_SR
Offset:  0x08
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
                WDUNF  
Access  R  
Reset  0  
Bit 0 – WDUNF Watchdog Underflow
Value Description
0

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00271 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 178, bm25=63.39) -----
g a
restart of the watchdog performed by a write access in WDT_CR. Any modification will cause the
watchdog to trigger an end of period earlier than expected.
Bit  31 30 29 28 27 26 25 24  
      WDIDLEHLT WDDBGHLT WDD[11:8]  
Access  R/W R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1 1  
Bit  23 22 21 20 19 18 17 16  
  WDD[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1 1 1 1  
Bit  15 14 13 12 11 10 9 8  
  WDDIS   WDRSTEN WDFIEN WDV[11:8]  
Access  R/W R/W R/W R/W R/W R/W R/W  
Reset  0 1 0 1 1 1 1  
Bit  7 6 5 4 3 2 1 0  
  WDV[7:0]  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  1 1 1 1 1 1 1 1  
Bit 29 – WDIDLEHLT Watchdog Idle Halt
Value Description
0 The watchdog runs when the system is in idle state.
1 The watchdog stops when the system is in idle state.
Bit 28 – WDDBGHLT Watchdog Debug Halt
Value Description
0 The watchdog runs when the processor is in debug state.
1 The watchdog stops when the processor is in debug state.
Bits 27:16 – WDD[11:0] Watchdog Delta Value
Defines the permitted range for reloading the Watchdog Timer.
If the Watchdog Timer value is less than or equal to WDD, setting bit WDT_CR.WDRSTT restarts the
timer.
If the Watchdog Timer value is greater than WDD, setting bit WDT_CR.WDRSTT causes a watchdog
error.
Bit 15 – WDDIS Watchdog Disable
When setting the WDDIS bit, and while it is set, the fields WDV and WDD must not be modified.

[[page 179]]
 SAM E70/S70/V70/V71
Watchdog Timer (WDT)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 179
Value Description
0 Enables the Watchdog Timer.
1 Disa
