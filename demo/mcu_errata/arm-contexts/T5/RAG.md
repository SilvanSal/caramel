# Retrieved documentation excerpts (chunk-and-query baseline)

(Top-scoring excerpts from the device documentation for this task. Retrieval is
lexical; excerpts may be incomplete or out of context.)

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00030 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 31, bm25=89.40) -----
ng sampled at 1, frame error detection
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

[[page 32]]
21. USB High-Speed (USBHS)
21.1 USBHS Host Does Not Function in Low-Speed Mode
The USB Host does not function in Low-Speed mode.
Workaround
None.
Affected Silicon Revisions
A B
X
21.2 64-pin LQFP Package
The USBHS module does not function in 64-pin LQFP package devices.
Workaround
None.
Affected Silicon Revisions
A B
X X
21.3 No DMA for Endpoint 7
The DMA feature is not available for Pipe/Endpoint 7.
Workaround
None.
Affected Silicon Revisions
A B
X X
21.4 USBHS Detach Can Fail While SE0 Condition Exists
Detaching the USB device by setting the USBHS_DEVCTRL_DETACH bit when a Single-Ended Zero (SE0)
condition is present on the USB data lines will cause the USBHS module to enter an unknown state.
This issue occurs only in the high-speed operation. Attempting to reattach the device by clearing the
USBHS_DEVCTRL_DETACH bit will not work.
Workaround
When operating in High-Speed mode, ensure that the device detach (USBHS_DEVCTRL_DETACH = 1) is
followed by a USB module disable (USBHS_CTRL.USBE = 0). To attach the device, enable the USB module
((USBHS_CTRL.USBE = 1) and then clear the detach bit (USBHS_DEVCTRL_DETACH = 0).
 SAM E70/S70/V70/V71 Family
USB High-Spe

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00977 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 814, bm25=66.09) -----
s high-speed-capable.
1 LOW_POWER For a better consumption, if high speed is not needed.
2 HIGH_SPEED Forced high speed.
3 FORCED_FS The peripheral remains in full-speed mode whatever the host speed capability.
Bit 9 – RMWKUP Remote Wakeup
This bit is cleared when the USBHS receives a USB reset or once the upstream resume has been
sent.
Value Description
0 No effect.
1 Sends an upstream resume to the host for a remote wakeup.
Bit 8 – DETACH Detach
Note: When operating in high-speed mode, ensure that the device detach
(USBHS_DEVCTRL_DETACH = 1) is followed by a USB module disable (USBHS_CTRL.USBE = 0). To
re-attach the device, enable the USB module ((USBHS_CTRL.USBE = 1), then clear the detach bit
(USBHS_DEVCTRL_DETACH = 0).
Value Description
0 Reconnects the device.
1 Physically detaches the device (disconnects the internal pull-up resistor from D+ and D-).
Bit 7 – ADDEN Address Enable
This bit is cleared when a USB reset is received.
Value Description
0 No effect.
1 Activates the UADD field (USB address).
Bits 6:0 – UADD[6:0] USB Address
This field contains the device address.
This field is cleared when a USB reset is received.

[[page 815]]
 SAM E70/S70/V70/V71
USB High-Speed Interface (USBHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 815
38.7.6. Device Global Interrupt Status Register
Name:  USBHS_DEVISR
Offset:  0x0004
Reset:  0x00000000
Property:  Read-only
Bit  31 30 29 28 27 26 25 24  
  DMA_7 DMA_6 DMA_5 DMA_4 DMA_3 DMA_2 DMA_1    
Access  R R R R R R R  
Reset  0 0 0 0 0 0 0  
Bit  23 22 21 20 19 18 17 16  
      PEP_9

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00883 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 755, bm25=60.90) -----
in Idle state, the pad consumption is reduced to the minimum.
38.6.2.2. Power-On and Reset
The following figure describes the USBHS Device mode main states.

[[page 756]]
 SAM E70/S70/V70/V71
USB High-Speed Interface (USBHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 756
Figure 38-7. Device Mode Main States
Reset
Idle
HW
USBHS_CTRL.USBE = 0
| USBHS_CTRL.UIMOD = 0
<any
other
state>
USBHS_CTRL.USBE = 0
| USBHS_CTRL.UIMOD = 0
 and USBHS_CTRL.UIMOD = 1
 USBHS_CTRL.USBE = 1
 USBHS_HSTCTRL.RESET
| = Logical OR
& = Logical AND
After a hardware reset, the USBHS Device mode is in Reset state. In this state:
• the USBHS clock is stopped to minimize power consumption (USBHS_CTRL.FRZCLK = 1),
• the internal registers of the Device mode are reset,
• the endpoint banks are de-allocated,
• neither D+ nor D- is pulled up (USBHS_DEVCTRL.DETACH = 1).
D+ or D- is pulled up according to the selected speed as soon as the USBHS_DEVCTRL.DETACH bit is
written to zero. See “Device Mode” for further details.
When the USBHS is enabled (USBHS_CTRL.USBE = 1) in Device mode (USBHS_CTRL.UIMOD = 1), its
Device mode state enters Idle state with minimal power consumption. This does not require the USB
clock to be activated.
The USBHS Device mode can be disabled and reset at any time by disabling the USBHS (by writing a
zero to USBHS_CTRL.USBE) or when the Host mode is enabled (USBHS_CTRL.UIMOD = 0).
38.6.2.3. USB Reset
The USB bus reset is managed by hardware. It is initiated by a connected host.
When a USB reset is detected on the USB line, the following opera

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00016 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 8, bm25=59.97) -----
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

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00887 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 758, bm25=58.36) -----
ntroller filters the packets to accept only those
targeting the address stored in USBHS_DEVCTRL.UADD.
USBHS_DEVCTRL.UADD and USBHS_DEVCTRL.ADDEN must not be written all at once.
USBHS_DEVCTRL.UADD and USBHS_DEVCTRL.ADDEN are cleared:
• on a hardware reset,
• when the USBHS is disabled (USBHS_CTRL.USBE = 0),
• when a USB reset is detected.
When USBHS_DEVCTRL.UADD or USBHS_DEVCTRL.ADDEN is cleared, the default device address 0 is
used.
38.6.2.7. Suspend and Wakeup
When an idle USB bus state has been detected for 3  ms, the controller sets the Suspend
(USBHS_DEVISR.SUSP) interrupt bit. The user may then write a one to the USBHS_CTRL.FRZCLK bit to
reduce power consumption.
To recover from the Suspend mode, the user should wait for the Wakeup (USBHS_DEVISR.WAKEUP)
interrupt bit, which is set when a non-idle event is detected, then write a zero to
USBHS_CTRL.FRZCLK.
As the USBHS_DEVISR.WAKEUP interrupt bit is set when a non-idle event is detected, it can
occur whether the controller is in the Suspend mode or not. The USBHS_DEVISR.SUSP and
USBHS_DEVISR.WAKEUP interrupts are thus independent, except that one bit is cleared when the
other is set.
38.6.2.8. Detach
The reset value of the USBHS_DEVCTRL.DETACH bit is one.
It is possible to initiate a device re-enumeration by simply writing a one, and then a zero, to
USBHS_DEVCTRL.DETACH.
USBHS_DEVCTRL.DETACH acts on the pull-up connections of the D+ and D- pads. See “Device Mode”
for further details.
38.6.2.9. Remote Wakeup
The Remote Wakeup request (also known as Upstream Resume) is the only one the device may send
without a host invit

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00903 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 767, bm25=56.54) -----
ould be in the Idle state. Once a device is connected, the USBHS
enters the Ready state, which does not require the USB clock to be activated.
The controller enters the Suspend state when the USB bus is in a “Suspend” state, i.e., when the
Host mode does not generate the “Start of Frame (SOF)”. In this state, the USB consumption is
minimal. The Host mode exits the Suspend state when starting to generate the SOF over the USB
line.
38.6.3.3. Device Detection
A device is detected by the USBHS Host mode when D+ or D- is no longer tied low, i.e., when the
device D+ or D- pull-up resistor is connected. The bit USBHS_SFR.VBUSRQS must be set to ‘1’ to
enable this detection.
Note: The VBUS supply is not managed by the USBHS interface. It must be generated on-board.
The device disconnection is detected by the host controller when both D+ and D- are pulled down.
38.6.3.4. USB Reset
The USBHS sends a USB bus reset when the user writes a one to the Send USB Reset bit in the
Host General Control register (USBHS_HSTCTRL.RESET). The USB Reset Sent Interrupt bit in the Host
Global Interrupt Status register (USBHS_HSTISR.RSTI) is set when the USB reset has been sent. In this
case, all pipes are disabled and de-allocated.
If the bus was previously in a “Suspend” state (the Start of Frame Generation Enable
(USBHS_HSTCTRL.SOFE) bit is zero), the USBHS automatically switches to the “Resume” state, the
Host Wakeup Interrupt (USBHS_HSTISR.HWUPI) bit is set and the USBHS_HSTCTRL.SOFE bit is set in
order to generate SOFs or micro SOFs immediately after the USB reset.
At the end of the reset, the use

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00033 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 38, bm25=56.52) -----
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

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00031 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 32, bm25=55.74) -----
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

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00902 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 766, bm25=55.52) -----
waveform specifications.
The flow control used to send the packets is as follows:
• USBHS_DEVCTRL.TSTPCKT = 1;
• Store data in an endpoint bank
• Write a zero to the USBHS_DEVEPTIDRx.FIFOCON bit
To stop the Test-packet mode, write a zero to the USBHS_DEVCTRL.TSTPCKT bit.
38.6.3. USB Host Operation
38.6.3.1. Description of Pipes
For the USBHS in Host mode, the term “pipe” is used instead of “endpoint” (used in Device
mode). A host pipe corresponds to a device endpoint, as described in Figure 38-16 (from the USB
Specification).
Figure 38-16. USB Communication Flow
In Host mode, the USBHS associates a pipe to a device endpoint, considering the device
configuration descriptors.
38.6.3.2. Power-On and Reset
The following figure describes the USBHS Host mode main states.

[[page 767]]
 SAM E70/S70/V70/V71
USB High-Speed Interface (USBHS)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 767
Figure 38-17. Host Mode Main States
Ready
Idle
Device
Disconnection
<any
other
state>
Device
Connection
Macro off
Clock stopped
Device
Disconnection
Suspend
SOFE = 1
SOFE = 0
After a hardware reset, the USBHS Host mode is in the Reset state.
When the USBHS is enabled (USBHS_CTRL.USBE = 1) in Host mode (USBHS_CTRL.UIMOD = 0), it goes
to the Idle state. In this state, the controller waits for a device connection with a minimal power
consumption. The USB pad should be in the Idle state. Once a device is connected, the USBHS
enters the Ready state, which does not require the USB clock to be activated.
The controller enters the Suspend state when the USB bus

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c02245 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1954, bm25=55.30) -----
(1) (2) Bias Voltage Reference for USB
To reduce the noise on the VBG pin to a minimum, implement the layout
considerations below:
- Keep the VBG path as short as possible
- Ensure a ground connection to GNDUTMI
VBG
GNDUTMI
10 pF
5K62 ± 1%
VBG can be left unconnected if USB is not used.
HSDM / HSDP Application dependent (1) (2) USB High Speed Data
Pulldown output at reset.
Notes: 
1. The following schematic shows an example of USB High Speed host
connection. For more information, refer to USB High-Speed Interface
(USBHS)
+5V
PIO (VBUS ENABLE)
HSDM
HSDP
VBG
GNDUTMI
1
4
2
3
10 pF
"A" Receptacle
1 = VBUS
2 = D-
3 = D+
4 = GND
Shell = Shield
5K62 ± 1%

[[page 1955]]
 SAM E70/S70/V70/V71
Schematic Checklist
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1955
2. The following schematic shows a typical USB High Speed device
connection: For more information, refer to USB High-Speed Interface
(USBHS).
PIO (VBUS DETECT)
HSDM
HSDP
VBG
GNDUTMI
C RPB :1µF to 10µF
C RPB
1
4
2
3
10 pF
"B" Receptacle
1 = VBUS
2 = D-
3 = D+
4 = GND
Shell = Shield
15k
22k
5K62 ± 1%
(1)
(1)
Note: The values shown on the 22 kΩ and 15 kΩ resistors are only valid with 3.3V supplied PIOs.
59.2.9. Memory Controllers
Signal Name Recommended Pin Connection Description
External Bus Interface
D[15:0] Application dependent. Data Bus (D0 to D15)
All data lines are pull-up inputs to VDDIO at reset.
A[23:0] Application dependent. Address Bus (A0 to A23)
All address lines pull-up inputs to VDDIO at reset.
NWAIT Application dependent. External Wait Signal.
Pulled-up input (100 kO

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01252 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1059, bm25=55.20) -----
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

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00878 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 753, bm25=55.03) -----
_CTRL.USBE and USBHS_DEVCTRL.LS bits
Moreover, when USBHS_CTRL.FRZCLK = 1, only the asynchronous interrupt sources can trigger the
USB interrupt:
• Wakeup Interrupt (USBHS_DEVISR.WAKEUP)
• Host Wakeup Interrupt (USBHS_HSTISR.HWUPI)
38.6.1.4. Speed Control
Device Mode
When the USB interface is in Device mode, the speed selection (Full-speed or High-speed) is
performed automatically by the USBHS during the USB reset according to the host speed capability.
At the end of the USB reset, the USBHS enables or disables high-speed terminations and pull-up.
It is possible to set the USBHS_DEVCTRL.SPDCONF.
Host Mode
When the USB interface is in Host mode, internal pull-down resistors are connected on both D+
and D- and the interface detects the speed of the connected device, which is reflected by the Speed
Status (USBHS_SR.SPEED) field.
38.6.1.5. DPRAM Management
Pipes and endpoints can only be allocated in ascending order, from pipe/endpoint 0 to the last
pipe/endpoint to be allocated. The user should therefore configure them in the same order.
The allocation of a pipe/endpoint x starts when the Endpoint Memory Allocate bit in the Endpoint x
Configuration register (USBHS_DEVEPTCFGx.ALLOC) is written to one. Then, the hardware allocates
a memory area in the DPRAM and inserts it between the x - 1 and x+ 1 pipes/endpoints. The x+ 1
pipe/endpoint memory window slides up and its data is lost. Note that the following pipe/endpoint
memory windows (from x+ 2) do not slide.
Disabling a pipe, by writing a zero to the Pipe x Enable bit in the Host Pipe register
(USBHS_HSTPIP.PENx), or disabling
