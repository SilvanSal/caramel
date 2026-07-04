# Retrieved documentation excerpts (chunk-and-query baseline)

(Top-scoring excerpts from the device documentation for this task. Retrieval is
lexical; excerpts may be incomplete or out of context.)

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01675 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1430, bm25=114.70) -----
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

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01678 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1431, bm25=86.09) -----
configured delay compensation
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

[[page 1432]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1432
the use of a transmitter delay compensation filter window can be enabled by programming
MCAN_TDCR.TDCF.
This defines a minimum value for the SSP position. Dominant edges on CANRX, that would result
in an earlier SSP position are ignored for transmitter delay measurement. The m

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01727 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1462, bm25=78.61) -----
rocessing Time (IPT) is zero, meaning the data for the next bit is available at the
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

[[page 1463]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1463
Bits 12:8 – DTSEG1[4:0] Data Time Segment Before Sample Point
0: Forbidden.
1 to 31: The duration of time segment is tq x

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01676 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1430, bm25=73.88) -----
sive, else it is transmitted dominant.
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
independent of the delay of a specific CAN transceiver.
To check for bit errors during the data phase, the delayed transmit data is compared against the
received data at the secondary sample point. If a bit error is detected, the transmitter will react
to this bit error at the next following regular sample point. During arbitration phase the delay
compensation is always disabled.

[[page 1431]]
 SAM E70/S70/V70/V71
Controller Area Network (MCAN)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1431
The transmitter delay compensation enables configurations where the data bit time is shorter than
the transmitt

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c02291 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1992, bm25=73.71) -----
Transceiver (USART)”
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
Section 49.6.9 “MCAN Timestamp Counter Configuration Reg

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01677 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1431, bm25=68.26) -----
lete Data Sheet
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
exceeds 127 CAN core clock periods, the maximum value of 127 CAN core clock pe

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00023 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 19, bm25=65.74) -----
not match the content in the current device data sheet.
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
The transmit delay compensation offset is configured in the

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01992 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1708, bm25=62.93) -----
Timings
Table 51-9. AFE Timing Characteristics
Symbol Parameter Conditions Min. Typ. Max. Unit
fAFE Clock Clock Frequency – 4 20 40 MHz
tAFE Clock Clock Period – 25 50 250 ns
fS Sampling Frequency (see Note 1) – – – 1.74 MHz
tSTART AFE Startup Time
Sleep mode to Normal mode – – 4 µs
Fast Wake-up mode to Normal mode - - 2 µs
Note: 1.fs = 1 / tAFE_conv in Free Run mode; otherwise defined by the trigger timing.
51.7.4. AFE Transfer Function
The first operation of the AFE is a sampling function relative to VDAC. VDAC is generated by an internal
DAC0 or DAC1. All operations after the Sample-and-Hold are differential relative to an internal
common mode voltage VCM = VVREFP/2.

[[page 1709]]
 SAM E70/S70/V70/V71
Analog Front-End Controller (AFEC)
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1709
In Differential mode, the Sample-and-Hold common mode voltage is equal to VDAC = VVREFP/2 (set by
software DAC0 and DAC1 to code 512).
In Single-ended mode, VDAC is the common mode voltage. VDAC is the output of DAC0 or DAC1
voltage. All operations after the Sample-and-Hold are differential, including those in Single-ended
mode.
For the formula example, the internal DAC0 or DAC1 is set for the code 512.
The DATA code in AFEC_CDR is up to 16-bit positive integer or two’s complement (signed integer).
The code does not exceed 4095 when the field AFEC_EMR.RES=0 (12-bit mode, no averaging).
51.7.4.1. Differential Mode (12-bit mode)
A differential input voltage VIN = VINP - VINN can be applied between two selected differential pins, e.g.
AFE0_AD0 and

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c02199 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1916, bm25=61.43) -----
EFP=1.7V – – 120 µV
RVREFP Input DC Impedance AFE reference resistance bridge (see Note 1) – 4.7 – kOhm
Vin Input Linear Range (see Note 3) Operational Range 2 - 98 %VVREFP
IVREFP Current VVREFP = 3.3V – 0.8 – mA
Notes: 
1. When the AFE is in Sleep mode, the VREFP impedance has a minimum of 10 MOhm.
2. Requested noise on VREFP.
3. Electrical parameters specified inside the operational range. Exceeding this range can introduce
additional INL error up to +/- 5 LSB and temperature dependency up to +/-10 LSB.
58.8.3. AFE Timings
Table 58-30. AFE Timing Characteristics
Symbol Parameter Conditions Min. Typ. Max. Unit
fAFE Clock Clock Frequency – 4 20 40 MHz
tAFE Clock Clock Period – 25 50 250 ns
fS Sampling Frequency (see Note 1) – – – 1.74 MHz
tSTART AFE Startup Time
Sleep mode to Normal mode – – 4 µs
Fast Wake-up mode to Normal mode - - 2 µs
Note: 1.fs = 1 / tAFE_conv in Free Run mode; otherwise defined by the trigger timing.
58.8.4. AFE Transfer Function
The first operation of the AFE is a sampling function relative to VDAC. VDAC is generated by an internal
DAC0 or DAC1. All operations after the Sample-and-Hold are differential relative to an internal
common mode voltage VCM = VVREFP/2.

[[page 1917]]
 SAM E70/S70/V70/V71
Electrical Characteristics for SAM E70/S70
 Complete Data Sheet
© 2026 Microchip Technology Inc. and its subsidiaries
DS60001527J - 1917
In Differential mode, the Sample-and-Hold common mode voltage is equal to VDAC = VVREFP/2 (set by
software DAC0 and DAC1 to code 512).
In Single-ended mode, VDAC is the common mode voltage. VDAC is the output of DAC0 or DAC1

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00014 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 7, bm25=60.75) -----
ue Summary
© 2021 Microchip Technology Inc.
and its subsidiaries
 Errata DS80000767J-page 7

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
QSPI

----- excerpt SAM-E70-S70-V70-V71-DataSheet-DS60001527#c01242 (SAM-E70-S70-V70-V71-DataSheet-DS60001527.txt, ~page 1052, bm25=60.51) -----
Mode (Client only, 3.4 MHz) Supported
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
I

----- excerpt SAM-E70-S70-V70-V71-Errata-DS80000767J#c00033 (SAM-E70-S70-V70-V71-Errata-DS80000767J.txt, ~page 38, bm25=60.49) -----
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
