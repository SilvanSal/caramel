# Retrieved documentation excerpts (chunk-and-query baseline)

(Top-scoring excerpts from the device documentation for this task. Retrieval is
lexical; excerpts may be incomplete or out of context.)

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00358 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 257, bm25=93.26) -----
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

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00360 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 259, bm25=85.34) -----
y setting the
corresponding bit in PMC_FSMR.
The user interface does not provide any status for fast startup. The status can be read in the PIO
Controller and the status registers of the RTC, RTTand USB Controller.
Related Links
Power Considerations
31.14. Startup from Embedded Flash
The inherent startup time of the embedded Flash cannot provide a fast startup of the system.
If system fast startup time is not required, the first instruction after a Wait mode exit can be located
in the embedded Flash. Under these conditions, prior to entering Wait mode, the Flash controller
must be programmed to perform access in 0 wait-state. For additional information, refer to the
Embedded Flash Controller section.
The procedure and conditions to enter Wait mode and the circuitry to exit Wait mode are strictly the
same as fast startup, refer to the "Fast Startup".
Note: If Flash is in Standby mode (FLPM = 0) or deep Power-Down mode (FLPM = 1) is used, run the
wake-up routine from the SRAM. This option provides a slight improvement in power consumption.
Related Links
Enhanced Embedded Flash Controller (EEFC)

[[page 260]]
 SAM E70/S70/V70/V71
Power Management Controller (PMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 260
31.15. Main Crystal Oscillator Failure Detection
The Main Crystal oscillator failure detector monitors the Main Crystal oscillator against the Slow RC
oscillator and provides an automatic switchover of the MAINCK source to the Main RC oscillator in
case of failure detection.
The failure detector can be enabled or disabled by c

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00102 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 44, bm25=78.30) -----
enter Wait mode, first, select the Main RC oscillator as Main Clock and perform the following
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
7.6.4. Low-Power Mode Summary Table
The modes detailed above are the main low-power modes. Each part can be set to on or off
separately and wake up sources can be individually configured. The following table provides a
summary of the configurations of the low-power modes.
Table 7-2. Low-power Mode Configuration Summary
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
Mode Entry Confi

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00024 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 20, bm25=74.02) -----
10.10 MCAN Transmitter Delay Compensation Register
The MCAN Transmitter Delay Compensation Register (MCAN_TDCR) does not exist.
Workaround
The transmit delay compensation offset is configured in the TDCO field of the MCAN_FBTP register.
 SAM E70/S70/V70/V71 Family
Controller Area Network (MCAN)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 20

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

[[page 22]]
11. Parallel Input/Output (PIO)
11.1 PIO Line Configuration for AFEC and DACC Analog Inputs
Analog inputs, AFE_ADx or DACx, may not enable when internal pull-up or pull-down resistors are enabled.
Workaround
Disable the internal pull-up or pull-down resistors by writing a '1' to the PIO_PUDR or PIO_PPDDR for the port pins
where analog inputs are needed.
Affected Silicon Revisions
A B
X X
 SAM E70/S70/V70/V71 Family
Parallel Input/Output (PIO)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 22

[[page 23]]
12. Power Management Controller (PMC)
12.1 Wait Mode Exit Fail from Flash
The delay to exit from Wait mode is too short to respect the Flash wake-up time from Stand-by mode and Deep
Power-Down mode. This delay may lead to bad opcode fetching.
Workaround 1
Use the Flash in Idle mode (FLPM = 2).

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01212 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1022, bm25=71.36) -----
space.
Address of accesses are not
used by the QSPI.
No
Yes
Yes
No
Write QSPI_CR.LASTXFR to 1
when all data have been
transferred.
Wait for flag QSPI_SR.INSTRE
to rise by polling or interrupt.
START
END
Read QSPI_IFR (dummy read)
to synchronize APB and AHB
accesses
Write the address in QSPI_IAR
Instruction frame
with address
but no data
?
Yes
No
Write the instruction code
and/or the option code
in QSPI_ICR
Instruction frame
with instruction code and/or
option code
?
Yes
No
Depending on CSMODE configuration
wait for flag QSPI_SR.CSR
to rise by polling or interrupt.
Read QSPI_SR (dummy read)
to clear QSPI_SR.INSTRE and
QSPI_SR.CSR.

[[page 1023]]
 SAM E70/S70/V70/V71
Quad Serial Peripheral Interface (QSPI)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1023
41.6.5.3. Read Memory Transfer
The user can access the data of the serial memory by sending an instruction with QSPI_IFR.DATAEN
= 1 and QSPI_IFR.TFRTYP = 1.
In this mode, the QSPI is able to read data at random address into the serial Flash memory, allowing
the CPU to execute code directly from it (XIP execute-in-place).
In order to fetch data, the user must first configure the instruction frame by writing the QSPI_IFR.
Then data can be read at any address in the QSPI address space mapping. The address of the
system bus read accesses match the address of the data inside the serial Flash memory.
When Fetch mode is enabled, several instruction frames can be sent before writing
QSPI_CR.LASTXFR. Each time the system bus read accesses become nonsequential (addresses are
not consecutive)

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00396 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 293, bm25=70.25) -----
Reset  0 0 0 0 0 0 0  
Bit  15 14 13 12 11 10 9 8  
  FSTT15 FSTT14 FSTT13 FSTT12 FSTT11 FSTT10 FSTT9 FSTT8  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit  7 6 5 4 3 2 1 0  
  FSTT7 FSTT6 FSTT5 FSTT4 FSTT3 FSTT2 FSTT1 FSTT0  
Access  R/W R/W R/W R/W R/W R/W R/W R/W  
Reset  0 0 0 0 0 0 0 0  
Bit 23 – FFLPM Force Flash Low-Power Mode
Note: If Flash is in Standby mode (FLPM = 0) or Deep Power-Down mode (FLPM = 1) is used, run the
wake-up routine from the SRAM. This option provides a slight improvement in power consumption.
Value Description
0 The Flash Low-Power mode, defined in the FLPM field, is automatically applied when in Wait mode and
released when going back to Active mode.
1 The Flash Low-Power mode is user defined by the FLPM field and immediately applied.
Bits 22:21 – FLPM[1:0] Flash Low-Power Mode
Value Name Description
0 FLASH_STANDBY Flash is in Standby mode when system enters Wait mode.
1 FLASH_DEEP_POWERDOWN Flash is in Deep Power-Down mode when system enters Wait mode.
2 FLASH_IDLE Idle mode.
Bit 20 – LPM Low-Power Mode
Value Description
0 The WaitForInterrupt (WFI) or the WaitForEvent (WFE) instruction of the processor makes the processor enter
Sleep mode.
1 The WaitForEvent (WFE) instruction of the processor makes the system enter Wait mode.
Bit 18 – USBAL USB Alarm Enable

[[page 294]]
 SAM E70/S70/V70/V71
Power Management Controller (PMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 294
Value Description
0 The USB alarm has no effect on the PMC.
1 The USB alarm enables a fast restart si

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00104 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 45, bm25=68.36) -----
Mode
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
Wakeup events allow the device to exit Backup mode. When a wakeup event is detected, the Supply
Controller performs a sequence which automatically reenables the core power supply and the SRAM
power supply, if they are not already enabled.
7.8. Fast Startup
The SAM E70/S70/V70/V71 allows the processor to restart i

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00101 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 43, bm25=68.34) -----
tor as the clock source for Main Clock
(MAINCK), the following sequence must be followed before entering into backup mode:
1. Switch Main Clock (MAINCK) to Slow Clock (SLCK) by using PMC_MCKR.CSS.
2. Disable the PLLA by writing MUL = 0 or DIV = 0.
3. Disable the Main Crystal Oscillator.
4. Add Wait time in the range of milliseconds.
5. Enter backup mode.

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
3. Set HCLK = MCK by con

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00025 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 23, bm25=67.95) -----
m Wait mode is too short to respect the Flash wake-up time from Stand-by mode and Deep
Power-Down mode. This delay may lead to bad opcode fetching.
Workaround 1
Use the Flash in Idle mode (FLPM = 2).
Workaround 2
If Flash in Stand-by mode (FLPM = 0) or in Deep Power-Down mode (FLPM = 1) is used, run the wake-up routine
from SRAM. This option provides a slight improvement in power consumption.
Affected Silicon Revisions
A B
X X
12.2 PMC_OCR Register Calibration Reporting
When reading the PMC Oscillator Calibration (PMC_OCR) register with the SEL8 and SEL12 bits cleared, the CAL8
and CAL12 bits are not updated with the manufacturing calibration bits of the Main RC Oscillator. However, the Main
RC Oscillator is loaded with this manufacturing calibration data.
Workaround
To recover the manufacturing calibration bits of the Main RC oscillator, use the following steps:
1. Execute the ‘Get CALIB Bit’ command by writing the FCMD bit in the EEFC_FCR register with the GCALB
command.
2. Read the EEFC_FRR register. The 8 MHz RC calibration bits are EEFC_FRR bits [17-11] and the the 12 MHz
RC calibration bits are EEFC_FRR bits [25-19].
Affected Silicon Revisions
A B
X X
 SAM E70/S70/V70/V71 Family
Power Management Controller (PMC)
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 23

[[page 24]]
13. Quad Serial Peripheral Interface (QSPI)
13.1 Module Hangs with Long DLYCS
The QSPI module hangs if a command is written to any QSPI register during the delay defined in the DLYCS bit.
There is no status bit to flag the end of the delay.
Workaround
The DLYCS bit d

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00203 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 126, bm25=67.90) -----
ward jump is inserted in the code, the pipeline of the sequential optimization is broken
and becomes inefficient. In this case, the loop code read optimization takes over from the sequential
code read optimization to prevent the insertion of wait states. The loop code read optimization is
enabled by default. In EEFC_FMR, if the bit CLOE is reset to 0 or the bit SCOD is set, these buffers are
disabled and the loop code read is not optimized.
When code loop optimization is enabled, if inner loop body instructions L0 to Ln are positioned from
the 128-bit Flash memory cell Mb0 to the memory cell Mp1, after recognition of a first backward
branch, the first two Flash memory cells Mb0 and Mb1 targeted by this branch are cached for fast
access from the processor at the next loop iteration.
Then by combining the sequential prefetch (described in the “Code Read Optimization” section)
through the loop body with the fast read access to the loop entry cache, the entire loop can be
iterated with no wait state.
The following figure illustrates code loop optimization.

[[page 127]]
 SAM E70/S70/V70/V71
Enhanced Embedded Flash Controller (EEFC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 127
Figure 22-5. Code Loop Optimization
LnLn-1Ln-2Ln-3Ln-4Ln-5L5L4L3L2L1L0
B1 B2 B3 B4 B5 B6 B7B0 P1 P2 P3 P4 P5 P6 P7P0
Mb0Mb0 Mb1 Mp0 Mp1
Backward address jump
2x128-bit loop entry
cache
2x128-bit prefetch
buffer
L0 Loop Entry instruction
Ln Loop End instruction
Flash Memory
128-bit words
Mb0 Branch Cache 0
Mb1 Branch Cache 1
Mp0 Prefetch Buffer 0
Mp1 Prefetch

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00201 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 125, bm25=65.48) -----
mance when the
processor is running in Thumb-2 mode by means of the 128-bit-wide memory interface.
The Flash memory is accessible through 8-, 16- and 32-bit reads.
As the Flash block size is smaller than the address space reserved for the internal memory area, the
embedded Flash wraps around the address space and appears to be repeated within it.
The read operations can be performed with or without wait states. Wait states must be
programmed in the field FWS in the Flash Mode register (EEFC_FMR). Defining FWS as 0 enables
the single-cycle access of the embedded Flash. For more details, refer to the section “Electrical
Characteristics” of this datasheet.
Related Links
Electrical Characteristics for SAM E70/S70
Electrical Characteristics for SAM V70/V71
22.4.2.1. Code Read Optimization
Code read optimization is enabled if the bit EEFC_FMR.SCOD is cleared.
A system of 2 x 128-bit buffers is added in order to optimize sequential code fetch.
Note: Immediate consecutive code read accesses are not mandatory to benefit from this
optimization.
The sequential code read optimization is enabled by default. If the bit EEFC_FMR.SCOD is set, these
buffers are disabled and the sequential code read is no longer optimized.
Another system of 2 x 128-bit buffers is added in order to optimize loop code fetch. Refer to the
“Code Loop Optimization” section for more details.

[[page 126]]
 SAM E70/S70/V70/V71
Enhanced Embedded Flash Controller (EEFC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 126
Figure 22-3. Code Read Optimization for FWS = 0
Flash Ac

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c00359 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 258, bm25=64.25) -----
e duration of the WKUPx pins active level must be greater than four MAINCK
cycles.
The fast startup circuitry, as shown in the following figure, is fully asynchronous and provides a
fast startup signal to the PMC. As soon as the fast startup signal is asserted, the Main RC oscillator
restarts automatically.
When entering Wait mode, the embedded Flash can be placed in one of the low-power modes
(Deep-powerdown or Standby mode) with PMC_FSMR.FLPM. FLPM can be configured at any time
and its value will be applied to the next Wait mode period.
The power consumption reduction is optimal when PMC_FSMR.FLPM is configured to ‘1’ (Deep-
powerdown mode). If the field is configured to ‘0’ (Standby mode), the power consumption is slightly
higher than in Deep-powerdown mode.
When PMC_FSMR.FLPM is configured to ‘2’, the Wait mode Flash power consumption is equivalent to
that of the Active mode when there is no read access on the Flash.

[[page 259]]
 SAM E70/S70/V70/V71
Power Management Controller (PMC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 259
Figure 31-4. Fast Startup Circuitry
fast_resta rt
GMAC Wake on LAN event
FSTT14
FSTP14
WKUP13
FSTT13
FSTP13
WKUP0
FSTT0
FSTP0
RTTAL
RTCAL
USBAL
RTT Alarm
RTC Alarm
FSTT15
FSTP15
Processor
CDBGPWRUPREQ
USBHS Interrupt Line
Each wakeup input pin and alarm can be enabled to generate a fast startup event by setting the
corresponding bit in PMC_FSMR.
The user interface does not provide any status for fast startup. The status can be read in the PIO
Controller and the status registers of the RTC, RTTand U
